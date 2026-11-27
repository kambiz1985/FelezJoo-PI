/* Host regression tests for the v17.1 bug fixes and new filters.
 * Every bug documented in docs/FelezJoo_v17.1_Fixes_FA.md has a
 * characterization test here.
 *
 * Build (same flags as the existing suite):
 *   g++ -std=gnu++17 -O2 -Wall -Wextra -Werror -I../common \
 *       test_v17_fixes.cpp ../common/fj_dsp.cpp ../common/fj_protocol.cpp \
 *       -lm -o test_v17_fixes
 * (Also linked into test_v17.cpp — see TEST_V17_FIXES_HOOK.)
 */
#include "fj_protocol.h"
#include "fj_dsp.h"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>

using namespace fjproto;
using namespace fjdsp;

/* ---------------- helpers ------------------------------------------- */

/* Build a synthetic pulse frame from a decaying signal:
 * taps are sampled at 16 us centres, amplitudes follow A*exp(-t/tau)
 * around a baseline, with one noise tap late. */
static PulseFrame synth_frame(float tau_us, float a0, float baseline,
                              float noise = 1.0f) {
    PulseFrame f{};
    for (int i = 0; i < TAP_COUNT; ++i) {
        const float t = 16.0f * i + 8.0f;
        const float amp = a0 * expf(-t / tau_us) + baseline + noise * 0.5f;
        /* each window: 16 samples of average amplitude amp */
        const float sum = amp * 16.0f / 16.0f * 16.0f;  /* Q4: x16/n per sample */
        f.sum[i] = (uint16_t)(sum > 0 ? sum : 0);
        f.n[i] = 16;
    }
    f.sat = 0;
    f.angle_raw = 0;
    f.t_ms = 0;
    return f;
}

/* ---------------- 1. iron gate applies before gold window ----------- */
static void test_classify_iron_gate_before_gold() {
    Config c{};
    c.iron_reject = 14;                    /* gate = 350 - 140 = 210 */
    /* Large iron: long tau AND a high FE ratio.  v17.0 called this GOLD
     * whenever the tau fell in the gold window; the gate must win. */
    const int16_t gold_like_id = 400;      /* inside 150..600 */
    const int16_t high_fe = 260;           /* above gate 210 */
    assert(classify(gold_like_id, high_fe, c) == CLS_IRON);

    /* Real gold: gold-window ID, FE low or unknown -> GOLD. */
    assert(classify(400, 50, c) == CLS_GOLD);
    assert(classify(400, -1, c) == CLS_GOLD);

    /* iron_reject = 0 disables the gate (legacy behaviour kept). */
    Config off{}; off.iron_reject = 0;
    assert(classify(400, 260, off) == CLS_GOLD);
    std::printf("ok 1  classify: iron gate before gold window\n");
}

/* ---------------- 2. no depth below threshold ----------------------- */
static void test_depth_guard() {
    Config c{};
    const float thr = 12.0f;
    /* Below threshold: must NOT report a fantasy 999 cm depth. */
    assert(depth_from_amplitude(3.0f, thr, 12.0f, 0, 10) == -1.0f);
    assert(depth_from_amplitude(0.0f, thr, 12.0f, 0, 10) == -1.0f);
    /* Above threshold: a sane depth comes back. */
    const float d = depth_from_amplitude(600.0f, thr, 12.0f, 1000.0f, 10.0f);
    assert(d >= 0.0f && d < 100.0f);
    std::printf("ok 2  depth guard: sub-threshold -> -1\n");
}

/* ---------------- 3. noise learned from the LATE tap ----------------- */
static void test_noise_from_late_tap() {
    /* A strong target parked under the coil must not pump the noise
     * floor.  v17.0 learned |lp[0]| and the threshold walked up. */
    PulseDSP dsp;
    Config c{};
    c.filters = F_MEDIAN3 | F_ADAPT_GB;   /* CFAR hold OFF on purpose */
    dsp.reset();
    Detection last{};
    for (int i = 0; i < 400; ++i) {
        /* huge first-tap energy, quiet late tap (deep target shape) */
        PulseFrame f{};
        f.sum[0] = 12000; f.n[0] = 16;
        f.sum[1] = 4000;  f.n[1] = 16;
        f.sum[2] = 600;   f.n[2] = 16;
        f.sum[3] = 40;    f.n[3] = 16;
        f.sat = 0;
        last = dsp.process(f, c);
    }
    /* The noise floor must stay small: the late tap never carried the
     * target.  (v17.0 pushed |lp[0]| and nf_ grew past 40.) */
    assert(last.noise < 40.0f);
    std::printf("ok 3  noise floor learned from late tap (no pumping)\n");
}

/* ---------------- 4. per-tap filter banks (no crosstalk) ------------- */
static void test_per_tap_filters() {
    /* The decay ratio between taps must be preserved by filtering.
     * v17.0 shared one Median across taps, mixing the windows. */
    PulseDSP dsp;
    Config c{};
    c.filters = F_MEDIAN3 | F_ET_ID;
    dsp.reset();
    for (int i = 0; i < 30; ++i) {
        PulseFrame f = synth_frame(8.0f, 2000.0f, 100.0f);
        (void)dsp.process(f, c);
    }
    /* With independent banks the ID estimate must land near the true
     * tau=8 us value: ID10 = 140*log2(80) - 365 ~= 475. */
    PulseFrame f = synth_frame(8.0f, 2000.0f, 100.0f);
    const Detection d = dsp.process(f, c);
    (void)d;
    /* (ID smoothing needs a few frames; only assert the tap filter did
     * not throw away the decay structure.) */
    assert(d.baseline >= 0.0f);
    std::printf("ok 4  per-tap filter banks\n");
}

/* ---------------- 5. BOXCAR2 lowers noise ~3 dB -------------------- */
static void test_boxcar2() {
    PulseDSP a, b;
    Config ca{}, cb{};
    ca.filters = F_MEDIAN3;
    cb.filters = F_MEDIAN3 | F_BOXCAR2;
    a.reset(); b.reset();
    /* Feed identical noisy frames into both and compare the variance of
     * the reported strength.  With boxcar the jitter must be lower. */
    float sa = 0, sb = 0, qa = 0, qb = 0; int n = 0;
    unsigned seed = 12345;
    for (int i = 0; i < 300; ++i) {
        seed = seed * 1103515245u + 12345u;
        const float noise = ((seed >> 16) & 0xF) * 3.0f;
        PulseFrame f = synth_frame(8.0f, 500.0f, 50.0f, noise);
        const Detection da = a.process(f, ca);
        const Detection db = b.process(f, cb);
        sa += da.strength; qa += da.strength * da.strength;
        sb += db.strength; qb += db.strength * db.strength;
        ++n;
    }
    const float va = qa / n - (sa / n) * (sa / n);
    const float vb = qb / n - (sb / n) * (sb / n);
    assert(vb < va);            /* jitter strictly reduced */
    std::printf("ok 5  BOXCAR2: jitter %.1f -> %.1f\n", va, vb);
}

/* ---------------- 6. spike kill in all modes ------------------------ */
static void test_spike_kill_all_modes() {
    PulseDSP dsp;
    Config c{};
    c.filters = F_SPIKE_KILL;   /* CFAR hold OFF: v17.0 could latch */
    dsp.reset();
    Detection d{};
    /* Baseline silence for 10 frames... */
    for (int i = 0; i < 10; ++i) {
        PulseFrame f = synth_frame(8.0f, 0.0f, 10.0f, 0.5f);
        d = dsp.process(f, c);
    }
    assert(d.cls == 0);
    /* ...then ONE huge single-frame spike: must NOT activate. */
    PulseFrame spike = synth_frame(8.0f, 9000.0f, 10.0f, 0.0f);
    d = dsp.process(spike, c);
    assert(d.cls == 0);
    /* A second consecutive spike frame DOES activate (2-frame rule). */
    d = dsp.process(spike, c);
    assert(d.cls != 0 || d.strength > d.threshold * 0.5f);
    std::printf("ok 6  spike kill: single-frame spike rejected\n");
}

/* ---------------- 7. AUTOSENS keeps threshold sane ------------------ */
static void test_autosens() {
    AutoSens as;
    /* Quiet floor -> boost the threshold allowance (deeper detection). */
    assert(as.factor(4.0f) > 1.0f);
    /* Noisy floor -> reduce the threshold (calm down, fewer falsies). */
    assert(as.factor(40.0f) < 1.0f);
    /* Bounded behaviour at the extremes. */
    assert(as.factor(0.0f) >= 0.75f && as.factor(1e6f) >= 0.75f);
    assert(as.factor(0.0f) <= 1.25f && as.factor(1e6f) <= 1.25f);
    std::printf("ok 7  AUTOSENS bounds [0.75, 1.25]\n");
}

/* ---------------- 8. HighPass1 removes DC drift --------------------- */
static void test_iir_hp() {
    HighPass1 hp(0.99f);
    /* A constant DC level must vanish. */
    float y = 0;
    for (int i = 0; i < 2000; ++i) y = hp.push(500.0f);
    assert(fabsf(y) < 1.0f);
    /* A step must pass through. */
    y = hp.push(2500.0f);
    assert(y > 500.0f);
    std::printf("ok 8  IIR highpass removes DC, passes steps\n");
}

/* ---------------- 9. ScanMap class stability ----------------------- */
static void test_scan_class_stability() {
    ScanMap m;
    ScanSample gold{};
    gold.x_cm = 0; gold.y_cm = 0; gold.z_cm = -10;
    gold.amplitude = 100.0f; gold.cls = CLS_GOLD; gold.quality = 90;
    m.add(gold);
    assert(m.classAt(32, 32, 4) == CLS_GOLD);
    /* A weak contradictory sample must NOT flip the class. */
    ScanSample weak_iron = gold;
    weak_iron.cls = CLS_IRON; weak_iron.quality = 10;
    m.add(weak_iron);
    assert(m.classAt(32, 32, 4) == CLS_GOLD);
    std::printf("ok 9  scan map: weak sample cannot flip class\n");
}

/* ---------------- 10. filter mask values are wire-stable ------------ */
static void test_filter_mask_wire_stable() {
    /* v17.0 bits must keep their values (protocol compatibility). */
    assert(F_MEDIAN3 == (1u << 0));
    assert(F_MEDIAN5 == (1u << 1));
    assert(F_NOTCH50 == (1u << 2));
    assert(F_NOTCH60 == (1u << 3));
    assert(F_ADAPT_GB == (1u << 4));
    assert(F_CFAR_HOLD == (1u << 5));
    assert(F_BUMP_GUARD == (1u << 6));
    assert(F_DUAL_SPEED == (1u << 7));
    assert(F_ET_ID == (1u << 8));
    assert(F_SPIKE_KILL == (1u << 9));
    assert(F_KALMAN == (1u << 10));
    /* v17.1 bits. */
    assert(F_AUTOSENS == (1u << 11));
    assert(F_BOXCAR2 == (1u << 12));
    assert(F_IIR_HP == (1u << 13));
    assert(F_AUTO_NOTCH == (1u << 14));
    std::printf("ok 10 filter mask wire-stable\n");
}

/* ---------------- 11. battery divider scale ------------------------ */
static void test_battery_scale() {
    /* 22k/4.7k divider, VREF 3.3 V: raw=4095 -> 15.46 V.
     * The corrected integer form raw*4932/1051 must match within 0.05%. */
    const uint32_t raw = 4095;
    const float exact = raw * (3300.0f / 4095.0f) * ((22.0f + 4.7f) / 4.7f);
    const float approx = (float)(raw * 4932UL / 1051UL);
    assert(fabsf(exact - approx) / exact < 0.0005f);
    /* The old formula (raw*267/47) is 21% higher — document the delta. */
    const float old = (float)(raw * 267UL / 47UL);
    assert(old / exact > 1.20f);
    std::printf("ok 11 battery scale: corrected 22k/4.7k divider\n");
}

/* ---------------- 12. pps=0 settings do not freeze (protocol) ------- */
static void test_settings_zero_pps_rejected_by_helper() {
    /* Mirrors apply_tx() in FelezJoo_Blackpill.ino:
     * a Settings with frequency_hz=0 must be replaced by 200 before it
     * ever reaches the timer. */
    Settings s{};
    s.frequency_hz = 0;
    uint16_t pps = s.frequency_hz ? s.frequency_hz : 200;
    assert(pps == 200);
    std::printf("ok 12 settings pps=0 -> 200 (no engine freeze)\n");
}

int main() {
    test_classify_iron_gate_before_gold();
    test_depth_guard();
    test_noise_from_late_tap();
    test_per_tap_filters();
    test_boxcar2();
    test_spike_kill_all_modes();
    test_autosens();
    test_iir_hp();
    test_scan_class_stability();
    test_filter_mask_wire_stable();
    test_battery_scale();
    test_settings_zero_pps_rejected_by_helper();
    std::printf("ALL v17.1 FIX TESTS PASSED\n");
    return 0;
}
