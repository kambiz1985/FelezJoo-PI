#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "../firmware/pico-v1/FelezJoo_Pico/FelezJoo_Pico.h"

static int g_pass = 0;
static int g_fail = 0;

#define CHECK(cond, msg) do { \
    if (cond) { g_pass++; } \
    else { fprintf(stderr, "FAIL [%s:%d]: %s\n", __FILE__, __LINE__, msg); g_fail++; } \
} while (0)

static uint16_t g_fake_et[ET_N];
static uint8_t  g_fake_active = 0;

static void pico_fake_hook(void) {
    if (!g_fake_active) return;
    s_wr_seq++;
    for (uint8_t i = 0; i < TAP_COUNT; i++) { s_pub.sum[i] = 5000; s_pub.n[i] = PT_BIN; }
    s_pub.sat = 0;
    for (uint8_t k = 0; k < ET_N; k++) s_et_pub[k] = g_fake_et[k];
    s_et_seq++;
    s_pub_seq++;
}

int main(void) {
    /* 1. tx_apply clamps pulse width and increments seqlock counters */
    settings_defaults();
    cfg.frequency = 500;
    cfg.pulse_width = 500; /* > 10% duty at 500Hz (max 200us) */
    uint8_t prev_req = s_tx_req;
    tx_apply();
    CHECK(s_tx_pw_us <= 200, "Pico tx_apply must clamp pulse_width to <= 10% duty");
    CHECK(s_tx_req == (uint8_t)(prev_req + 1) && s_tx_wr == s_tx_req,
          "Pico tx_apply must bump both s_tx_wr and s_tx_req");

    /* 2. auto_delay_run works with early saturated flyback points */
    s_frame_ms = 20;
    g_fake_active = 1;
    g_pico_delay_hook = pico_fake_hook;
    for (uint8_t k = 0; k < ET_N; k++) {
        if (k < 8) g_fake_et[k] = (uint16_t)(1023U | ET_SAT_BIT);
        else {
            int val = 1023 - (k - 7) * 40;
            g_fake_et[k] = (uint16_t)(val < 512 ? 512 : val);
        }
    }
    uint8_t res = auto_delay_run();
    CHECK(res == 1, "Pico auto_delay_run must succeed with saturated early flyback");
    CHECK(s_auto_delay >= 18 && s_auto_delay <= 26, "Pico auto_delay_run must compute ~22us");

    /* All saturated -> res == 2 */
    for (uint8_t k = 0; k < ET_N; k++) g_fake_et[k] = (uint16_t)(1023U | ET_SAT_BIT);
    res = auto_delay_run();
    CHECK(res == 2, "Pico auto_delay_run must return 2 when all points saturated");
    g_fake_active = 0;
    g_pico_delay_hook = 0;

    /* 3. Per-tap sample count in dsp_frame */
    dsp_reset();
    for (uint8_t i = 0; i < TAP_COUNT; i++) s_base[i] = (int32_t)(512L * 4L) << 12;
    frame_t f;
    memset(&f, 0, sizeof(f));
    f.n[0] = PT_BIN - 1; f.sum[0] = (uint16_t)(520U * f.n[0]);
    for (uint8_t i = 1; i < TAP_COUNT; i++) { f.n[i] = PT_BIN; f.sum[i] = (uint16_t)(512U * f.n[i]); }
    f.sat = 1;
    dsp_t d;
    dsp_frame(&f, &d);
    CHECK(d.ovl == 0 && s_dbg_raw[0] == 520, "Pico dsp_frame must divide per-tap without false OVERLOAD");

    /* 4. Audio volume change at constant frequency */
    s_volume = 10;
    audio_stop();
    audio_tone(1000);
    CHECK(s_audio_freq == 1000 && s_audio_vol == 10, "Pico audio_tone must track s_audio_vol");
    s_volume = 4;
    audio_tone(1000);
    CHECK(s_audio_vol == 4, "Pico audio_tone must update when s_volume changes");

    /* 5. show_search buffer bounds and CLS_GOLD rendering */
    memset(s_ddr, ' ', sizeof(s_ddr));
    s_pinpoint = 0;
    s_dbg_mode = 2;
    s_dbg_raw[0] = 1023; s_dbg_raw[1] = 1023; s_dbg_raw[2] = 1023;
    det_t r;
    memset(&r, 0, sizeof(r));
    r.thr = 20; r.strength = 100;
    show_search(&r, 0);
    CHECK(memcmp(s_ddr[0], "A1023B1023C1023 ", 16) == 0, "Pico debug screen 2 must not overflow");

    s_dbg_mode = 0;
    s_disc_hold = 1000;
    s_disc = r;
    s_disc.cls = CLS_GOLD;
    s_disc.id10 = 420;
    s_disc.fe = 150;
    show_search(&r, 0);
    CHECK(memcmp(s_ddr[0], "ID:42 GOLD +25  ", 16) == 0, "Pico show_search must render GOLD");

#if POWER_LIMIT
    memset(EEPROM.data, 0xFF, sizeof(EEPROM.data));
    EEPROM.commits = 0;
    power_limit_check();
    CHECK(EEPROM.commits == 1, "Pico power_limit_check must call EEPROM.commit()");
#endif

    printf("FelezJoo Pico host tests: %d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
