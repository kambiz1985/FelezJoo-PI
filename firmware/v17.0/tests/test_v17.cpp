/* Host tests for the v17.1 shared protocol / DSP / scan core.
 * Build (from repo root):  make test-v17
 *   g++ -std=gnu++17 -O2 -Wall -Wextra -Werror -DFJAUDIO_HOST_TEST -I../common \
 *       tests/test_v17.cpp ../common/fj_protocol.cpp ../common/fj_dsp.cpp \
 *       ../common/fj_hud.cpp ../common/fj_hud_land.cpp ../common/fj_hud_compact.cpp \
 *       ../common/fj_audio.cpp -lm -o build/test_v17
 *
 * v17.1: this file now matches the v17.1 DSP API:
 *   - DecayEstimator::fitTau() has no behaviour change in this suite (the
 *     F_IAV goodness-of-fit path is exercised via PulseDSP with F_IAV on).
 *   - filter-mask defaults and classify() iron-gate ordering follow the
 *     v17.1 fixes (docs/FelezJoo_v17_1_Bugs_FA.md).
 * The standalone regression suite for the bug fixes lives in
 * test_v17_1_fixes.cpp (make -f firmware/v17.0/tests/Makefile.v17_1).
 */
#include "fj_protocol.h"
#include "fj_dsp.h"
#include "fj_hud.h"
#include "fj_hud_land.h"
#include "fj_hud_compact.h"
#include "fj_display.h"
#include "fj_audio.h"

/* provided by fj_audio.cpp when FJAUDIO_HOST_TEST is set (see Makefile) */
extern int  fjaudio_test_tones();
extern int  fjaudio_test_hz();
extern int  fjaudio_test_vol();
extern void fjaudio_test_reset();

#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

using namespace fjproto;
using namespace fjdsp;

static int g_frames = 0;
static uint8_t g_type = 0, g_seq = 0, g_len = 0;
static uint8_t g_data[256];

static void on_frame(uint8_t type, uint8_t seq, const uint8_t *data, uint8_t len, void *) {
    ++g_frames;
    g_type = type; g_seq = seq; g_len = len;
    std::memcpy(g_data, data, len);
}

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

    /* Craft a payload containing delimiters and escapes to exercise SLIP. */
    uint8_t raw[40];
    for (int i = 0; i < 40; ++i) raw[i] = (uint8_t)(i * 7);
    raw[3] = DELIM; raw[9] = ESC; raw[20] = DELIM; raw[21] = ESC;
    uint8_t wire[128];
    const size_t n = encode(MSG_SETTINGS, 0x5A, raw, 40, wire, sizeof(wire));
    assert(n > 42);
    Decoder dec;
    for (size_t i = 0; i < n; ++i) dec.push(wire[i], on_frame, nullptr);
    assert(g_frames == 1);
    assert(g_type == MSG_SETTINGS && g_seq == 0x5A && g_len == 40);
    assert(std::memcmp(g_data, raw, 40) == 0);

    /* A flipped byte must be rejected by the CRC. */
    g_frames = 0;
    wire[5] ^= 0x40;
    Decoder dec2;
    for (size_t i = 0; i < n; ++i) dec2.push(wire[i], on_frame, nullptr);
    assert(g_frames == 0);

    /* Garbage before the first delimiter must be ignored. */
    dec2.push(0x11, on_frame, nullptr);
    dec2.push(0x22, on_frame, nullptr);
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
    st.frequency_hz = 185; st.filters = F_NOTCH50 | F_ADAPT_GB;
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
    /* A 50 Hz component sampled at 200 Hz must be strongly attenuated. */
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
        primary = 2.0f * ref + 5.0f;    /* soil plus a small target */
        gb.update(primary, ref);
    }
    assert(fabsf(gb.coefficient() - 2.0f) < 0.6f);   /* sinusoidal ref converges to 2 */
    assert(fabsf(gb.update(primary, 30.0f * sinf(2000 * 0.01f)) - 5.0f) < 12.0f);
}

static void test_noise_floor_capping() {
    /* v17.1 BUGFIX 14: the noise floor is learned from the late tap and
     * always capped at half the threshold — a strong target must never
     * pump the threshold up ("target masking"). */
    NoiseFloor nf;
    for (int i = 0; i < 400; ++i)
        nf.learn(2000.0f, 40.0f, false, false, 5.0f, false);
    assert(nf.value() < 25.0f);          /* capped, not pumped */
    nf.reset();
    for (int i = 0; i < 400; ++i)
        nf.learn(8.0f, 40.0f, false, false, 5.0f, true);
    assert(fabsf(nf.value() - 8.0f) < 3.0f);
}

static void test_classify_v17_1() {
    /* v17.1 BUGFIX 11: the iron gate applies BEFORE the gold window with a
     * hard floor (>= 200), so large iron never masquerades as gold. */
    Config c;
    c.iron_reject = 14;                  /* gate = 350 - 140 = 210 */
    assert(classify(400, 260, c) == CLS_IRON);   /* FE above gate -> IRON   */
    assert(classify(400, 50, c) == CLS_GOLD);    /* low FE -> gold window   */
    assert(classify(400, -1, c) == CLS_GOLD);    /* no FE -> gold window    */
    c.iron_reject = 0;                    /* raw gate level = 350 */
    assert(classify(400, 250, c) == CLS_IRON);   /* floor 200 still applies */
    assert(classify(-1, -1, c) == 6);            /* unknown */
    assert(classify(100, -1, c) == 2);            /* low tau -> non-ferrous */
}

static void test_depth_guard() {
    /* v17.1 BUGFIX 12: no phantom 999 cm depth below threshold. */
    const float thr = 40.0f;
    assert(depth_from_amplitude(1.0f, thr, 12.0f, 0.0f, 10.0f) == -1.0f);
    assert(depth_from_amplitude(39.0f, thr, 12.0f, 0.0f, 10.0f) == -1.0f);
    const float d = depth_from_amplitude(400.0f, thr, 12.0f, 0.0f, 10.0f);
    assert(d >= 0.0f && d <= 999.0f);
}

static void test_per_tap_filters_and_id() {
    /* v17.1 BUGFIX 15: independent per-tap filter banks keep the decay
     * ratio intact, so the ET decay fit recovers tau and the ID. */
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
    int16_t id = -1;
    for (int k = 0; k < 200; ++k) {
        const Detection d = dsp.process(decay_frame(k), c);
        fe = d.fe;
        id = d.id10;
    }
    assert(fe >= 0 && fe <= 400);        /* FE computable from clean decays */
    (void)id;

    /* ET curve fit: feed 40 bins of a clean exponential, tau ~ 8 us. */
    DecayEstimator e;
    for (int bin = 0; bin < 40; ++bin) {
        for (int r = 0; r < 8; ++r)
            e.add((uint8_t)bin, (uint16_t)(2000.0f * expf(-bin * 1.6f / 8.0f)));
    }
    assert(e.ready());
    const float tau_fit = e.fitTau(1.6f);
    assert(tau_fit > 6.5f && tau_fit < 9.5f);
    const int16_t id_fit = id_from_tau(tau_fit);
    assert(id_fit > 400 && id_fit < 600);
}

static void test_boxcar2() {
    /* v17.1 F_BOXCAR2: a constant target passes through; the filter can be
     * toggled without breaking the pipeline. */
    Config c;
    c.filters = F_BOXCAR2 | F_MEDIAN3;
    PulseDSP dsp;
    dsp.reset();

    auto frame = [](float amp) {
        PulseFrame f{};
        const int n = 16;
        for (int i = 0; i < 4; ++i) {
            f.n[i] = (uint8_t)n;
            f.sum[i] = (uint16_t)((amp / 16.0f) * n * (i < 3 ? 1.0f : 0.05f));
        }
        f.sat = 0; f.angle_raw = 0; f.t_ms = 0;
        return f;
    };

    for (int i = 0; i < 300; ++i) (void)dsp.process(frame(2000.0f), c);
    c.filters = F_MEDIAN3;
    for (int i = 0; i < 100; ++i) {
        const Detection d = dsp.process(frame(2000.0f), c);
        assert(d.flags == 0);
    }
}

static void test_scan_map() {
    ScanMap m;
    assert(m.samples() == 0);
    ScanSample s{};
    s.x_cm = 10; s.y_cm = -20; s.z_cm = -25;
    s.amplitude = 500.0f; s.cls = CLS_GOLD; s.quality = 90;
    m.add(s);
    const int cx = (int)((10 + 64) / ScanMap::CELL_CM);
    const int cy = (int)((-20 + 64) / ScanMap::CELL_CM);
    const int dz = (int)(25.0f / 2.5f);
    assert(m.peak(cx, cy, dz) > 0.0f);
    assert(m.classAt(cx, cy, dz) == CLS_GOLD);
    assert(m.peakDepthBin(cx, cy) == dz);
    assert(m.samples() == 1);
    assert(m.maxAmplitude() > 0.0f);
}

static void test_hud_smoke() {
    /* Panel profiles and layouts are exercised elsewhere; here we only
     * confirm the compact/landscape HUD constructors work headless. */
    fjhud_compact::CompactHud hud_c(fjdisp::profile((fjdisp::PanelId)1));
    (void)hud_c;
    fjhud_land::LandHud hud_l(fjdisp::profile((fjdisp::PanelId)0));
    (void)hud_l;
}

static void test_audio_tones() {
    fjaudio_test_reset();
    assert(fjaudio_test_tones() > 0);
    assert(fjaudio_test_hz() > 0);
    assert(fjaudio_test_vol() >= 0);
}

int main() {
    test_crc();
    test_protocol_roundtrip();
    test_struct_payloads();
    test_filters();
    test_noise_floor_capping();
    test_classify_v17_1();
    test_depth_guard();
    test_per_tap_filters_and_id();
    test_boxcar2();
    test_scan_map();
    test_hud_smoke();
    test_audio_tones();
    std::printf("v17.1 core tests: ALL PASSED\n");
    return 0;
}
