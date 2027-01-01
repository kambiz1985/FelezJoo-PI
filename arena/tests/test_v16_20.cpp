/* Host regression tests for FelezJoo v16.20 (Full and Demo100 builds).
 *
 * Compile twice:
 *   g++ -DFJ_HOST_TEST -Itests/avr_mock ...
 *   g++ -DFJ_HOST_TEST -DPOWER_LIMIT=100 -DDEMO_MIN_UI=1 -Itests/avr_mock ...
 *
 * The real firmware source is included, so every static function/global is
 * exercised directly.  Demo100's permanent lock is caught with setjmp/longjmp
 * (the firmware uses longjmp only under FJ_HOST_TEST).
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <csetjmp>
#include <stdint.h>

#define main firmware_main
#define key_t fj_key_t
#include "../firmware/v16.20/FelezJoo_v16.20.ino"
#undef key_t
#undef main

#if POWER_LIMIT
uint8_t  g_demo_locked;
jmp_buf  g_demo_jmp;
static uint32_t g_delay_calls;
static void demo_delay_hook(void) { g_delay_calls++; }
#endif

static int g_pass = 0;
static int g_fail = 0;
#define CHECK(cond, msg) do { \
    if (cond) { g_pass++; } \
    else { fprintf(stderr, "FAIL [%s:%d]: %s\n", __FILE__, __LINE__, msg); g_fail++; } \
} while (0)

/* ---------------- Simulated HD44780 4-bit LCD sniffer ---------------- */
static char    g_lcd[2][17];
static uint8_t g_lcd_row = 0, g_lcd_col = 0;
static uint8_t g_lcd_hi_nibble = 1, g_lcd_hi = 0, g_lcd_cg = 0;

static void lcd_sniffer_reset(void) {
    memset(g_lcd[0], ' ', 16); g_lcd[0][16] = 0;
    memset(g_lcd[1], ' ', 16); g_lcd[1][16] = 0;
    g_lcd_row = 0; g_lcd_col = 0;
    g_lcd_hi_nibble = 1; g_lcd_hi = 0; g_lcd_cg = 0;
}
static void lcd_sniffer_hook(void) {
    if (!(PORTD & (1 << LCD_E_PIN))) return;
    uint8_t nib = 0;
    if (PORTD & (1 << LCD_D4_PIN)) nib |= 0x01;
    if (PORTD & (1 << LCD_D5_PIN)) nib |= 0x02;
    if (PORTD & (1 << LCD_D6_PIN)) nib |= 0x04;
    if (LCD_D7_PORT & (1 << LCD_D7_PIN)) nib |= 0x08;
    uint8_t rs = (PORTD & (1 << LCD_RS_PIN)) ? 1 : 0;
    if (g_lcd_hi_nibble) { g_lcd_hi = nib; g_lcd_hi_nibble = 0; return; }
    g_lcd_hi_nibble = 1;
    uint8_t b = (uint8_t)((g_lcd_hi << 4) | nib);
    if (!rs) {
        if (b == 0x01) {
            memset(g_lcd[0], ' ', 16); memset(g_lcd[1], ' ', 16);
            g_lcd_row = 0; g_lcd_col = 0; g_lcd_cg = 0;
        } else if (b & 0x80) {
            uint8_t addr = b & 0x7F;
            g_lcd_row = (addr >= 0x40) ? 1 : 0;
            g_lcd_col = addr & 0x3F;
            g_lcd_cg = 0;
        } else if (b & 0x40) {
            g_lcd_cg = 1;
        }
    } else if (!g_lcd_cg) {
        if (g_lcd_row < 2 && g_lcd_col < 16) g_lcd[g_lcd_row][g_lcd_col] = (char)b;
        g_lcd_col++;
    }
}

/* ---------------- Fake ET curve producer for auto_delay_run() -------- */
static uint16_t g_fake_et[ET_N];
static uint8_t  g_fake_et_active = 0;
static void fake_frame_hook(void) {
    if (!g_fake_et_active) return;
    for (uint8_t i = 0; i < TAP_COUNT; i++) {
        s_pub.sum[i] = 5000;
        s_pub.n[i]   = PT_BIN;
    }
    s_pub.sat = 0;
    for (uint8_t k = 0; k < ET_N; k++) s_et_pub[k] = g_fake_et[k];
    /* v16.19P seqlock: odd = publishing, even = complete.  Advance by 2. */
    s_pub_seq = (uint8_t)(s_pub_seq + 2);
    s_et_seq  = (uint8_t)(s_et_seq + 2);
}

/* ---------------- Common DSP helpers -------------------------------- */
static void dsp_baseline_state(uint8_t ground) {
    settings_defaults();
    cfg.ground = ground;
    cfg.gold_mode = 1;
    cfg.iron_reject = 14;
    cfg.soil.valid = 0;
    cfg.ns_count = 0;
    dsp_reset();
    detect_reset();
    s_learn = 0;
    s_nf = NF_INIT;
    s_frame_ms = 65;
    s_pol = 0;
    s_pinpoint = 0;
    s_active = 0;
    s_nf_hold = 0;
    s_nf_cont = 0;
    s_fe_init = 0;
    s_tid_init = 0;
    s_bump = 0;
    s_bp_prev = 0;
    s_bp_noise = 16000;       /* disable coil-bump adaptation in synthetic tests */
    s_et_peak = 0;
    s_et_id_raw = -1;
    s_et_visc16 = 16;
    s_det_conf = 0;
    s_id_n = 0;
    s_oob = 0; s_oob_ms = 0;
    s_noisy = 0; s_noisy_ms = 0;
    s_lift_hold = 0; s_lift_fr = 0; s_lift_mv = 0; s_gb_fr = 255;     /* v16.20: steady state */
    for (uint8_t i = 0; i < TAP_COUNT; i++) s_base[i] = (int32_t)512L << 12;
}

static void make_frame(frame_t *f, const int16_t *amp) {
    memset(f, 0, sizeof(*f));
    for (uint8_t i = 0; i < TAP_COUNT; i++) {
        f->n[i] = 8;
        f->sum[i] = (uint16_t)(8 * (512 + amp[i]) / 4);
    }
    f->sat = 0; f->ch = 0;
}

/* ---------------- Tests --------------------------------------------- */
static void test_adc_init(void) {
    ADCSRB = 0x55;
    adc_init();
    CHECK(ADCSRB == 0, "adc_init() must clear ADCSRB");
    CHECK((ADCSRA & (1 << ADEN)) != 0, "adc_init() must enable ADC");
}

static void test_schematic_adc_netlist(void) {
    /* PCB Project1: PC0/net23 is LF357 signal; PC1/net24 is battery divider. */
    CHECK(ADC_CH_SIGNAL == 0, "LF357 signal must use schematic PC0/ADC0");
    CHECK(ADC_CH_BAT == 1, "battery divider must use schematic PC1/ADC1");
    CHECK(KEY_DOWN_PIN == PC2 && KEY_RIGHT_PIN == PC3 &&
          KEY_UP_PIN == PC4 && KEY_LEFT_PIN == PC5,
          "key pins must match schematic P7 order");
    /* 512 ADC counts at the divider input = 2.5V; R19/R20 scales to ~14.2V. */
    CHECK(bat_raw16_to_mv(512U * BAT_SUM_N) == 14202U,
          "battery divider conversion must use 22K/4.7K ratio");
}

static void test_timer2_isr_wraparound(void) {
    s_a_hi = 180; s_a_lo = 60;
    TCCR2A = A_SET; TCCR2B = (1 << CS21); TCNT2 = 255;
    isr_TIMER2_COMPA_vect();
    CHECK((TCCR2B & (1 << FOC2A)) != 0, "Timer2 ISR must force compare at TCNT2==255");
    CHECK(OCR2A == 60 && TCNT2 == 0, "Timer2 ISR must schedule low half and reset TCNT2");
    TCCR2A = A_SET; TCCR2B = (1 << CS21); TCNT2 = 10;
    isr_TIMER2_COMPA_vect();
    CHECK((TCCR2B & (1 << FOC2A)) == 0, "Timer2 ISR must not force compare when early");
    CHECK(OCR2A == 180, "Timer2 ISR must schedule high half in normal path");
}

static void test_auto_delay_seqlock_and_curve(void) {
    settings_defaults();
    s_frame_ms = 20;
    s_pub_seq = 0; s_seen_seq = 0;
    s_et_seq = 0; s_et_seen = 0; s_et_skip = 0;
    g_fake_et_active = 1;
    g_mock_delay_hook = fake_frame_hook;

    for (uint8_t k = 0; k < ET_N; k++) {
        if (k < 10) g_fake_et[k] = (uint16_t)(1023U | ET_SAT_BIT);
        else {
            int v = 1023 - (k - 9) * 35;
            if (v < 512) v = 512;
            g_fake_et[k] = (uint16_t)v;
        }
    }
    s_auto_delay = AUTO_DLY_FALLBACK;
    uint8_t res = auto_delay_run();
    CHECK(res == 1, "auto_delay_run() must accept a real flyback curve");
    CHECK(s_auto_delay >= 18 && s_auto_delay <= 26, "auto_delay must land near 22us");

    /* saturation rejection / allowance with even seqlock values */
    for (uint8_t k = 0; k < ET_N; k++) s_et_pub[k] = g_fake_et[k];
    s_et_skip = 0;
    s_et_seq = 20; s_et_seen = 18;
    uint16_t eb[ET_N];
    CHECK(et_get(eb) == 0, "et_get() must reject ET_SAT_BIT curves");
    s_et_seq = 22; s_et_seen = 20;
    CHECK(et_get_ex(eb, 1) == 1, "et_get_ex(...,1) must accept raw saturated curves");

    for (uint8_t k = 0; k < ET_N; k++) g_fake_et[k] = (uint16_t)(1023U | ET_SAT_BIT);
    s_auto_delay = 22;
    res = auto_delay_run();
    CHECK(res == 2 && s_auto_delay == 22, "all-saturated window => res 2, delay preserved");

    for (uint8_t k = 0; k < ET_N; k++) g_fake_et[k] = 512;
    res = auto_delay_run();
    CHECK(res == 0 && s_auto_delay == AUTO_DLY_FALLBACK, "flat curve => res 0, fallback delay");

    g_fake_et_active = 0;
    g_mock_delay_hook = 0;
}

static void test_seqlock_odd_publication_is_rejected(void) {
    frame_t f;
    uint16_t eb[ET_N];
    memset(&f, 0, sizeof(f));
    for (uint8_t i = 0; i < TAP_COUNT; i++) { s_pub.sum[i] = 4000; s_pub.n[i] = 8; }
    s_pub.sat = 0; s_pub.ch = 0;
    s_seen_seq = 0; s_pub_seq = 1;                 /* odd = ISR still publishing */
    CHECK(frame_get(&f) == 0, "frame_get must reject odd seqlock (no torn frame)");
    s_pub_seq = 2;
    CHECK(frame_get(&f) == 1 && f.n[0] == 8, "frame_get must accept a complete even publication");

    for (uint8_t k = 0; k < ET_N; k++) s_et_pub[k] = 300 + k;
    s_et_seen = 0; s_et_skip = 0; s_et_seq = 1;
    CHECK(et_get_ex(eb, 0) == 0, "et_get_ex must reject odd ET seqlock");
    s_et_seq = 2;
    CHECK(et_get_ex(eb, 0) == 1, "et_get_ex must accept complete even ET publication");

    s_bat_pub = 512; s_bat_seen = 0; s_bat_seq = 1;
    CHECK(battery_poll() == 0, "battery_poll must reject odd battery seqlock");
    s_bat_seq = 2;
    CHECK(battery_poll() == 1, "battery_poll must accept complete even battery publication");
}

static void test_overload_rules(void) {
    dsp_baseline_state(5);
    frame_t f;
    dsp_t d;
    int16_t a[4] = {8, 0, 0, 0};
    make_frame(&f, a);
    f.n[0] = PT_BIN - 1; f.sat = 1;
    dsp_frame(&f, &d);
    CHECK(d.ovl == 0, "one saturated sample must not trigger OVERLOAD");
    f.n[0] = 0; f.sat = PT_BIN;
    dsp_frame(&f, &d);
    CHECK(d.ovl == 1, "empty tap must trigger OVERLOAD");
    make_frame(&f, a);
    f.sat = 12;
    dsp_frame(&f, &d);
    CHECK(d.ovl == 1, ">ET_N/4 saturated samples must trigger OVERLOAD");
}

static void test_ground_balance_lms(void) {
    dsp_baseline_state(8);
    frame_t f;
    dsp_t d;
    int16_t ground[4] = {18, 18, 18, 18};
    int16_t target[4] = {30, 27, 24, 21};
    for (uint16_t t = 0; t < 200; t++) {
        s_bump = 0; s_bp_prev = 0; s_bp_noise = 16000;
        s_active = 0; s_nf_hold = 0;
        make_frame(&f, ground);
        dsp_frame(&f, &d);
    }
    int32_t g_st = d.strength;
    CHECK(s_ds.gb_k[0] > 0, "LMS must learn a non-zero per-tap soil coefficient");
    CHECK(g_st < 40, "LMS must suppress common-mode soil on a target-free frame");
    for (uint16_t t = 0; t < 20; t++) {
        s_bump = 0; s_bp_prev = 0; s_bp_noise = 16000;
        s_active = 1; s_nf_hold = 1;       /* real loop: target active -> no LMS learning */
        make_frame(&f, target);
        dsp_frame(&f, &d);
    }
    CHECK(d.strength > g_st, "target must survive soil cancellation");
    CHECK(d.ovl == 0, "ground+target frame must not overload");
}

static void test_warn_update_uses_max_abs_drift(void) {
    dsp_baseline_state(5);
    s_base_ref[0] = 0; s_base_ref[1] = 0;
    s_base[0] =  (int32_t)( OOB_LIM_Q2 + 20) << 12;
    s_base[1] = -((int32_t)(OOB_LIM_Q2 + 20) << 12);
    s_integ_taps = 2;
    det_t r;
    memset(&r, 0, sizeof(r));
    r.cls = CLS_NONE;
    for (uint8_t i = 0; i < (uint8_t)(OOB_HOLD_MS / s_frame_ms + 4); i++) warn_update(&r);
    CHECK(s_oob == 1, "BAL warning must trigger on opposite-signed per-tap drift (v16.19 bug fixed)");
    s_base[0] = s_base[1] = 0;
    for (uint8_t i = 0; i < 4; i++) warn_update(&r);
    CHECK(s_oob == 0, "BAL warning must clear when drift disappears");
}

static void test_gold_audio_and_volume(void) {
    settings_defaults();
    s_bat_mv = 18500; s_volume = 10; s_pinpoint = 0; s_raw_iron = 0;
    audio_stop();
    det_t r;
    memset(&r, 0, sizeof(r));
    r.thr = 20; r.strength = 80; r.id10 = 350; r.fe = 110;
    cfg.gold_mode = 1; cfg.tone = 8; r.cls = CLS_NONFE;
    audio_update(&r, 0);
    CHECK(s_audio_freq == 450, "Gold Sense ON: NONFE must play 450 Hz");
    r.cls = CLS_GOLD;
    audio_update(&r, 0);
    uint16_t fe = s_audio_freq;
    audio_update(&r, 1);
    CHECK(fe > 450 && s_audio_freq > fe, "GOLD must produce a distinct two-tone");
    cfg.tone = 1; cfg.gold_mode = 0; r.cls = CLS_NONFE;
    s_volume = 10; audio_stop(); audio_update(&r, 0);
    CHECK(s_audio_vol == 10, "audio_tone must record volume 10");
    s_volume = 3; audio_update(&r, 0);
    CHECK(s_audio_vol == 3, "volume change at constant frequency must be applied");
}

static void test_lcd_bounds(void) {
    settings_defaults();
    s_bat_mv = 18500; s_pinpoint = 0; s_disc_hold = 0;
    s_oob = 0; s_noisy = 0; s_pol = 0;
    cfg.depth_ref_amp = 0;
    g_mock_delay_hook = lcd_sniffer_hook;
    det_t r;
    memset(&r, 0, sizeof(r));
    r.thr = 25; r.strength = 100;
#if DEMO_MIN_UI
    lcd_sniffer_reset();
    r.cls = CLS_GOLD;
    show_search(&r, 0);
    CHECK(strlen(g_lcd[0]) <= 16 && strlen(g_lcd[1]) <= 16, "Demo UI must stay within 16 columns");
    CHECK(strstr(g_lcd[1], "GOLD") != NULL, "Demo UI must still identify GOLD");
    CHECK(g_lcd_cg == 0, "no CGRAM writes are allowed");
#else
    lcd_sniffer_reset();
    r.cls = CLS_GOLD; r.id10 = 420; r.fe = 150;
    cfg.iron_reject = 15;
    show_search(&r, 0);
    CHECK(strncmp(g_lcd[0], "ID:42 GOLD +17", 14) == 0, "Full UI must show gold ID/FE");
    CHECK(strlen(g_lcd[0]) <= 16 && g_lcd_cg == 0, "Full UI must fit 16 cols without CGRAM");
    lcd_sniffer_reset();
    r.cls = CLS_NONFE; r.id10 = 800; r.fe = 400;
    cfg.iron_reject = 25;
    show_search(&r, 0);
    CHECK(strcmp(g_lcd[0], "ID:80 NON-FE:-99") == 0, "Full UI must clamp extreme FE to -99");
#endif
    g_mock_delay_hook = 0;
}

static void test_resets_and_math(void) {
    s_nf_dl[0] = 999; s_nf_dl[7] = 888; s_nf_di = 5;
    s_ds.gb_k[0] = 77; s_raw[0] = 123;
    dsp_reset();
    CHECK(s_nf_di == 0 && s_nf_dl[0] == 0 && s_nf_dl[7] == 0, "dsp_reset clears noise delay");
    CHECK(s_ds.gb_k[0] == 0 && s_raw[0] == 0, "dsp_reset clears LMS coefficients and raw taps");
    s_tid_init = 1; s_raw_iron = 3; s_t8lev = 2; s_vco_f = 950; s_gt_hc = 4;
    s_det_conf = 2; s_id_n = 2;
    detect_reset();
    CHECK(s_tid_init == 0 && s_raw_iron == 0 && s_t8lev == 0 && s_vco_f == 0 && s_gt_hc == 0 &&
          s_det_conf == 0 && s_id_n == 0, "detect_reset clears classifier/audio/confirmation state");
    CHECK(isqrt32(0) == 0 && isqrt32(10000) == 100 && isqrt32(65535) == 255, "isqrt32");
    CHECK(log2q8(256) == 8 * 256, "log2q8");
    const uint8_t vec[9] = {'1','2','3','4','5','6','7','8','9'};
    CHECK(crc16_ccitt(vec, 9) == 0x29B1, "CRC-16/CCITT-FALSE check value");
    int32_t c8[ET_N], c16[ET_N], c32[ET_N];
    for (uint8_t k = 0; k < ET_N; k++) {
        c8[k]  = (int32_t)(1000.0 * exp(-(double)k * 1.6 / 8.0));
        c16[k] = (int32_t)(1000.0 * exp(-(double)k * 1.6 / 16.0));
        c32[k] = (int32_t)(1000.0 * exp(-(double)k * 1.6 / 32.0));
    }
    int16_t id8 = et_fit(c8, ET_MIN_AMP_Q4), id16 = et_fit(c16, ET_MIN_AMP_Q4), id32 = et_fit(c32, ET_MIN_AMP_Q4);
    CHECK(id8 > 0 && id16 > id8 && id32 > id16 && id32 <= 990, "et_fit monotonic IDs");
    int32_t cstrong[ET_N];
    for (uint8_t k = 0; k < ET_N; k++)
        cstrong[k] = (int32_t)(100000.0 * exp(-(double)k * 1.6 / 32.0));
    CHECK(et_fit(cstrong, ET_MIN_AMP_Q4) > 0, "et_fit must remain valid for a strong long-tail curve");
    model_t m = {};
    m.valid = 1; m.c_id = 0; m.c_fe = 0;
    m.i_xx = 100000; m.i_yy = 100000; m.i_x1 = 100000; m.i_xy = 100000;
    CHECK(model_score(&m, 990, 400) == INT32_MAX, "model_score must saturate instead of overflowing");
}

/* ---------------- Demo100 tests ------------------------------------- */
#if POWER_LIMIT
static void eeprom_blank(void) { memset(g_mock_eeprom, 0xFF, sizeof(g_mock_eeprom)); }
static void eeprom_install_token(void) {
    eeprom_update_word((uint16_t *)(uintptr_t)DEMO_INST_ADDR, DEMO_INST_MAGIC);
}
static void demo_test_prepare(void) {
    g_mock_delay_hook = demo_delay_hook;
    g_delay_calls = 0;
    s_demo_active = 0;
}

static void test_demo_fresh_install_and_100_boots(void) {
    demo_test_prepare();
    eeprom_blank();
    eeprom_install_token();
    g_demo_locked = 0;
    if (setjmp(g_demo_jmp) == 0) {
        demo_init();
        CHECK(g_demo_locked == 0, "fresh install must NOT lock");
    } else {
        CHECK(false, "fresh install unexpectedly locked");
    }
    CHECK(eeprom_read_word((const uint16_t *)(uintptr_t)DEMO_INST_ADDR) == 0,
          "install token must be consumed by firmware");
    CHECK(s_demo.boots_left == DEMO_BOOTS - 1, "first boot must decrement boots_left");
    CHECK(s_demo.sec_left >= (uint32_t)DEMO_HOURS * 3600UL - 2 &&
          s_demo.sec_left <= (uint32_t)DEMO_HOURS * 3600UL,
          "fresh install must grant 100 hours");
    demo_rec_t r;
    CHECK(demo_load(&r) == 1 && r.seq == 1 && !r.locked, "one valid rotated record must exist");

    for (volatile uint16_t b = 2; b <= DEMO_BOOTS; b++) {
        g_demo_locked = 0;
        if (setjmp(g_demo_jmp) == 0) {
            demo_init();
            CHECK(g_demo_locked == 0, "boots below the limit must NOT lock");
        } else {
            CHECK(false, "premature demo lock");
        }
        CHECK(demo_load(&r) == 1 && r.boots_left == (uint16_t)(DEMO_BOOTS - b),
              "boot quota must decrease monotonically");
    }
    g_demo_locked = 0;
    if (setjmp(g_demo_jmp) == 0) {
        demo_init();
        CHECK(false, "101st power-on must lock");
    } else {
        CHECK(g_demo_locked == 1, "101st power-on must enter permanent lock");
    }
    CHECK(demo_load(&r) == 1 && r.locked == 1, "locked record must be persisted");
}

static void test_demo_100_hours(void) {
    demo_test_prepare();
    eeprom_blank();
    eeprom_install_token();
    g_demo_locked = 0;
    if (setjmp(g_demo_jmp) == 0) {
        demo_init();
        CHECK(g_demo_locked == 0, "fresh install for hour test must not lock");
    } else {
        CHECK(false, "hour test install unexpectedly locked");
    }
    g_mock_delay_hook = 0;
    g_demo_locked = 0;
    if (setjmp(g_demo_jmp) == 0) {
        for (uint16_t i = 0; i < 6000; i++) demo_add_ms(60000);   /* 100 h */
        CHECK(false, "100 hours of operation must lock");
    } else {
        CHECK(g_demo_locked == 1, "hour expiry must enter permanent lock");
    }
    demo_rec_t r;
    CHECK(demo_load(&r) == 1 && r.locked == 1, "hour expiry must persist locked record");
}

static void test_demo_erase_tamper_rollback_and_reprogram(void) {
    demo_test_prepare();
    /* 1) plain EEPROM erase without .eep token => permanent lock */
    eeprom_blank();
    g_demo_locked = 0;
    if (setjmp(g_demo_jmp) == 0) {
        demo_init();
        CHECK(false, "blank EEPROM (erase only) must lock");
    } else {
        CHECK(g_demo_locked == 1, "erase-only must NOT mint a new license");
    }
    /* 2) proper reprogram: chip erase + flash + .eep token => fresh license */
    eeprom_blank();
    eeprom_install_token();
    g_demo_locked = 0;
    if (setjmp(g_demo_jmp) == 0) {
        demo_init();
        CHECK(g_demo_locked == 0, "reprogramming with .eep must re-arm the demo");
    } else {
        CHECK(false, "reprogram with valid token unexpectedly locked");
    }
    /* 3) partial write: one invalid copy, one valid copy => still usable */
    memset(g_mock_eeprom + DEMO_A_ADDR, 0x00, DEMO_REC_SIZE);
    demo_rec_t r;
    CHECK(demo_load(&r) == 1, "one torn EEPROM copy must be tolerated");
    /* 4) both copies invalid => fail closed */
    memset(g_mock_eeprom + DEMO_B_ADDR, 0x00, DEMO_REC_SIZE);
    g_demo_locked = 0;
    if (setjmp(g_demo_jmp) == 0) {
        demo_init();
        CHECK(false, "both copies invalid must lock");
    } else {
        CHECK(g_demo_locked == 1, "corrupt license area must lock");
    }
    /* 5) rollback of high-water mark => lock */
    eeprom_blank();
    eeprom_install_token();
    g_demo_locked = 0;
    if (setjmp(g_demo_jmp) == 0) {
        demo_init();
        CHECK(g_demo_locked == 0, "setup for rollback test must succeed");
    } else { CHECK(false, "rollback setup locked"); }
    CHECK(demo_load(&r) == 1, "rollback setup must have a valid record");
    eeprom_update_word((uint16_t *)(uintptr_t)DEMO_HI_ADDR, (uint16_t)(r.seq + 10));
    g_demo_locked = 0;
    if (setjmp(g_demo_jmp) == 0) {
        demo_init();
        CHECK(false, "restoring an older record must lock");
    } else {
        CHECK(g_demo_locked == 1, "high-water seq must prevent rollback");
    }
    g_mock_delay_hook = 0;
}

static void test_demo_settings_and_factory_reset_do_not_touch_license(void) {
    demo_test_prepare();
    eeprom_blank();
    eeprom_install_token();
    g_demo_locked = 0;
    if (setjmp(g_demo_jmp) == 0) {
        demo_init();
        CHECK(g_demo_locked == 0, "setup must succeed");
    } else { CHECK(false, "setup unexpectedly locked"); }
    uint8_t before[DEMO_REC_SIZE * 2 + 8];
    memcpy(before, g_mock_eeprom + DEMO_A_ADDR, sizeof(before));
    settings_defaults();
    settings_save();
    CHECK(memcmp(before, g_mock_eeprom + DEMO_A_ADDR, sizeof(before)) == 0,
          "settings_save/Factory Reset must not overwrite Demo100 license area");
    s_volume = 7;
    eeprom_update_byte((uint8_t *)(uintptr_t)EEPROM_VOL_ADDR, s_volume);
    CHECK(memcmp(before, g_mock_eeprom + DEMO_A_ADDR, sizeof(before)) == 0,
          "volume EEPROM write must not overwrite Demo100 license area");
    g_mock_delay_hook = 0;
}

static void test_demo_lock_stops_tx_and_audio(void) {
    demo_test_prepare();
    eeprom_blank();                 /* no token => lock */
    g_demo_locked = 0;
    TIMSK1 = 0xff; TIMSK2 = 0xff; TIMSK0 = 0xff;
    PORTB &= ~(1 << TX_PIN);
    if (setjmp(g_demo_jmp) == 0) {
        demo_init();
        CHECK(false, "demo_init without token must lock");
    } else {
        CHECK(g_demo_locked == 1, "lock flag must be set");
    }
    CHECK(TIMSK1 == 0 && TIMSK2 == 0 && TIMSK0 == 0, "lock must stop all timers");
    CHECK((PORTB & (1 << TX_PIN)) != 0, "lock must force TX idle (MOSFET OFF)");
    g_mock_delay_hook = 0;
}
#endif /* POWER_LIMIT */


/* v16.20: بالا بردن یکنواخت کویل نباید هدف تلقی شود و پس از آن هدف واقعی شناسایی شود */
static void test_lift_window_uniform_step_is_not_target(void) {
    dsp_baseline_state(4);
    frame_t f;
    dsp_t d;
    det_t r;
    int16_t rest[4] = { 0, 0, 0, 0 };
    int16_t up[4]   = { 40, 40, 40, 40 };   /* حرکت یکنواخت: هر چهار تپ هم‌اندازه */
    for (uint16_t t = 0; t < 60; t++) {      /* نشست اولیه */
        make_frame(&f, rest); dsp_frame(&f, &d); detect_run(&d, &r);
    }
    CHECK(!s_active, "baseline: no target without a target");

    uint8_t lift_seen = 0;
    int act_frames = 0;
    for (uint16_t t = 0; t < 30; t++) {
        make_frame(&f, up); dsp_frame(&f, &d);
        if (d.lift) lift_seen = 1;
        detect_run(&d, &r);
        if (s_active) act_frames++;
    }
    CHECK(lift_seen, "uniform coil lift must be recognised as a balance gesture");
    CHECK(act_frames == 0, "uniform coil lift must NEVER raise a target alarm");

    /* کویل به زمین برمی‌گردد: چند صد میلی‌ثانیه پنجره باز می‌ماند، بعد باید تمیز شود */
    for (uint16_t t = 0; t < 20; t++) { make_frame(&f, rest); dsp_frame(&f, &d); detect_run(&d, &r); }
    CHECK(!s_active, "returning the coil to the ground must not leave a latched target");

    /* هدف واقعی بعد از حرکت کویل: پروفایل نزولی تپ‌ها. تا ۵ فریم صبر می‌کنیم تا
       خط مبنای سریعِ پنجره بنشیند و آستانه از حالت حرکت پاک شود (طراحی v16.20). */
    int16_t tgt[4] = { 34, 28, 20, 12 };
    uint8_t hit = 0;
    for (uint16_t t = 0; t < 40 && !hit; t++) {
        make_frame(&f, tgt); dsp_frame(&f, &d); detect_run(&d, &r);
        if (t >= 4 && s_active) hit = 1;
    }
    CHECK(hit, "a real target after a coil lift must still be detected");

    /* هدف بزرگ و کند (مثل نقره/شمش طلا با tau=100us): افت >= 35% بین تپ اول و آخر دارد،
       پس نباید به اشتباه به‌عنوان حرکت یکنواخت کویل حذف شود. */
    for (uint16_t t = 0; t < 40; t++) { make_frame(&f, rest); dsp_frame(&f, &d); detect_run(&d, &r); }
    int16_t slow_bar[4] = { 90, 77, 65, 56 };
    uint8_t slow_hit = 0, slow_lift = 0;
    for (uint16_t t = 0; t < 25; t++) {
        make_frame(&f, slow_bar); dsp_frame(&f, &d); detect_run(&d, &r);
        if (d.lift) slow_lift = 1;
        if (s_active && r.cls == CLS_NONFE) slow_hit = 1;
    }
    CHECK(!slow_lift, "large slow-decaying metal bar (tau=100us) must NOT trigger coil lift");
    CHECK(slow_hit, "large slow-decaying metal bar (tau=100us) must be detected as NONFE");

    /* تفکیک آهن از غیرآهن در iron_reject=5 و حداکثر 30: آهن IRON و غیرآهن خالص (fe=100) همیشه NONFE */
    cfg.iron_reject = 5;
    CHECK(classify(790, 250) == CLS_IRON,  "iron (fe=250) must be classified as CLS_IRON at iron_reject=5");
    CHECK(classify(790, 100) == CLS_NONFE, "non-ferrous (fe=100) must be classified as CLS_NONFE at iron_reject=5");
    cfg.iron_reject = IRON_SET_MAX;
    CHECK(classify(790, 100) == CLS_NONFE, "pure non-ferrous (fe=100) must remain CLS_NONFE even at max iron_reject");

    /* انحنای ET (IRON_VISC_MIN=35): در تنظیم پیش‌فرض (14 => gate=190) آهن ویسکوز رد و غیرآهن نمایی حفظ می‌شود */
    cfg.iron_reject = IRON_SET_DEFAULT;
    s_et_visc16 = 40;
    s_et_visc_valid = 1;
    CHECK(classify(790, 160) == CLS_IRON,  "viscous iron (visc=40, fe=160) must be CLS_IRON with IRON_VISC_MIN=35");
    s_et_visc16 = 16;
    CHECK(classify(790, 160) == CLS_NONFE, "exponential non-ferrous (visc=16, fe=160) must remain CLS_NONFE");
    s_et_visc_valid = 0;
    CHECK(classify(300, 100) != CLS_GOLD, "weak target without a valid ET curve must not reuse stale GOLD viscosity");

    /* رگرسیون باگ پنهان s_lift_mv: هنگام ورود به مرحلهٔ settle باید s_lift_mv=0 شود و s_nf سریع کاهش یابد */
    dsp_baseline_state(4);
    s_nf = 400;
    make_frame(&f, up); dsp_frame(&f, &d); detect_run(&d, &r);
    CHECK(s_lift_hold == 1 && s_lift_mv == 1, "active uniform lift must set s_lift_hold and s_lift_mv");
    int32_t nf_during_lift = s_nf;
    CHECK(nf_during_lift == 400, "nf_learn must stay frozen during active coil lift");
    /* پس از جذب پله توسط ground_track، ادامهٔ همان سطح دیگر lift نیست و باید وارد settle شود */
    uint8_t settled_mv_zero = 0;
    for (uint16_t t = 0; t < 16; t++) {
        make_frame(&f, up); dsp_frame(&f, &d); detect_run(&d, &r);
        if (s_lift_hold && !d.lift && s_lift_mv == 0) settled_mv_zero = 1;
    }
    CHECK(settled_mv_zero && s_lift_mv == 0, "s_lift_mv must clear as soon as lift stops (settle phase)");
    CHECK(s_nf < nf_during_lift / 2, "nf_learn must rapidly re-converge during settle phase");
}

int main(void) {
    test_adc_init();
    test_schematic_adc_netlist();
    test_timer2_isr_wraparound();
    test_auto_delay_seqlock_and_curve();
    test_seqlock_odd_publication_is_rejected();
    test_overload_rules();
    test_ground_balance_lms();
    test_warn_update_uses_max_abs_drift();
    test_gold_audio_and_volume();
    test_lcd_bounds();
    test_resets_and_math();
#if !POWER_LIMIT
    test_lift_window_uniform_step_is_not_target();
#endif
#if POWER_LIMIT
    test_demo_fresh_install_and_100_boots();
    test_demo_100_hours();
    test_demo_erase_tamper_rollback_and_reprogram();
    test_demo_settings_and_factory_reset_do_not_touch_license();
    test_demo_lock_stops_tx_and_audio();
    printf("FelezJoo v16.20 Demo100 host tests: %d passed, %d failed\n", g_pass, g_fail);
#else
    printf("FelezJoo v16.20 Full host tests: %d passed, %d failed\n", g_pass, g_fail);
#endif
    return g_fail ? 1 : 0;
}
