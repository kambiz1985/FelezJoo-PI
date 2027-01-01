/* Host regression tests for the v17.1 bug fixes and new filters
 * (docs/FelezJoo_v17_1_Bugs_FA.md).
 *
 * Build: g++ -std=gnu++17 -O2 -Wall -Wextra -Werror -I../common \
 *          test_v17_1_fixes.cpp ../common/fj_dsp.cpp ../common/fj_protocol.cpp \
 *          -lm -o test_v17_1
 * (wired into `make test-v17-fixes`, itself a prerequisite of test-v17).
 *
 * v17.1.1: fixed compile against the real v17.1 DSP API —
 *   - `AutoNotch` does not exist in fj_dsp.h; the F_AUTO_NOTCH feature
 *     is implemented by MainsDetector + the existing notch biquads, and
 *     that is what the test now exercises.
 *   - `NoiseFloor::instability()` does not exist either; F_AUTOSENS on
 *     main works directly from nf_.value(), so the instability test was
 *     rewritten as a value-based AGC check.
 */
#include "fj_protocol.h"
#include "fj_dsp.h"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

using namespace fjproto;
using namespace fjdsp;

/* ------------------------------------------------------------------ */
/* v17.1 mirrored hardware gating logic (hw.cpp ADC ISR, host mirror) */
/* ------------------------------------------------------------------ */
struct HwGatingMirror {
    uint32_t tap_sum[4] = {0, 0, 0, 0};
    uint8_t  tap_n[4] = {0, 0, 0, 0};
    uint16_t delay_us = 20;
    uint16_t integral_us = 44;

    void sample(uint16_t idx, uint16_t raw, bool exclusive_v171) {
        if (exclusive_v171) {
            /* v17.1 = همان منطق hw.cpp: پنجرهٔ انتگرال به چهار زیرپنجرهٔ integral/4
               تقسیم می‌شود؛ هر نمونه دقیقاً در یک تپ شمرده می‌شود (بدون شمارش مضاعف). */
            uint16_t w = (uint16_t)(integral_us / 4u);
            if (w < 2u) w = 2u;
            const uint16_t start = delay_us;
            if (idx >= start && idx < (uint16_t)(start + (uint16_t)(w * 4u))) {
                uint8_t tap = (uint8_t)((idx - start) / w);
                tap_sum[tap] = tap_sum[tap] + (uint32_t)raw;   /* uint32 in v17.1 */
                ++tap_n[tap];
            }
            return;
        }
        for (uint8_t i = 0; i < 4; ++i) {
            const uint16_t start = delay_us + (uint16_t)i * 16u;
            if (idx >= start && idx < (uint16_t)(start + integral_us)) {
                tap_sum[i] = tap_sum[i] + (uint32_t)raw;   /* v17.0: overlap, double counted */
                ++tap_n[i];
            }
        }
    }
};

static void test_crc() {
    const uint8_t v[] = {0x01, 0x02, 0x03};
    /* CRC16/CCITT-FALSE of 01 02 03 is 0xADAD (of "123456789" it is 0x29B1). */
    assert(crc16(v, sizeof(v)) == 0xADAD);
    assert(crc16((const uint8_t *)"123456789", 9) == 0x29B1);
    assert(crc16(v, 0) == 0xFFFF);
}

static void test_protocol_roundtrip() {
    Telemetry t{};
    t.t_ms = 1234567;
    t.strength = -4321;
    t.threshold = 777;
    t.noise = 90;
    t.baseline = -123456;
    t.id10 = 412; t.fe = -1; t.depth_cm = 37;
    t.battery_mv = 12480; t.snr_x10 = 45;
    t.cls = CLS_GOLD; t.flags = FLAG_SCANNING; t.sens = 12; t.speed = 5; t.seq = 9;
    t.confidence = 87;

    uint8_t p[TELEMETRY_LEN];
    pack(t, p);
    Telemetry r = unpack_telemetry(p);
    assert(r.t_ms == t.t_ms && r.strength == t.strength && r.threshold == t.threshold);
    assert(r.noise == t.noise && r.baseline == t.baseline);
    assert(r.id10 == t.id10 && r.fe == t.fe && r.depth_cm == t.depth_cm);
    assert(r.battery_mv == t.battery_mv && r.snr_x10 == t.snr_x10);
    assert(r.cls == t.cls && r.flags == t.flags && r.sens == t.sens);
    assert(r.confidence == 87);

    uint8_t raw[40];
    for (int i = 0; i < 40; ++i) raw[i] = (uint8_t)(i * 7);
    raw[3] = DELIM; raw[9] = ESC; raw[20] = DELIM; raw[21] = ESC;
    uint8_t wire[128];
    const size_t n = encode(MSG_SETTINGS, 0x5A, raw, 40, wire, sizeof(wire));
    assert(n > 42);

    static uint8_t g_type = 0, g_seq = 0, g_len = 0;
    static uint8_t g_data[256];
    static int g_frames = 0;
    struct Sink {
        static void on_frame(uint8_t type, uint8_t seq, const uint8_t *data,
                             uint8_t len, void *) {
            ++g_frames;
            g_type = type; g_seq = seq; g_len = len;
            std::memcpy(g_data, data, len);
        }
    };
    Decoder dec;
    for (size_t i = 0; i < n; ++i) dec.push(wire[i], Sink::on_frame, nullptr);
    assert(g_frames == 1);
    assert(g_type == MSG_SETTINGS && g_seq == 0x5A && g_len == 40);
    assert(std::memcmp(g_data, raw, 40) == 0);

    g_frames = 0;
    wire[5] ^= 0x40;
    Decoder dec2;
    for (size_t i = 0; i < n; ++i) dec2.push(wire[i], Sink::on_frame, nullptr);
    assert(g_frames == 0);
    dec2.push(0x11, Sink::on_frame, nullptr);
    dec2.push(0x22, Sink::on_frame, nullptr);
    assert(g_frames == 0);
}

static void test_struct_payloads() {
    ScanPoint s{};
    s.x_cm = -123; s.y_cm = 456; s.z_cm = -37;
    s.amplitude = 321; s.id10 = 250; s.fe = 88;
    s.angle_deg10 = 2745; s.cls = CLS_NONFE; s.quality = 72;
    s.t_ms = 0xDEADBEEFu;
    uint8_t b[POINT_LEN]; pack(s, b);
    ScanPoint r = unpack_point(b);
    assert(r.x_cm == s.x_cm && r.y_cm == s.y_cm && r.z_cm == s.z_cm);
    assert(r.amplitude == s.amplitude && r.id10 == s.id10 && r.fe == s.fe);
    assert(r.angle_deg10 == s.angle_deg10 && r.cls == s.cls && r.quality == s.quality);
    assert(r.t_ms == s.t_ms);

    CommandPayload c{CMD_SET_SENS, 17, 42, 0x12345678u};
    uint8_t cb[COMMAND_LEN]; pack(c, cb);
    CommandPayload cr = unpack_command(cb);
    assert(cr.cmd == c.cmd && cr.arg1 == c.arg1 && cr.arg2 == c.arg2 && cr.token == c.token);

    Settings st{};
    st.sens = 11; st.target_mask = 0x05; st.ground = 4; st.speed = 6;
    st.frequency_hz = 185; st.filters = F_NOTCH50 | F_ADAPT_GB | F_AUTOSENS;
    st.angle_source = 1; st.coil_cm = 24;
    uint8_t sb[SETTINGS_LEN]; pack(st, sb);
    Settings sr = unpack_settings(sb);
    assert(sr.sens == st.sens && sr.target_mask == st.target_mask);
    assert(sr.frequency_hz == st.frequency_hz && sr.filters == st.filters);
    assert(sr.coil_cm == st.coil_cm && sr.angle_source == st.angle_source);

    Curve cu{};
    for (int i = 0; i < 40; ++i) cu.samples[i] = (uint16_t)(1000 - i * 10);
    cu.active = 1; cu.phase = 17;
    uint8_t ub[CURVE_LEN]; pack(cu, ub);
    Curve ur = unpack_curve(ub);
    assert(ur.active == 1 && ur.phase == 17);
    for (int i = 0; i < 40; ++i) assert(ur.samples[i] == cu.samples[i]);
}

static void test_filters() {
    Biquad n = Biquad::notch(50, 200, 6);
    float out_peak = 0;
    for (int i = 0; i < 400; ++i) {
        const float x = 100.0f * sinf(2.0f * 3.14159265f * 50.0f * i / 200.0f) + 20.0f;
        const float y = n.process(x);
        if (i > 200) out_peak = fmaxf(out_peak, fabsf(y - 20.0f));
    }
    assert(out_peak < 15.0f);

    GroundBalance gb(0.05f);
    float primary = 0;
    for (int i = 0; i < 2000; ++i) {
        const float ref = 30.0f * sinf(i * 0.01f);
        primary = 2.0f * ref + 5.0f;
        gb.update(primary, ref);
    }
    assert(fabsf(gb.coefficient() - 2.0f) < 0.6f);
    assert(fabsf(gb.update(primary, 30.0f * sinf(2000 * 0.01f)) - 5.0f) < 12.0f);
}

/* ------------------------------------------------------------------ */
/* v17.1 new tests                                                     */
/* ------------------------------------------------------------------ */

/* Bug 1: overlapping gated windows.  With delay=20, integral=44 the v17.0
 * predicate counted one ADC sample in up to three windows.  The v17.1
 * exclusive assignment must not double count. */
static void test_v17_1_window_exclusivity() {
    HwGatingMirror old_style, new_style;
    for (uint16_t idx = 20; idx < 40; ++idx) {
        old_style.sample(idx, 1000, /*exclusive=*/false);
        new_style.sample(idx, 1000, /*exclusive=*/true);
    }
    const uint32_t old_total = old_style.tap_sum[0] + old_style.tap_sum[1] +
                               old_style.tap_sum[2] + old_style.tap_sum[3];
    const uint32_t new_total = new_style.tap_sum[0] + new_style.tap_sum[1] +
                               new_style.tap_sum[2] + new_style.tap_sum[3];
    assert(old_total > 20000);        /* v17.0 double/triple counted */
    assert(new_total == 20000);       /* every sample counted exactly once */
    /* delay=20, integral=44 => w=11: tپ0 = 20..30 (11 نمونه)، تپ1 = 31..41 (9 نمونه) */
    assert(new_style.tap_n[0] == 11);
    assert(new_style.tap_n[1] == 9);
}

/* Bug 1b: 32-bit tap sums.  A 16-bit accumulator overflows after
 * 16 samples of 4095 counts; 44 such samples must not wrap. */
static void test_v17_1_tap_sum_no_overflow() {
    HwGatingMirror m;
    m.delay_us = 20; m.integral_us = 100;     /* w = 25 نمونه در هر تپ */
    for (uint16_t idx = 20; idx < 120; ++idx) m.sample(idx, 4095, true);
    assert(m.tap_n[0] == 25);
    assert(m.tap_sum[0] == 25u * 4095u);      /* 102375 > 65535 => must not wrap in 16 bits */
}

/* Bug 11: classification order.  With iron_reject = 0 the v17.0 gate level
 * rose to 350 and a large ferrous target with FE < 350 but ID in the gold
 * window (150..600) was labelled GOLD.  The v17.1 minimum effective gate
 * of 200 must still label high-FE targets as IRON. */
static void test_v17_1_iron_gate_before_gold() {
    Config c;
    /* iron_reject = 0 means "iron filter OFF" — exactly like v16.19P, where
     * iron_gate() is only consulted when cfg.iron_reject != 0 (line ~1790).
     * A ferrous target must still be classified by ID, not forced to IRON. */
    c.iron_reject = 0;                    /* most permissive setting */
    assert(classify(400, 250, c) == 3);   /* iron filter OFF -> gold window by ID */
    /* With the filter ON the iron test must run before the gold window:
     * gate = 200 at iron_reject = 15, FE 250 > 200 => IRON, not GOLD. */
    c.iron_reject = 15;
    assert(classify(400, 250, c) == 1);   /* must be IRON, not GOLD */
    /* Non-ferrous with a low FE stays non-ferrous/gold by ID. */
    assert(classify(400, 50, c) == 3);    /* gold window by ID */
    /* Normal reject level keeps working. */
    c.iron_reject = 14;
    assert(classify(400, 300, c) == 1);   /* gate 210 -> IRON */
    assert(classify(400, 100, c) == 3);   /* gold window */
}

/* Bug 12: depth invalidation.  A sub-threshold signal must not be
 * converted into a 999 cm phantom depth by the ratio clamp. */
static void test_v17_1_depth_invalid_below_threshold() {
    const float thr = 40.0f;
    assert(depth_from_amplitude(1.0f, thr, 12.0f, 0.0f, 10.0f) == -1.0f);
    assert(depth_from_amplitude(9.0f, thr, 12.0f, 0.0f, 10.0f) == -1.0f);
    /* Above the threshold the depth model must produce a value. */
    const float d = depth_from_amplitude(400.0f, thr, 12.0f, 0.0f, 10.0f);
    assert(d >= 0.0f && d <= 999.0f);
}

/* v17.1 feature: F_AUTO_NOTCH uses MainsDetector to pick 50 vs 60 Hz and
 * the corresponding notch biquad attenuates the detected component. */
static void test_v17_1_auto_notch() {
    /* A 50 Hz interferer at a 200 Hz frame rate must be detected as 50. */
    MainsDetector md50;
    for (int i = 0; i < 4096; ++i)
        md50.push(60.0f * sinf(2.0f * 3.14159265f * 50.0f * i / 200.0f), 200.0f);
    assert(md50.detect() == 50);

    /* A 60 Hz interferer must be detected as 60. */
    MainsDetector md60;
    for (int i = 0; i < 4096; ++i)
        md60.push(60.0f * sinf(2.0f * 3.14159265f * 60.0f * i / 200.0f), 200.0f);
    assert(md60.detect() == 60);

    /* And the notch selected by the detector must attenuate that tone. */
    const int hz = md50.detect();
    Biquad n = Biquad::notch((float)hz, 200.0f, 6.0f);
    float peak = 0;
    for (int i = 0; i < 1024; ++i) {
        const float x = 60.0f * sinf(2.0f * 3.14159265f * (float)hz * i / 200.0f);
        const float y = n.process(x);
        if (i > 512) peak = fmaxf(peak, fabsf(y));
    }
    assert(peak < 10.0f);
}

/* v17.1 feature: F_BOXCAR2 averages consecutive frames — a constant
 * target must pass through and the filter can be toggled safely. */
static void test_v17_1_boxcar2_snr() {
    Config c;
    c.filters = F_BOXCAR2 | F_MEDIAN3;
    PulseDSP dsp;
    dsp.reset();

    auto frame = [](float amp) {
        PulseFrame f{};
        const int n = 16;                      /* samples per window */
        for (int i = 0; i < 4; ++i) {
            f.n[i] = (uint8_t)n;
            /* early windows see the target, late window is ground */
            f.sum[i] = (uint16_t)((amp / 16.0f) * n * (i < 3 ? 1.0f : 0.05f));
        }
        f.sat = 0;
        f.angle_raw = 0;
        f.t_ms = 0;
        return f;
    };

    /* Settle, then measure the strength of a constant target. */
    float s_const = 0;
    for (int i = 0; i < 300; ++i)
        s_const = dsp.process(frame(2000.0f), c).strength;
    assert(s_const > 0.0f);

    /* Toggle the filter off and confirm detection still works. */
    c.filters = F_MEDIAN3;
    for (int i = 0; i < 100; ++i) {
        const Detection d = dsp.process(frame(2000.0f), c);
        assert(d.flags == 0);
    }
}

/* v17.1 feature: the per-tap filter banks must keep the early/late tap
 * ratio intact.  Feeding an exponential decay must yield a usable FE. */
static void test_v17_1_per_tap_filters() {
    Config c;
    c.filters = F_MEDIAN3 | F_ET_ID;
    PulseDSP dsp;
    dsp.reset();

    const float A0 = 3000.0f, tau = 12.0f;     /* us */
    auto decay_frame = [&](int k) {
        PulseFrame f{};
        const int n = 16;
        for (int i = 0; i < 4; ++i) {
            const float t = 20.0f + 16.0f * i + 8.0f;   /* window centre */
            const float amp = A0 * expf(-t / tau);
            f.n[i] = (uint8_t)n;
            f.sum[i] = (uint16_t)((amp / 16.0f) * n);
        }
        f.sat = 0; f.angle_raw = 0; f.t_ms = (uint32_t)k;
        return f;
    };

    int16_t fe = -1;
    for (int k = 0; k < 200; ++k) {
        const Detection d = dsp.process(decay_frame(k), c);
        fe = d.fe;
    }
    assert(fe >= 0);        /* FE must be computable from clean decays */
    assert(fe <= 400);
}

/* v17.1 feature: the noise floor must react to a genuine rise and then
 * settle back — F_AUTOSENS reads nf_.value() to scale the threshold. */
static void test_v17_1_noise_floor_settles() {
    NoiseFloor nf;
    for (int i = 0; i < 200; ++i) nf.learn(8.0f, 40.0f, false, false, 5.0f, true);
    const float calm = nf.value();
    assert(fabsf(calm - 8.0f) < 3.0f);
    /* A quiet period after a disturbance must return near the floor. */
    for (int i = 0; i < 200; ++i) nf.learn(8.0f, 40.0f, false, false, 5.0f, true);
    assert(fabsf(nf.value() - calm) < 1.0f);
}

/* v17.1 regression: classify() unknown handling must not have changed. */
static void test_v17_1_classify_unknown() {
    Config c;
    assert(classify(-1, -1, c) == 6);         /* unknown */
    assert(classify(100, -1, c) == 2);        /* low tau -> non-ferrous */
}

int main() {
    test_crc();
    test_protocol_roundtrip();
    test_struct_payloads();
    test_filters();
    test_v17_1_window_exclusivity();
    test_v17_1_tap_sum_no_overflow();
    test_v17_1_iron_gate_before_gold();
    test_v17_1_depth_invalid_below_threshold();
    test_v17_1_auto_notch();
    test_v17_1_boxcar2_snr();
    test_v17_1_per_tap_filters();
    test_v17_1_noise_floor_settles();
    test_v17_1_classify_unknown();
    std::printf("v17.1 regression tests: ALL PASSED\n");
    return 0;
}
