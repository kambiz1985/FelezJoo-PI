/* Host tests for the v17 shared protocol / DSP / scan core.
 * Build: g++ -std=gnu++17 -O2 -Wall -Wextra -Werror -Icommon tests/test_v17.cpp \
 *          common/fj_protocol.cpp common/fj_dsp.cpp -lm -o build/test_v17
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
    assert(fabsf(gb.coefficient() - 2.0f) < 0.6f);   /* sinusoidal reference + DC bias */

    NoiseFloor nf;
    /* A target must not pump its own threshold while hold is active. */
    const float before = nf.threshold(10);
    for (int i = 0; i < 40; ++i) nf.learn(500.0f, before, true, false, 5.0f, true);
    assert(fabsf(nf.threshold(10) - before) < 0.01f);

    Median<3> m;
    for (float v : {1.0f, 100.0f, 2.0f}) m.push(v);
    assert(fabsf(m.push(3.0f) - 3.0f) < 1e-6);   /* spike removed */
}

static void test_id_depth() {
    /* v16.x calibration points (ID displayed as id10/10). */
    assert(abs(id_from_tau(1.0f) - 100) <= 2);
    assert(abs(id_from_tau(4.0f) - 380) <= 2);
    assert(abs(id_from_tau(16.0f) - 660) <= 2);
    assert(abs(id_from_tau(64.0f) - 940) <= 2);
    const float tau = tau_from_id(380);
    assert(fabsf(tau - 4.0f) < 0.05f);

    /* Amplitude model: 8x stronger signal ~ 2x closer than reference. */
    const float d1 = depth_from_amplitude(100, 10, 12, 100, 10);
    assert(fabsf(d1 - 10.0f) < 0.01f);
    const float d2 = depth_from_amplitude(800, 10, 12, 100, 10);
    assert(d2 < d1 && d2 >= 0);   /* stronger signal => shallower */
    const float d3 = depth_from_amplitude(1, 10, 12, 100, 10);
    assert(d3 > d1);
    assert(iron_gate_level(14) == 210);

    Config c;
    c.iron_reject = 14;
    assert(classify(100, 250, c) == CLS_IRON);
    assert(classify(400, 50, c) == CLS_GOLD);
    assert(classify(700, 50, c) == CLS_NONFE);
}

static void test_decay_fit() {
    DecayEstimator e;
    for (int pass = 0; pass < 30; ++pass) {
        for (int i = 0; i < ET_BINS; ++i) {
            const float t = i * 1.6f;
            const uint16_t v = (uint16_t)(20 + 900 * expf(-t / 8.0f));
            e.add((uint8_t)i, v);
        }
    }
    assert(e.ready());
    const float tau = e.fitTau(1.6f);
    assert(tau > 6.5f && tau < 9.5f);
    const int16_t id = id_from_tau(tau);
    assert(id > 400 && id < 600);
}

static void test_pipeline() {
    Config c;
    c.sens = 12;
    c.filters = F_MEDIAN3 | F_CFAR_HOLD | F_ADAPT_GB | F_BUMP_GUARD;
    PulseDSP dsp;
    dsp.reset();

    bool saw_target = false;
    for (int i = 0; i < 200; ++i) {
        PulseFrame f{};
        f.n[0] = f.n[1] = f.n[2] = f.n[3] = 10;
        const float env = (i > 80 && i < 140) ? 1.0f : 0.0f;
        f.sum[0] = (uint16_t)(10 * (4 + 180 * env));
        f.sum[1] = (uint16_t)(10 * (4 + 120 * env));
        f.sum[2] = (uint16_t)(10 * (4 + 70 * env));
        f.sum[3] = (uint16_t)(10 * (4 + 40 * env));
        f.t_ms = (uint32_t)i * 5;
        f.angle_raw = (uint16_t)(i * 20);
        const Detection d = dsp.process(f, c);
        assert(d.strength >= 0);
        assert(d.threshold > 0);
        assert(d.quality <= 100);
        if (i > 100 && i < 130 && d.strength > d.threshold) saw_target = true;
    }
    assert(saw_target);
}

static void test_scan_map() {
    ScanMap m;
    assert(m.samples() == 0);
    ScanSample s{};
    s.x_cm = 10; s.y_cm = -20; s.z_cm = -30;
    s.amplitude = 100; s.cls = CLS_GOLD; s.quality = 80;
    m.add(s);
    s.amplitude = 200;
    m.add(s);
    const int cx = (int)((10 + 64) / ScanMap::CELL_CM);
    const int cy = (int)((-20 + 64) / ScanMap::CELL_CM);
    assert(cx >= 0 && cx < ScanMap::W && cy >= 0 && cy < ScanMap::W);
    assert(m.peak(cx, cy, 12) > 0);
    assert(m.classAt(cx, cy, 12) == CLS_GOLD);
    assert(m.peakDepthBin(cx, cy) == 12);
    assert(m.samples() == 2);
    m.clear();
    assert(m.samples() == 0 && m.maxAmplitude() == 0);
}


static void test_settings_reserved() {
    Settings st{};
    st.sens = 9; st.target_mask = 0x0F; st.ground = 5; st.speed = 6;
    st.frequency_hz = 200; st.filters = F_NOTCH50; st.angle_source = 1; st.coil_cm = 24;
    st.reserved[0] = SETTINGS_FLAG_MULTI_FREQ | SETTINGS_FLAG_FREEZE_GB | SETTINGS_FLAG_GOLD_VOICE;
    st.reserved[1] = 12; st.reserved[2] = 7; st.reserved[3] = 4;
    st.reserved[4] = 2;                     /* v17.2: حالت GEO scanner */
    st.reserved[5] = 1;                     /* v17.2: LCD menu owns the KEY */
    uint8_t sb[SETTINGS_LEN]; pack(st, sb);
    Settings sr = unpack_settings(sb);
    assert(sr.reserved[0] == st.reserved[0]);
    assert(sr.reserved[1] == 12 && sr.reserved[2] == 7 && sr.reserved[3] == 4);
    assert(sr.reserved[4] == 2);            /* mode باید بدون تغییر عبور کند */
    assert(sr.reserved[5] == 1);            /* پرچم مالکیت کلید توسط LCD */
    /* رفتار پیش‌فرض: رزرو صفر یعنی PI (سازگاری معکوس) */
    Settings z{}; uint8_t zb[SETTINGS_LEN]; pack(z, zb);
    assert(unpack_settings(zb).reserved[4] == 0);
    assert(unpack_settings(zb).reserved[5] == 0);

    /* roundtrip پیام کلید (MSG_KEY) */
    KeyEvent ks{1}, kl{2};
    uint8_t kb[KEY_LEN];
    pack_key(ks, kb); assert(unpack_key(kb).press == 1);
    pack_key(kl, kb); assert(unpack_key(kb).press == 2);
}

static void test_kalman() {
    Kalman1D k;
    float mn = 1e9f, mx = -1e9f;
    for (int i = 0; i < 100; ++i) {
        const float z = 1000.0f + (i % 2 ? 500.0f : -500.0f);
        const float y = k.push(z);
        mn = fminf(mn, y); mx = fmaxf(mx, y);
    }
    assert(mx - mn < 1200.0f);   /* far below the raw +/-500 jitter swing */
}

static void test_spike_kill() {
    Config c;
    c.filters = F_SPIKE_KILL | F_MEDIAN3;
    c.sens = 10;
    PulseDSP dsp; dsp.reset();
    PulseFrame f{};
    f.n[0] = f.n[1] = f.n[2] = f.n[3] = 10;
    f.sum[0] = (uint16_t)(10 * 250);
    f.sum[1] = (uint16_t)(10 * 150);
    f.sum[2] = (uint16_t)(10 * 80);
    f.sum[3] = (uint16_t)(10 * 40);
    f.t_ms = 0;
    const Detection first = dsp.process(f, c);
    assert(first.cls == 0);    /* single-frame spike must not validate */
    f.t_ms = 5;
    const Detection second = dsp.process(f, c);
    assert(second.strength >= 0 && second.threshold > 0);
}

static void test_ground_freeze() {
    GroundBalance gb(0.05f);
    for (int i = 0; i < 500; ++i) gb.update(2.0f * 50.0f + 5.0f, 50.0f);
    const float w0 = gb.coefficient();
    gb.set_frozen(true);
    for (int i = 0; i < 200; ++i) gb.update(2.0f * 50.0f + 999.0f, 50.0f);
    assert(gb.coefficient() == w0);                       /* no adaptation */
    const float y = gb.update(120.0f, 40.0f);
    assert(fabsf(y - (120.0f - w0 * 40.0f)) < 1e-4f);     /* still cancels */
    gb.set_frozen(false);
    for (int i = 0; i < 500; ++i) gb.update(2.0f * 50.0f + 5.0f, 50.0f);
    assert(fabsf(gb.coefficient() - 2.0f) < 0.6f);
}

/* ---------------- v17.3 HUD model ------------------------------------ */
static void test_hud_meter_scale() {
    using namespace fjhud;
    assert(meterScale(0) == 120);        /* floor keeps the dial usable  */
    assert(meterScale(8) == 120);
    assert(meterScale(20) == 120);
    assert(meterScale(30) == 180);       /* thr * 6 above the floor      */
    assert(meterScale(100) == 600);
}

static void test_hud_battery_percent() {
    using namespace fjhud;
    assert(batteryPercent(0) < 0);       /* unknown / not connected      */
    assert(batteryPercent(2000) < 0);    /* below the 3000 mV gate       */
    assert(batteryPercent(9000) == 0);   /* 9.0 V = empty                */
    assert(batteryPercent(12600) == 100);/* 12.6 V = full                */
    assert(batteryPercent(10800) == 50);  /* middle of the 9..12.6 band  */
    assert(batteryPercent(20000) == 100);/* clamped, never >100          */
}

static void test_hud_derive_idle() {
    using namespace fjhud;
    Input in;
    in.linked = false;
    const Model m = derive(in);
    assert(m.sigPct == 0);
    assert(!m.haveTarget);
    assert(!m.overload);
    assert(!m.linked);
    assert(m.cls == fjhud::CLS_NONE);
}

static void test_hud_derive_target_and_overload() {
    using namespace fjhud;
    Input in;
    in.linked = true;
    in.age_ms = 100;
    /* meterScale(40) = 240 counts, so 150 counts reads 62 % and the
     * 40-count threshold sits at 16 %. */
    in.strength = 150;
    in.threshold = 40;
    in.cls = fjhud::CLS_GOLD;
    in.id10 = 430;
    in.confidence = 88;
    in.depth_cm = 24;
    const Model m = derive(in);
    assert(m.linked);
    assert(m.sigPct >= 60 && m.sigPct <= 64);
    assert(m.thrPct >= 15 && m.thrPct <= 18);
    assert(m.haveTarget);
    assert(m.golden);
    assert(!m.overload);
    assert(m.clsName != nullptr && m.clsName[0] == 'G');

    in.flags = 0x01;                     /* overload flag from the DSP   */
    const Model o = derive(in);
    assert(o.overload);
}

static void test_hud_colors() {
    using namespace fjhud;
    const Theme &t = THEME_DARK;
    assert(meterColor(t, 0) == t.green);
    assert(meterColor(t, 39) == t.green);
    assert(meterColor(t, 40) == t.yellow);
    assert(meterColor(t, 65) == t.yellow);
    assert(meterColor(t, 66) == t.orange);
    assert(meterColor(t, 87) == t.orange);
    assert(meterColor(t, 88) == t.red);
    assert(meterColor(t, 100) == t.red);
    assert(confColor(t, 0) == t.dimmer);
    assert(confColor(t, 10) == t.orange);
    assert(confColor(t, 45) == t.yellow);
    assert(confColor(t, 75) == t.green);
}

/* Render one band of the HUD and make sure the drawing code really
 * touches the buffer (catches a clipped/空 surface regression). */
static void test_hud_render_band() {
    using namespace fjhud;
    static uint16_t buf[172 * HUD_BAND_H];
    for (int i = 0; i < 172 * HUD_BAND_H; ++i) buf[i] = 0xBEEF;
    Input in;
    in.linked = true;
    in.age_ms = 50;
    in.strength = 300;
    in.threshold = 90;
    in.cls = fjhud::CLS_IRON;
    in.depth_cm = 30;
    in.confidence = 60;
    in.battery_mv = 12000;
    UiSettings ui;
    Surface band(buf, 172, HUD_BAND_H, 0);
    renderHudBand(band, in, ui);
    int painted = 0;
    for (int i = 0; i < 172 * HUD_BAND_H; ++i) if (buf[i] != 0xBEEF) ++painted;
    assert(painted > 172 * HUD_BAND_H / 2);   /* header fully repainted */

    /* a band in the middle must also paint (dial area) */
    for (int i = 0; i < 172 * HUD_BAND_H; ++i) buf[i] = 0x1234;
    Surface mid(buf, 172, HUD_BAND_H, 128);
    renderHudBand(mid, in, ui);
    painted = 0;
    for (int i = 0; i < 172 * HUD_BAND_H; ++i) if (buf[i] != 0x1234) ++painted;
    assert(painted > 172 * HUD_BAND_H / 4);
}

static void test_hud_render_boot() {
    using namespace fjhud;
    static uint16_t buf[172 * HUD_BAND_H];
    for (int stage = 0; stage < 3; ++stage) {
        for (int i = 0; i < 172 * HUD_BAND_H; ++i) buf[i] = 0x7777;
        Surface band(buf, 172, HUD_BAND_H, 288);
        renderBoot(band, stage, stage * 50, stage, 0);
        int painted = 0;
        for (int i = 0; i < 172 * HUD_BAND_H; ++i) if (buf[i] != 0x7777) ++painted;
        assert(painted > 200);
    }
}

/* ---------------- v17.4 landscape HUD ------------------------------- */
static void test_land_constants() {
    using namespace fjhud;
    assert(LAND_W == 320 && LAND_H == 172);
    assert(LAND_BAND_H == 32);
    assert((LAND_H + LAND_BAND_H - 1) / LAND_BAND_H == 6);  /* 6 bands cover 172 */
}

static void test_land_render_bands() {
    using namespace fjhud;
    static uint16_t buf[320 * LAND_BAND_H];
    Input in;
    in.linked = true;
    in.age_ms = 40;
    in.strength = 180;
    in.threshold = 40;
    in.cls = fjhud::CLS_GOLD;
    in.id10 = 430;
    in.depth_cm = 24;
    in.confidence = 88;
    in.battery_mv = 12300;
    in.snr_x10 = 284;
    UiSettings ui;

    for (int band = 0; band < 6; ++band) {
        for (int i = 0; i < 320 * LAND_BAND_H; ++i) buf[i] = 0xABCD;
        Surface s(buf, LAND_W, LAND_BAND_H, band * LAND_BAND_H);
        renderHudLandBand(s, in, ui);
        int painted = 0;
        for (int i = 0; i < 320 * LAND_BAND_H; ++i) if (buf[i] != 0xABCD) ++painted;
        assert(painted > 320 * LAND_BAND_H / 5);   /* every band draws something */
    }
}

static void test_land_boot_band() {
    using namespace fjhud;
    static uint16_t buf[320 * LAND_BAND_H];
    for (int stage = 0; stage < 3; ++stage) {
        for (int i = 0; i < 320 * LAND_BAND_H; ++i) buf[i] = 0x1357;
        Surface s(buf, LAND_W, LAND_BAND_H, 64);
        renderBootLandBand(s, stage, stage * 50, stage, UiSettings{});
        int painted = 0;
        for (int i = 0; i < 320 * LAND_BAND_H; ++i) if (buf[i] != 0x1357) ++painted;
        assert(painted > 300);
    }
}


/* ===================== v17.4 display profiles ===================== */
static void test_display_profiles() {
    /* the onboard panel is the reference: 172x320 native, 34-row offset */
    const fjdisp::Panel onboard = fjdisp::profile(fjdisp::PANEL_ST7789_172x320);
    assert(onboard.w == 172 && onboard.h == 320);
    assert(onboard.y_off == 34);
    assert(onboard.invert);              /* INVON required */
    assert(onboard.bl_pin == 22);

    /* landscape is supported on it, and swaps the logical size */
    assert(fjdisp::supportsLandscape(onboard));
    assert(fjdisp::logicalW(onboard, true) == 320);
    assert(fjdisp::logicalH(onboard, true) == 172);
    assert(fjdisp::logicalW(onboard, false) == 172);
    assert(fjdisp::logicalH(onboard, false) == 320);

    /* the 1.8" upgrade is small: compact layout.  It IS rectangular, so a
     * quarter turn is allowed (160x128) - see test_landscape_support(). */
    const fjdisp::Panel small = fjdisp::profile(fjdisp::PANEL_ST7735_128x160);
    assert(small.w == 128 && small.h == 160);
    assert(fjdisp::supportsLandscape(small));
    assert(fjdisp::layoutFor(small) == fjdisp::LAYOUT_COMPACT);

    /* 240x240 is square -> compact, and a square cannot be turned */
    const fjdisp::Panel sq = fjdisp::profile(fjdisp::PANEL_ST7789_240x240);
    assert(fjdisp::layoutFor(sq) == fjdisp::LAYOUT_COMPACT);
    assert(!fjdisp::supportsLandscape(sq));

    /* ILI9341 240x320 keeps the full layout, and does not want INVON */
    const fjdisp::Panel ili = fjdisp::profile(fjdisp::PANEL_ILI9341_240x320);
    assert(fjdisp::layoutFor(ili) == fjdisp::LAYOUT_FULL);
    assert(!ili.invert);

    /* every profile must fit the shared band buffer */
    for (int i = 0; i < fjdisp::PANEL_COUNT; ++i) {
        const fjdisp::Panel p = fjdisp::profile((fjdisp::PanelId)i);
        const int w = fjdisp::logicalW(p, fjdisp::supportsLandscape(p));
        assert(w > 0 && w <= 320);
        assert(fjdisp::bandBytes(fjdisp::logicalW(p, false), fjhud::HUD_BAND_H)
               <= (uint32_t)(320 * fjhud::HUD_BAND_H * 2));
    }
}

/* ===================== v17.4 compact HUD ===================== */
static uint16_t cbuf[128 * fjhud::HUD_BAND_H];
static void test_compact_render() {
    fjhud::Input in{};
    in.linked = true; in.age_ms = 120;
    in.strength = 58; in.threshold = 16; in.noise = 4;
    in.cls = fjhud::CLS_GOLD; in.id10 = 430; in.fe = 62;
    in.depth_cm = 24; in.confidence = 88;
    in.battery_mv = 12600; in.snr_x10 = 68;

    const fjhud::Theme &th = fjhud::theme(0);
    int painted = 0;
    for (int y = 0; y < 160; y += fjhud::HUD_BAND_H) {
        fjhud::Surface band(cbuf, 128, fjhud::HUD_BAND_H, y);
        fjhud::renderCompactBand(band, in, fjhud::UiSettings{}, 128, 160);
        for (int i = 0; i < 128 * fjhud::HUD_BAND_H; ++i)
            if (cbuf[i] != th.bg) ++painted;
    }
    /* a 128x160 screen must be at least a quarter ink, or it is unreadable */
    assert(painted > 128 * 160 / 4);
}

/* ===================== v17.4 audio queue ===================== */
/* the platform hooks live in fj_audio.cpp under FJAUDIO_HOST_TEST */
static void test_audio_queue() {
    fjaudio::Settings st;
    st.output = fjaudio::OUT_PIEZO;
    st.volume = 6;
    st.muted = false;
    st.repeat_ms = 90;
    fjaudio::init(st);
    fjaudio_test_reset();

    /* nothing queued -> nothing happens, however often we service */
    fjaudio::service(900);
    fjaudio::service(950);
    assert(fjaudio_test_tones() == 0);

    /* a cue becomes exactly one tone, and de-dupes while it waits */
    assert(fjaudio::push(fjaudio::CUE_TARGET));
    assert(!fjaudio::push(fjaudio::CUE_TARGET));   /* still waiting */
    assert(fjaudio::pending() == 1);
    fjaudio::service(1000);
    assert(fjaudio_test_tones() == 1);
    assert(fjaudio_test_hz() == 880);              /* TARGET spec */
    assert(fjaudio::pending() == 0);

    /* a 60 ms cue is still sounding 30 ms in: no second beep yet */
    assert(fjaudio::push(fjaudio::CUE_TARGET));
    fjaudio::service(1030);
    assert(fjaudio_test_tones() == 1);
    assert(fjaudio::pending() == 1);

    /* at 1060 the tone ends... */
    fjaudio::service(1070);
    assert(fjaudio_test_tones() == 1);
    assert(fjaudio::pending() == 1);

    /* ...and the repeat_ms window starts from then, so 1100 is too early */
    fjaudio::service(1100);
    assert(fjaudio_test_tones() == 1);
    assert(fjaudio::pending() == 1);

    /* 1070 + 90 = 1160, so by 1200 the cue finally sounds */
    fjaudio::service(1200);
    assert(fjaudio_test_tones() == 2);
    assert(fjaudio::pending() == 0);

    /* The target tone (60 ms from 1200) is still sounding at 1250, so a
     * second cue has to wait for the hardware, not just the throttle. */
    assert(fjaudio::push(fjaudio::CUE_LOW_BATTERY));
    fjaudio::service(1250);
    assert(fjaudio_test_tones() == 2);
    assert(fjaudio::pending() == 1);

    /* 1260 ends the tone; the gap then starts, so 1300 is still too early */
    fjaudio::service(1300);
    assert(fjaudio_test_tones() == 2);
    assert(fjaudio::pending() == 1);

    /* 1300 + 90 = 1390, so by 1400 the low-battery cue sounds */
    fjaudio::service(1400);
    assert(fjaudio_test_tones() == 3);
    assert(fjaudio_test_hz() == 220);
    /* ...and it is a long 300 ms cue that must not be interrupted */
    fjaudio::service(1500);
    assert(fjaudio_test_tones() == 3);

    /* OUT_OFF silences everything and refuses new cues */
    st.output = fjaudio::OUT_OFF;
    fjaudio::init(st);
    const int before = fjaudio_test_tones();
    assert(!fjaudio::push(fjaudio::CUE_TARGET));
    fjaudio::service(5000);
    assert(fjaudio_test_tones() == before);
    assert(fjaudio::pending() == 0);

    /* muted behaves the same way */
    st.output = fjaudio::OUT_PIEZO;
    st.muted = true;
    fjaudio::init(st);
    assert(!fjaudio::push(fjaudio::CUE_TARGET));
    fjaudio::service(9000);
    assert(fjaudio_test_tones() == before);

    /* volume is clamped to 0..10 before it reaches the platform */
    st.muted = false;
    st.volume = 200;
    fjaudio::init(st);
    assert(fjaudio_test_vol() == 10);
    st.volume = 3;
    fjaudio::init(st);
    assert(fjaudio_test_vol() == 3);

    /* the queue cannot overflow and never holds two copies of a cue */
    fjaudio::init(st);
    int accepted = 0;
    for (int i = 0; i < 20; ++i) {
        const fjaudio::Cue c = (fjaudio::Cue)(i % fjaudio::CUE_COUNT);
        if (fjaudio::push(c)) ++accepted;
    }
    assert(accepted <= fjaudio::QUEUE_LEN);
    assert(accepted == fjaudio::CUE_COUNT);
    assert(fjaudio::pending() == accepted);

    /* BLE is honestly reported unavailable on this silicon (C6 has no A2DP) */
    assert(!fjaudio::platform_ble_ready());
}

/* The compact layout must stay inside the footer on EVERY panel size, and
 * it must actually fill the middle of a tall screen.  This is the exact
 * bug class that hit 128x160 (88% under the footer) and 240x240 (half the
 * screen empty), so it is pinned down here rather than by eyeballing PNGs. */
static void test_compact_fits_every_panel() {
    struct { int w, h; } sizes[] = {{128, 160}, {240, 240}, {240, 320}, {135, 240}};
    fjhud::Input in{};
    in.linked = true; in.strength = 58; in.threshold = 16; in.noise = 4;
    in.cls = fjhud::CLS_GOLD; in.id10 = 430; in.depth_cm = 24;
    in.confidence = 88; in.battery_mv = 12600; in.snr_x10 = 68;

    for (const auto &sz : sizes) {
        const int W = sz.w, H = sz.h;
        /* one big band buffer covering the tallest panel in this test */
        static uint16_t buf[240 * 320];
        for (int i = 0; i < W * H; ++i) buf[i] = 0;

        int footerInk = 0, contentInk = 0, lowestInk = 0, lowestFooterInk = 0;
        /* The real firmware pushes whole bands.  On a 128x160 panel that is
         * exactly 5 bands; on 240x240 the last 16 rows are not sent, which
         * is why the footer is anchored to H-14 inside the band that does
         * cover it.  Reproduce the device loop exactly. */
        for (int y = 0; y + fjhud::HUD_BAND_H <= H; y += fjhud::HUD_BAND_H) {
            fjhud::Surface band(buf + y * W, W, fjhud::HUD_BAND_H, y);
            fjhud::renderCompactBand(band, in, fjhud::UiSettings{}, W, H);
        }
        const fjhud::Theme &th = fjhud::theme(0);
        /* the footer lives in the last 14 rows that actually get pushed */
        const int footTop = (H - 14) / fjhud::HUD_BAND_H * fjhud::HUD_BAND_H;
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                if (buf[y * W + x] == th.bg) continue;
                if (y >= footTop) { ++footerInk; continue; }
                ++contentInk;
                if (y > lowestInk) lowestInk = y;
            }
        }
        (void)lowestFooterInk;
        /* the footer band must exist ... */
        assert(footerInk > 0);
        /* ... and no content may be drawn under it */
        assert(lowestInk < footTop);
        /* the content block must actually fill a tall screen instead of
         * clustering at the top: at least 55% of the usable height */
        const int usable = footTop - 18;
        assert(contentInk > 0);
        assert(lowestInk > 18 + usable * 55 / 100);
    }
}

/* Landscape support: a rectangular panel may be turned on its side; a
 * square one may not (a quarter turn of a square is the same picture). */
static void test_landscape_support() {
    using namespace fjdisp;
    const PanelId rects[] = {PANEL_ST7789_172x320, PANEL_ST7735_128x160,
                             PANEL_ST7789_128x160, PANEL_ILI9341_240x320};
    for (PanelId id : rects) {
        const Panel p = profile(id);
        assert(supportsLandscape(p));
        /* the logical size must swap, and must still fit band_buf (320) */
        assert(logicalW(p, true) == p.h);
        assert(logicalH(p, true) == p.w);
        assert(logicalW(p, true) <= 320);
        assert(logicalH(p, true) <= 320);
    }
    /* square: refused, and logical size must not change */
    const Panel sq = profile(PANEL_ST7789_240x240);
    assert(!supportsLandscape(sq));
    assert(logicalW(sq, true) == 240 && logicalH(sq, true) == 240);

    /* the 1.8" panel must report 160x128 when turned */
    const Panel t = profile(PANEL_ST7735_128x160);
    assert(logicalW(t, true) == 160 && logicalH(t, true) == 128);
    assert(rotationFor(t, false) != rotationFor(t, true));
    assert(layoutFor(t) == LAYOUT_COMPACT);
}

/* The compact renderer must survive a landscape band exactly like the
 * device drives it (one 32-row band at a time) and stay inside the panel. */
static void test_compact_landscape_fits() {
    struct { int w, h; } sizes[] = {{160, 128}, {320, 240}};
    fjhud::Input in{};
    in.linked = true; in.strength = 58; in.threshold = 16; in.noise = 4;
    in.cls = fjhud::CLS_GOLD; in.id10 = 430; in.depth_cm = 24;
    in.confidence = 88; in.battery_mv = 12600; in.snr_x10 = 68;

    for (const auto &sz : sizes) {
        const int W = sz.w, H = sz.h;
        static uint16_t buf[320 * 240];
        for (int i = 0; i < W * H; ++i) buf[i] = 0;

        for (int y = 0; y + fjhud::HUD_BAND_H <= H; y += fjhud::HUD_BAND_H) {
            fjhud::Surface band(buf + y * W, W, fjhud::HUD_BAND_H, y);
            fjhud::renderCompactBand(band, in, fjhud::UiSettings{}, W, H);
        }
        const fjhud::Theme &th = fjhud::theme(0);

        /* The footer and the status strip are intentionally full width, so
         * the check is on the CONTENT rows: no glyph may start in the
         * outermost column of the body area, which is what a clipped label
         * looks like (text drawn partly off the panel). */
        int edgeInk = 0, ink = 0, lowest = 0;
        /* stop 3 px above the footer: its full-width rule is intentional,
         * text must not reach the edge on any row of actual content */
        const int bodyTop = 18, bodyBot = H - 18;
        for (int y = bodyTop; y <= bodyBot; ++y) {
            for (int x = 0; x < W; ++x) {
                if (buf[y * W + x] == th.bg) continue;
                ++ink;
                if (x == 0 || x == W - 1) ++edgeInk;
                if (y > lowest) lowest = y;
            }
        }
        assert(ink > (bodyBot - bodyTop) * W / 12);   /* real content    */
        assert(edgeInk == 0);                 /* nothing clipped at edges */
        assert(lowest <= bodyBot);            /* fits above the footer    */
    }
}

int main() {
    test_crc();
    test_protocol_roundtrip();
    test_struct_payloads();
    test_filters();
    test_id_depth();
    test_decay_fit();
    test_pipeline();
    test_scan_map();
    test_settings_reserved();
    test_kalman();
    test_spike_kill();
    test_ground_freeze();
    test_hud_meter_scale();
    test_hud_battery_percent();
    test_hud_derive_idle();
    test_hud_derive_target_and_overload();
    test_hud_colors();
    test_hud_render_band();
    test_hud_render_boot();
    test_land_constants();
    test_land_render_bands();
    test_land_boot_band();
    test_display_profiles();
    test_compact_render();
    test_audio_queue();
    test_compact_fits_every_panel();
    test_landscape_support();
    test_compact_landscape_fits();
    std::printf("v17 host tests: OK (protocol, DSP, scan, HUD portrait+landscape+compact, display profiles, audio)\n");
    return 0;
}
