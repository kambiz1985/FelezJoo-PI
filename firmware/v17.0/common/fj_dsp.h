/* =====================================================================
 * FelezJoo PI v17 — portable DSP core (plain C++17, no MCU headers)
 * ---------------------------------------------------------------------
 * Everything in this file runs unchanged on STM32F411, ESP32-C6 and on
 * the host test bench.  The fixed-point parts mirror the proven v16.19
 * algorithms; the new blocks (notch, NLMS ground balance, CFAR hold,
 * scan fusion) are written in floating point because the M4F has an FPU.
 *
 * Design goals compared with the ATmega328P version:
 *   - 1 us ADC timing from TIM3 (was 1.6 us ADC clock on AVR),
 *   - 4-tap pulse integrator + 40-bin equivalent-time decay curve,
 *   - true decimating median filter (3/5 samples) instead of "speed",
 *   - 50/60 Hz mains notch on the frame-rate signal,
 *   - NLMS ground cancellation using the late tap as reference,
 *   - CFAR threshold with detection hold (no threshold pumping),
 *   - coil-bump rejection,
 *   - confidence-weighted 3D scan fusion on the ESP32 side.
 * ===================================================================== */
#ifndef FJ_DSP_H
#define FJ_DSP_H

#include <stdint.h>
#include <stddef.h>

namespace fjdsp {

/* Filter bit mask — also used in MSG_SETTINGS / CMD_SET_FILTERS. */
enum FilterMask : uint16_t {
    F_MEDIAN3     = 1u << 0,
    F_MEDIAN5     = 1u << 1,
    F_NOTCH50     = 1u << 2,
    F_NOTCH60     = 1u << 3,
    F_ADAPT_GB    = 1u << 4,
    F_CFAR_HOLD   = 1u << 5,
    F_BUMP_GUARD  = 1u << 6,
    F_DUAL_SPEED  = 1u << 7,
    F_ET_ID       = 1u << 8,
    F_SPIKE_KILL  = 1u << 9,
    F_KALMAN      = 1u << 10
};

static const int TAP_COUNT = 4;
static const int ET_BINS   = 40;

struct PulseFrame {
    uint16_t sum[TAP_COUNT];   /* ADC sums in each gated window */
    uint8_t  n[TAP_COUNT];     /* valid samples per window */
    uint8_t  sat;              /* number of saturated samples in the pulse */
    uint16_t angle_raw;        /* 0..4095 from pot / encoder / compass */
    uint32_t t_ms;
};

struct Config {
    float    sens = 10.0f;          /* 1..20, higher = more sensitive */
    uint16_t filters = F_MEDIAN3 | F_NOTCH50 | F_ADAPT_GB |
                       F_CFAR_HOLD | F_BUMP_GUARD | F_ET_ID;
    uint8_t  target_mask = 0x0F;    /* iron|non-fe|gold|void */
    uint8_t  iron_reject = 14;      /* 0..30, matches v16.x semantics */
    uint8_t  ground_level = 5;      /* 0..10 */
    uint8_t  integration_us = 44;
    uint16_t pps = 200;
    uint8_t  pulse_width_us = 150;
    float    frame_rate_hz = 200.0f;
    float    coil_radius_cm = 12.0f;
    float    ref_amp = 0.0f;        /* 0 = no depth calibration */
    float    ref_depth_cm = 10.0f;
    uint8_t  multi_freq = 0;        /* alternate long/short pulse (from Settings reserved) */
    uint8_t  tracking = 1;          /* 1 = live NLMS ground balance, 0 = frozen (hold) */
    uint8_t  search_mode = 0;       /* 0=custom 1=coin 2=treasure 3=maxdepth 4=cavity */
    uint8_t  tone = 5;              /* 1..12 base audio pitch */
    uint8_t  volume = 10;           /* 0 = OFF, 1..10 */
    uint8_t  mode = 0;              /* v17.2: 0=PI 1=3D Scan 2=GEO scanner (Settings reserved[4]) */
    uint8_t  lcd_menu = 0;          /* v17.2: 1 = LCD menu owns KEY → forward presses (reserved[5]) */
};

struct Detection {
    float    strength = 0.0f;       /* Q4 units, as in v16.x */
    float    threshold = 0.0f;
    float    noise = 0.0f;
    float    baseline = 0.0f;
    float    snr = 0.0f;            /* strength / noise */
    int16_t  id10 = -1;
    int16_t  fe = -1;
    int16_t  depth_cm = -1;
    uint8_t  cls = 0;               /* see fjproto::ClassId */
    uint8_t  flags = 0;             /* see fjproto::Flags */
    uint8_t  quality = 0;           /* 0..100 confidence of the sample */
    float    tau_us = 0.0f;
};

/* ---------------- small filters ------------------------------------- */
template <int N> class Median {
public:
    Median() : pos_(0), fill_(0) { for (int i = 0; i < N; ++i) v_[i] = 0; }
    float push(float x) {
        v_[pos_] = x;
        pos_ = (pos_ + 1) % N;
        if (fill_ < N) ++fill_;
        float tmp[N];
        for (int i = 0; i < fill_; ++i) tmp[i] = v_[i];
        for (int i = 1; i < fill_; ++i) {
            const float key = tmp[i];
            int j = i - 1;
            while (j >= 0 && tmp[j] > key) { tmp[j + 1] = tmp[j]; --j; }
            tmp[j + 1] = key;
        }
        return tmp[fill_ / 2];
    }
    void reset() { pos_ = 0; fill_ = 0; for (int i = 0; i < N; ++i) v_[i] = 0; }
private:
    float v_[N]; int pos_, fill_;
};

class EMA {
public:
    EMA(float alpha = 0.25f) : y_(0.0f), init_(false) { set(alpha); }
    void set(float a) { alpha_ = (a < 0.01f) ? 0.01f : ((a > 1.0f) ? 1.0f : a); }
    float push(float x) {
        if (!init_) { y_ = x; init_ = true; }
        else y_ += alpha_ * (x - y_);
        return y_;
    }
    float value() const { return y_; }
    void reset() { y_ = 0; init_ = false; }
private:
    float alpha_, y_; bool init_;
};

/* Transposed-direct-form II biquad. */
class Biquad {
public:
    Biquad() : b0_(1), b1_(0), b2_(0), a1_(0), a2_(0), x1_(0), x2_(0), y1_(0), y2_(0) {}
    static Biquad notch(float f0, float fs, float q);
    static Biquad lowpass(float f0, float fs, float q = 0.707f);
    float process(float x) {
        const float y = b0_ * x + x1_ * b1_ + x2_ * b2_ - y1_ * a1_ - y2_ * a2_;
        x2_ = x1_; x1_ = x;
        y2_ = y1_; y1_ = y;
        return y;
    }
    void reset() { x1_ = x2_ = y1_ = y2_ = 0; }
private:
    float b0_, b1_, b2_, a1_, a2_, x1_, x2_, y1_, y2_;
};

/* Normalised LMS ground canceller: primary - w*reference.
 * reference = late decay tap (soil/common-mode), primary = integration window. */
class GroundBalance {
public:
    GroundBalance(float mu = 0.05f) : w_(0.0f), mu_(mu), frozen_(false) {}
    /* Frozen = tracking off: keep subtracting with the held coefficient but
     * stop adapting (classic "do not re-balance under the coil" behaviour). */
    void set_frozen(bool f) { frozen_ = f; }
    bool frozen() const { return frozen_; }
    float update(float primary, float reference) {
        const float y = primary - w_ * reference;
        if (frozen_) return y;
        const float denom = 1.0f + reference * reference;
        w_ += mu_ * y * reference / denom;
        if (w_ > 8.0f) w_ = 8.0f;
        if (w_ < -8.0f) w_ = -8.0f;
        return y;
    }
    float coefficient() const { return w_; }
    void reset() { w_ = 0.0f; frozen_ = false; }
private:
    float w_, mu_;
    bool frozen_;
};

/* CFAR-like noise estimator with explicit hold so a target cannot raise
 * its own threshold ("threshold pumping", a known v16.x failure mode). */
class NoiseFloor {
public:
    NoiseFloor() : nf_(8.0f), hold_(0), cont_(0) {}
    float threshold(float sens) const {
        const float ds = 20.0f - sens;
        const float base = 2.0f + ds;
        const float from_noise = nf_ * (16.0f + ds * 2.0f) / 128.0f;
        return (base > from_noise) ? base : from_noise;
    }
    void learn(float noise_sample, float threshold_now,
               bool target_active, bool bump, float frame_ms, bool cfar_hold) {
        if (bump) return;
        if (cfar_hold && (target_active || noise_sample > 3.0f * threshold_now)) {
            hold_ = 8;                 /* 8 delayed frames */
            cont_ += frame_ms;
            if (cont_ < 6000.0f) return;
            nf_ += (noise_sample - nf_) * 0.03f;   /* slow drift after 6 s */
        } else if (hold_ > 0) {
            --hold_;
            cont_ = 0;
        } else {
            cont_ = 0;
            const float capped = (noise_sample > threshold_now * 0.5f)
                               ? threshold_now * 0.5f : noise_sample;
            nf_ += (capped - nf_) * 0.03f;
        }
        if (nf_ < 2.0f) nf_ = 2.0f;
    }
    float value() const { return nf_; }
    void reset() { nf_ = 8.0f; hold_ = 0; cont_ = 0; }
private:
    float nf_; uint8_t hold_; float cont_;
};

/* Detects a mechanical knock on the coil: a sudden jump in the late taps. */
class BumpGuard {
public:
    BumpGuard() : prev_(0.0f), noise_(12.0f), guard_(0.0f) {}
    float update(float late_sum, float frame_ms, bool enabled) {
        if (!enabled) { guard_ = 0; prev_ = late_sum; return 0; }
        const float jump = late_sum - prev_;
        prev_ = late_sum;
        const float mag = (jump < 0) ? -jump : jump;
        guard_ *= (frame_ms > 40.0f) ? 0.75f : 0.875f;
        if (mag > 10.0f + 0.5f * noise_)
            guard_ = mag * 3.0f > 2000.0f ? 2000.0f : mag * 3.0f;
        else
            noise_ += 0.03f * (mag - noise_);
        return guard_;
    }
    void reset() { prev_ = 0; noise_ = 12; guard_ = 0; }
private:
    float prev_, noise_, guard_;
};

/* 1-D constant-state Kalman smoother for the detection signal.
 * q = process noise variance, r = measurement noise variance. */
class Kalman1D {
public:
    Kalman1D(float q = 4000.0f, float r = 45000.0f) : x_(0.0f), p_(1e6f), q_(q), r_(r), init_(false) {}
    void set_noise(float q, float r) { q_ = q; r_ = r; }
    float push(float z) {
        if (!init_) { x_ = z; p_ = r_; init_ = true; return x_; }
        p_ += q_;
        const float k = p_ / (p_ + r_);
        x_ += k * (z - x_);
        p_ *= (1.0f - k);
        return x_;
    }
    float value() const { return x_; }
    void reset() { x_ = 0.0f; p_ = 1e6f; init_ = false; }
private:
    float x_, p_, q_, r_;
    bool init_;
};

/* ---------------- equivalent-time decay curve / ID ------------------- */
class DecayEstimator {
public:
    DecayEstimator();
    void add(uint8_t bin, uint16_t adc);
    void reset();
    bool ready() const { return filled_ >= 20; }
    void snapshot(uint16_t *dst) const;
    /* Weighted log-domain fit of A(t)=A0*exp(-t/tau). Returns tau in us. */
    float fitTau(float bin_width_us) const;
    int count() const { return filled_; }
private:
    double sum_[ET_BINS];
    uint16_t hits_[ET_BINS];
    int filled_;
    uint16_t base_[ET_BINS];
    uint8_t base_n_;
};

/* ID used by FelezJoo since v15.5: ID10 = 140*log2(tau_us*10) - 365.
 * tau=1us -> 100, tau=4us -> 380, tau=16us -> 660, tau=64us -> 940. */
int16_t id_from_tau(float tau_us);
float tau_from_id(int16_t id10);

/* FE from the ratio of decay slopes (same idea as v16.19 FE_K=2). */
int16_t fe_from_taps(const float signed_lp[TAP_COUNT]);

/* Depth model A(z) = K*(a^2/(a^2+z^2))^3, inverted for z. */
float depth_from_amplitude(float amplitude, float threshold,
                           float coil_radius_cm, float ref_amp,
                           float ref_depth_cm);

/* Fixed thresholds used by the classification stage. */
int16_t iron_gate_level(uint8_t iron_reject);
uint8_t classify(int16_t id10, int16_t fe, const Config &cfg);

/* ---------------- full per-frame pipeline ---------------------------- */
class PulseDSP {
public:
    PulseDSP();
    void reset();
    Detection process(const PulseFrame &f, const Config &c);

    /* Feed one raw ADC sample (called from the ADC ISR at 1 MHz).
     * bin = phase of the equivalent-time sweep, set by the pulse counter. */
    void adc_sample(uint16_t raw, uint8_t bin);

    /* Called once per TX pulse after the gated windows have been summed. */
    void pulse_done();
    /* Copy the 40-bin equivalent-time curve for the phone UI. */
    void curve_snapshot(uint16_t *dst) const { decay_.snapshot(dst); }
    bool curve_ready() const { return decay_.ready(); }

private:
    Median<3> med3_;
    Median<5> med5_;
    EMA fast_, slow_;
    Biquad notch50_, notch60_;
    Kalman1D kalman_;
    GroundBalance gb_;
    NoiseFloor nf_;
    BumpGuard bump_;
    DecayEstimator decay_;
    float strength_filtered_;
    float snr_filtered_;
    float prev_late_;
    uint8_t spike_run_;
    int16_t id_smooth_, fe_smooth_;
    uint8_t id_init_, fe_init_;
    uint16_t pulse_index_;
    bool active_;
};

/* ---------------- 3D scan fusion (runs on ESP32) --------------------- */
struct ScanSample {
    int16_t x_cm, y_cm, z_cm;
    float amplitude;
    uint8_t cls, quality;
};

class ScanMap {
public:
    static const int W = 64;          /* 2 cm cells over a 128 cm field */
    static const float CELL_CM;
    static const int DEPTH_BINS = 40; /* 2.5 cm bins to 1 m */

    ScanMap();
    void clear();
    /* confidence-weighted accumulation; returns true if a cell improved */
    bool add(const ScanSample &s);
    float peak(int cx, int cy, int dz) const;
    uint8_t classAt(int cx, int cy, int dz) const;
    int peakDepthBin(int cx, int cy) const;
    float maxAmplitude() const { return max_; }
    int samples() const { return n_; }
private:
    float grid_[W * W * DEPTH_BINS];
    uint8_t cls_[W * W * DEPTH_BINS];
    float max_;
    int n_;
};

} /* namespace fjdsp */

#endif /* FJ_DSP_H */
