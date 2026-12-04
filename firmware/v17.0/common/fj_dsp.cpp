#include "fj_dsp.h"

#include <math.h>
#include <string.h>

namespace fjdsp {

static float clampf(float v, float lo, float hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

/* ---------------- Biquad -------------------------------------------- */
Biquad Biquad::notch(float f0, float fs, float q) {
    Biquad b;
    const float w0 = 2.0f * 3.14159265f * f0 / fs;
    const float cw = cosf(w0), sw = sinf(w0);
    const float alpha = sw / (2.0f * q);
    b.b0_ = 1.0f; b.b1_ = -2.0f * cw; b.b2_ = 1.0f;
    const float a0 = 1.0f + alpha;
    b.a1_ = (-2.0f * cw) / a0;
    b.a2_ = (1.0f - alpha) / a0;
    b.b0_ /= a0; b.b1_ /= a0; b.b2_ /= a0;
    return b;
}

Biquad Biquad::lowpass(float f0, float fs, float q) {
    Biquad b;
    const float w0 = 2.0f * 3.14159265f * f0 / fs;
    const float cw = cosf(w0), sw = sinf(w0);
    const float alpha = sw / (2.0f * q);
    const float a0 = 1.0f + alpha;
    b.b0_ = ((1.0f - cw) * 0.5f) / a0;
    b.b1_ = (1.0f - cw) / a0;
    b.b2_ = b.b0_;
    b.a1_ = (-2.0f * cw) / a0;
    b.a2_ = (1.0f - alpha) / a0;
    return b;
}

/* ---------------- Decay estimator ----------------------------------- */
DecayEstimator::DecayEstimator() { reset(); }

void DecayEstimator::reset() {
    for (int i = 0; i < ET_BINS; ++i) { sum_[i] = 0; hits_[i] = 0; base_[i] = 4095; }
    filled_ = 0;
}

void DecayEstimator::add(uint8_t bin, uint16_t adc) {
    if (bin >= ET_BINS) return;
    if (hits_[bin] == 0) { sum_[bin] = adc; }
    else sum_[bin] = sum_[bin] * 0.92 + adc * 0.08;
    if (adc < base_[bin]) base_[bin] = adc;
    if (hits_[bin] < 65535) ++hits_[bin];
    if (hits_[bin] == 1) ++filled_;
}

void DecayEstimator::snapshot(uint16_t *dst) const {
    for (int i = 0; i < ET_BINS; ++i)
        dst[i] = (uint16_t)(hits_[i] ? (sum_[i] > 0 ? sum_[i] : 0) : 0);
}

float DecayEstimator::fitTau(float bin_width_us, bool reject_nonexp) const {
    if (filled_ < 20) return 0.0f;

    /* Baseline of the curve: the average of the quietest 8 bins. */
    double quiet[ET_BINS];
    int nq = 0;
    for (int i = 0; i < ET_BINS; ++i) {
        if (hits_[i] == 0) continue;
        quiet[nq++] = (double)base_[i];
    }
    for (int i = 1; i < nq; ++i) {
        const double key = quiet[i]; int j = i - 1;
        while (j >= 0 && quiet[j] > key) { quiet[j + 1] = quiet[j]; --j; }
        quiet[j + 1] = key;
    }
    const int take = nq < 8 ? nq : 8;
    double base = 0;
    for (int i = 0; i < take; ++i) base += quiet[i];
    base /= (take > 0 ? take : 1);

    /* Weighted regression of ln(A) versus time; weights = A^2. */
    double sw = 0, sx = 0, sy = 0, sxx = 0, sxy = 0;
    for (int i = 0; i < ET_BINS; ++i) {
        if (hits_[i] < 2) continue;
        const double amp = sum_[i] - base;
        if (amp < 3.0) continue;
        const double w = amp * amp;
        const double x = (double)i * bin_width_us;
        const double y = log(amp);
        sw += w; sx += w * x; sy += w * y; sxx += w * x * x; sxy += w * x * y;
    }
    if (sw <= 0) return 0.0f;
    const double den = sw * sxx - sx * sx;
    if (den <= 1e-9) return 0.0f;
    const double slope = (sw * sxy - sx * sy) / den;
    if (slope >= -1e-6) return 0.0f;

    /* v17.1 F_IAV: goodness-of-fit check. A clean exponential decay has a
     * small weighted residual; an EMI-contaminated curve does not. */
    if (reject_nonexp) {
        const double intercept = (sy - slope * sx) / sw;
        double resid = 0, total = 0;
        for (int i = 0; i < ET_BINS; ++i) {
            if (hits_[i] < 2) continue;
            const double amp = sum_[i] - base;
            if (amp < 3.0) continue;
            const double w = amp * amp;
            const double x = (double)i * bin_width_us;
            const double resid_i = log(amp) - (intercept + slope * x);
            resid += w * resid_i * resid_i;
            total += w;
        }
        if (total <= 0) return 0.0f;
        const double nrm = sqrt(total > 1.0 ? total : 1.0);
        if (sqrt(resid) / nrm > 0.25) return 0.0f;   /* not exponential */
    }

    const float tau = (float)(-1.0 / slope);
    return (tau > 200.0f) ? 0.0f : tau;
}

/* ---------------- ID / FE / depth ----------------------------------- */
int16_t id_from_tau(float tau_us) {
    if (!(tau_us > 0.05f) || tau_us > 300.0f) return -1;
    const float v = 140.0f * logf(tau_us * 10.0f) * 1.44269504f - 365.0f;
    return (int16_t)clampf(v, 0.0f, 990.0f);
}

float tau_from_id(int16_t id10) {
    if (id10 < 0) return 0.0f;
    return exp2f((id10 + 365.0f) / 140.0f) / 10.0f;
}

int16_t fe_from_taps(const float lp[TAP_COUNT]) {
    const float a0 = fabsf(lp[0]), a1 = fabsf(lp[1]), a3 = fabsf(lp[3]);
    if (a0 < 1.0f || a3 < 0.5f || a1 <= a3 || a0 <= a1) return -1;
    const float e = logf(a0 / a1) / 0.69314718f;
    const float l = logf(a1 / a3) / 0.69314718f;
    if (l <= 0.01f || e < 0.01f) return -1;
    return (int16_t)clampf(2.0f * 100.0f * e / l, 0.0f, 400.0f);
}

float depth_from_amplitude(float amplitude, float threshold,
                           float coil_radius_cm, float ref_amp,
                           float ref_depth_cm) {
    /* BUGFIX 12: no depth when there is no detection. */
    if (amplitude <= threshold) return -1.0f;
    const float a2 = coil_radius_cm * coil_radius_cm;
    if (a2 <= 0) return -1;
    float ref = ref_amp;
    if (ref <= 0) ref = fmaxf(threshold, 1.0f) * 64.0f;
    float zr = (ref_amp > 0) ? ref_depth_cm : 10.0f;
    if (zr <= 0) zr = 10.0f;
    const float ratio = clampf(amplitude / ref, 0.001f, 1e6f);
    const float growth = powf(1.0f / ratio, 1.0f / 3.0f);  /* A(z) falls with z */
    const float z2 = (zr * zr + a2) * growth - a2;
    if (z2 <= 0) return 0.0f;
    return clampf(sqrtf(z2), 0.0f, 999.0f);
}

int16_t iron_gate_level(uint8_t iron_reject) {
    /* v16.19P-compatible gate: 350 - 10*n, floored at 200 so that a noisy FE
     * estimate can never drag the gate all the way to zero.  The floor is NOT
     * an "always-on iron filter": iron_reject == 0 must still mean OFF, see
     * classify() below (that is how the real v16.19P firmware behaves). */
    const int16_t g = (int16_t)(350 - 10 * (int)iron_reject);
    return (g < 200) ? 200 : g;
}

uint8_t classify(int16_t id10, int16_t fe, const Config &cfg) {
    /* BUGFIX 11: when the iron filter is enabled the iron test must run BEFORE
     * the gold window, otherwise large iron lands in "gold" just because its
     * ID number happens to fall in 150..600.  With iron_reject == 0 the user
     * asked for "no iron rejection", so the gate is skipped entirely (same
     * semantics as v16.19P: `if (cfg.iron_reject && fe >= 0 && fe > iron_gate())`).
     * Before this fix the floor of 200 made iron_reject == 0 behave like
     * iron_reject == 15, i.e. the OFF setting could never be selected. */
    if (cfg.iron_reject != 0) {
        const int16_t gate = iron_gate_level(cfg.iron_reject);
        if (fe >= 0 && fe > gate) return 1;                     /* CLS_IRON */
    }
    if (id10 >= 150 && id10 <= 600) return 3;                   /* gold window */
    if (id10 < 0) return 6;                                    /* unknown */
    return 2;                                                  /* non-ferrous */
}

/* ---------------- PulseDSP ------------------------------------------ */
PulseDSP::PulseDSP()
    : notch50_(Biquad::notch(50, 200, 6)),
      notch60_(Biquad::notch(60, 200, 6)), kalman_(), gb_(0.05f), nf_(), bump_(),
      strength_filtered_(0), snr_filtered_(0), prev_late_(0.0f),
      prev_primary_(0.0f), sens_eff_(10.0f), spike_run_(0),
      id_smooth_(-1), fe_smooth_(-1),
      id_init_(0), fe_init_(0), pulse_index_(0), last_fs_(200.0f), active_(false)
{
    for (int i = 0; i < TAP_COUNT; ++i) { fast_[i].set(0.25f); slow_[i].set(0.08f); }
}

void PulseDSP::reset() {
    for (int i = 0; i < TAP_COUNT; ++i) {
        med3_[i].reset(); med5_[i].reset();
        fast_[i].reset(); slow_[i].reset();
    }
    notch50_.reset(); notch60_.reset(); gb_.reset(); nf_.reset();
    kalman_.reset(); bump_.reset(); decay_.reset(); mains_.reset();
    strength_filtered_ = 0; snr_filtered_ = 0;
    prev_late_ = 0.0f; prev_primary_ = 0.0f; sens_eff_ = 10.0f;
    spike_run_ = 0;
    id_smooth_ = fe_smooth_ = -1; id_init_ = fe_init_ = 0;
    last_fs_ = 200.0f;
    active_ = false;
}

void PulseDSP::adc_sample(uint16_t raw, uint8_t bin) { decay_.add(bin, raw); }
void PulseDSP::pulse_done() { ++pulse_index_; }

Detection PulseDSP::process(const PulseFrame &f, const Config &c) {
    Detection d;
    uint8_t nmin = f.n[0];
    for (int i = 1; i < TAP_COUNT; ++i) if (f.n[i] < nmin) nmin = f.n[i];
    if (nmin == 0 || f.sat > 10) {
        d.flags |= 0x01;              /* overload */
        d.cls = 5;
        active_ = false;
        return d;
    }

    gb_.set_frozen(c.tracking == 0);

    const float late_now = (float)f.sum[TAP_COUNT - 1] * 16.0f / (float)f.n[TAP_COUNT - 1];

    /* v17.1 F_AUTO_NOTCH: feed the mains detector from the late tap. */
    if (c.filters & F_AUTO_NOTCH) mains_.push(late_now, c.frame_rate_hz);

    const bool moving = fabsf(late_now - prev_late_) > 300.0f;
    prev_late_ = late_now;
    const bool dual = (c.filters & F_DUAL_SPEED) != 0;

    /* BUGFIX 15: every tap has its OWN filter chain now. */
    float lp[TAP_COUNT];
    for (int i = 0; i < TAP_COUNT; ++i) {
        const float q4 = (float)f.sum[i] * 16.0f / (float)f.n[i];
        float v = (c.filters & F_MEDIAN5) ? med5_[i].push(q4)
                : (c.filters & F_MEDIAN3) ? med3_[i].push(q4) : q4;
        const float alpha = (c.ground_level >= 7) ? 0.08f : 0.25f;
        fast_[i].set(alpha);
        const float vf = fast_[i].push(v);
        const float vs = slow_[i].push(v);
        lp[i] = dual ? (moving ? vf : vs) : vf;
    }

    int taps = 1 + (c.integration_us > 16) + (c.integration_us > 32) +
               (c.integration_us > 48);
    if (taps > TAP_COUNT) taps = TAP_COUNT;

    float primary = 0;
    for (int i = 0; i < taps; ++i) primary += lp[i];

    /* v17.1 F_BOXCAR2: two-frame boxcar (+3 dB SNR on steady targets).
     * Only applied while NOT moving so the response stays snappy. */
    if ((c.filters & F_BOXCAR2) && !moving) {
        primary = 0.5f * (primary + prev_primary_);
    }
    prev_primary_ = primary;

    if (c.filters & F_ADAPT_GB) {
        /* P1-11 fix: normalise to ~ADC units so NLMS denom = 1 + ref^2 adapts. */
        primary = gb_.update(primary * 0.001f, lp[TAP_COUNT - 1] * 0.001f) * 1000.0f;
    }

    /* P1-10 fix: recompute notch biquads when frame_rate_hz changes. */
    if (c.frame_rate_hz >= 120.0f && fabsf(c.frame_rate_hz - last_fs_) > 1.0f) {
        notch50_ = Biquad::notch(50.0f, c.frame_rate_hz, 6.0f);
        notch60_ = Biquad::notch(60.0f, c.frame_rate_hz, 6.0f);
        last_fs_ = c.frame_rate_hz;
    }

    /* v17.1 F_AUTO_NOTCH: use the detected mains component. */
    if (c.filters & F_AUTO_NOTCH) {
        const int hz = mains_.detect();
        if (hz == 50) primary = notch50_.process(primary);
        else if (hz == 60) primary = notch60_.process(primary);
    } else {
        if (c.filters & F_NOTCH50) primary = notch50_.process(primary);
        if (c.filters & F_NOTCH60) primary = notch60_.process(primary);
    }
    if (c.filters & F_KALMAN)  primary = kalman_.push(primary);

    const float guard = bump_.update(lp[2] + lp[3], 1000.0f / c.frame_rate_hz,
                                     (c.filters & F_BUMP_GUARD) != 0);
    if (guard > 0.5f) d.flags |= 0x08;

    /* v17.1 F_AUTOSENS: soft AGC. High noise floor -> lower the effective
     * sensitivity (raise the threshold) and vice versa; bounded 1..20. */
    float sens = c.sens;
    if (c.filters & F_AUTOSENS) {
        const float nf = nf_.value();
        if (nf > 16.0f) sens -= (nf - 16.0f) * 0.25f;
        else if (nf < 10.0f) sens += (10.0f - nf) * 0.10f;
        sens = clampf(sens, 1.0f, 20.0f);
    }
    sens_eff_ = sens;

    const float raw_strength = fabsf(primary);
    const float thr = nf_.threshold(sens) + guard;
    d.threshold = thr;
    d.noise = nf_.value();
    d.baseline = lp[TAP_COUNT - 1];

    /* Spike kill: a target must persist for 2 consecutive frames.
     * BUGFIX 16: honoured in every mode now. */
    if (raw_strength > thr) spike_run_ = (spike_run_ < 3) ? (uint8_t)(spike_run_ + 1) : 3;
    else spike_run_ = 0;
    const bool spike_ok = (c.filters & F_SPIKE_KILL) ? (spike_run_ >= 2) : true;

    if (c.filters & F_CFAR_HOLD) {
        if (!active_ && raw_strength > thr && spike_ok) active_ = true;
        else if (active_ && raw_strength < 0.75f * thr) active_ = false;
    } else {
        active_ = raw_strength > thr && spike_ok;
    }

    /* BUGFIX 14: noise is learned from the LATE tap (lp[3]) — the early
     * tap carries the target signal itself and must not feed the noise
     * floor. Capping inside learn() is unconditional now. */
    nf_.learn(fabsf(lp[TAP_COUNT - 1]), thr, active_, guard > 0.5f,
              1000.0f / c.frame_rate_hz, (c.filters & F_CFAR_HOLD) != 0);

    strength_filtered_ += 0.35f * (raw_strength - strength_filtered_);
    d.strength = strength_filtered_;
    d.snr = d.noise > 0 ? d.strength / d.noise : 0;
    snr_filtered_ += 0.2f * (d.snr - snr_filtered_);
    d.snr = snr_filtered_;

    /* ID: equivalent-time decay fit; tap-ratio fallback when ET not ready.
     * v17.1 F_IAV: non-exponential curves are rejected from the fit.
     * P1-03 fix: use c.bin_width_us (1.0 us on STM32 TIM3) instead of 1.6 us. */
    float tau = 0;
    if (c.filters & F_ET_ID)
        tau = decay_.fitTau(c.bin_width_us, (c.filters & F_IAV) != 0);
    int16_t id = -1;
    if (tau > 0) id = id_from_tau(tau);
    if (id < 0) {
        const float a0 = fabsf(lp[0]), a1 = fabsf(lp[1]);
        if (a1 > 0.5f && a0 > a1) {
            const float e = logf(a0 / a1) / 0.69314718f;
            if (e > 0.01f) {
                const float t10 = 16.0f * 10.0f / (0.69314718f * e);
                id = id_from_tau(t10 / 10.0f);
            }
        }
    }
    if (id >= 0) {
        if (!id_init_) { id_smooth_ = id; id_init_ = 1; }
        else id_smooth_ += (id - id_smooth_) / 4;
    }
    const int16_t fe = fe_from_taps(lp);
    if (fe >= 0) {
        if (!fe_init_) { fe_smooth_ = fe; fe_init_ = 1; }
        else fe_smooth_ += (fe - fe_smooth_) / 4;
    }
    d.id10 = id_init_ ? id_smooth_ : -1;
    d.fe = fe_init_ ? fe_smooth_ : -1;
    d.tau_us = tau;

    if (active_) {
        const uint8_t raw_cls = classify(d.id10, d.fe, c);
        d.cls = (c.target_mask & (1u << (raw_cls - 1))) ? raw_cls : 0;
    } else {
        d.cls = 0;
    }
    d.depth_cm = (int16_t)depth_from_amplitude(d.strength, thr, c.coil_radius_cm,
                                               c.ref_amp, c.ref_depth_cm);
    float q = 40.0f + 6.0f * d.snr;
    if (d.id10 < 0) q -= 20.0f;
    if (guard > 0.5f) q -= 30.0f;
    d.quality = (uint8_t)clampf(q, 0.0f, 100.0f);
    return d;
}

/* ---------------- ScanMap ------------------------------------------- */
const float ScanMap::CELL_CM = 2.0f;

ScanMap::ScanMap() { clear(); }

void ScanMap::clear() {
    memset(grid_, 0, sizeof(grid_));
    memset(votes_, 0, sizeof(votes_));
    memset(cls_, 0, sizeof(cls_));
    max_ = 0; n_ = 0;
}

static int cell_index(int v_cm) {
    int i = (int)((v_cm + 64.0f) / ScanMap::CELL_CM);
    return (i < 0) ? 0 : ((i >= ScanMap::W) ? ScanMap::W - 1 : i);
}

bool ScanMap::add(const ScanSample &s) {
    const int ix = cell_index(s.x_cm);
    const int iy = cell_index(s.y_cm);
    int dz = (int)(fabsf((float)s.z_cm) / 2.5f);
    if (dz < 0) dz = 0;
    if (dz >= DEPTH_BINS) dz = DEPTH_BINS - 1;
    const unsigned idx = (unsigned)(ix * W + iy) * DEPTH_BINS + (unsigned)dz;
    const float w = (s.quality > 0) ? (float)s.quality / 100.0f : 0.1f;
    const float add = fabsf(s.amplitude) * w;
    grid_[idx] += add;
    /* BUGFIX 17 / P1-28 fix: real confidence-weighted class voting
     * (Boyer-Moore weighted majority) instead of first-wins/last-wins. */
    if (s.cls > 0) {
        if (cls_[idx] == 0) {
            cls_[idx] = s.cls;
            votes_[idx] = w;
        } else if (s.cls == cls_[idx]) {
            votes_[idx] += w;
        } else {
            votes_[idx] -= w;
            if (votes_[idx] < 0.0f) {
                cls_[idx] = s.cls;
                votes_[idx] = -votes_[idx];
            }
        }
    }
    if (grid_[idx] > max_) max_ = grid_[idx];
    ++n_;
    return true;
}

float ScanMap::peak(int cx, int cy, int dz) const {
    if (cx < 0 || cy < 0 || dz < 0 || cx >= W || cy >= W || dz >= DEPTH_BINS) return 0;
    return grid_[(unsigned)(cx * W + cy) * DEPTH_BINS + (unsigned)dz];
}

uint8_t ScanMap::classAt(int cx, int cy, int dz) const {
    if (cx < 0 || cy < 0 || dz < 0 || cx >= W || cy >= W || dz >= DEPTH_BINS) return 0;
    return cls_[(unsigned)(cx * W + cy) * DEPTH_BINS + (unsigned)dz];
}

int ScanMap::peakDepthBin(int cx, int cy) const {
    int best = 0; float mv = -1;
    for (int z = 0; z < DEPTH_BINS; ++z) {
        const float v = peak(cx, cy, z);
        if (v > mv) { mv = v; best = z; }
    }
    return (mv > 0) ? best : -1;
}

} /* namespace fjdsp */
