#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>

/* Compile the real AVR v16.19 firmware on host using AVR mock headers */
#define main firmware_main
#define key_t fj_key_t
#include "../firmware/v16.19/FelezJoo_v16.19.ino"
#undef key_t
#undef main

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
    if (g_lcd_hi_nibble) {
        g_lcd_hi = nib;
        g_lcd_hi_nibble = 0;
        return;
    }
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
    /* Publish one frame + one ET curve each time frame_wait polls _delay_us */
    for (uint8_t i = 0; i < TAP_COUNT; i++) {
        s_pub.sum[i] = 5000;
        s_pub.n[i]   = PT_BIN;
    }
    s_pub.sat = 0;
    for (uint8_t k = 0; k < ET_N; k++) s_et_pub[k] = g_fake_et[k];
    s_pub_seq++;
    s_et_seq++;
}

static void test_adc_init(void) {
    ADCSRB = 0x55;
    adc_init();
    CHECK(ADCSRB == 0, "adc_init() must clear ADCSRB to 0");
    CHECK((ADCSRA & (1 << ADEN)) != 0, "adc_init() must enable ADC");
}

static void test_timer2_isr_wraparound(void) {
    /* Bug fix check: previously (uint8_t)(TCNT2 + 1) >= h wrapped 255 -> 0 < h */
    s_a_hi = 180;
    s_a_lo = 60;
    TCCR2A = A_SET;       /* rising edge just fired -> ISR switches to A_CLR and checks TCNT2 >= h-1 */
    TCCR2B = (1 << CS21);
    TCNT2  = 255;         /* timer overflowed past h=180 and sits at 255 */
    isr_TIMER2_COMPA_vect();
    CHECK((TCCR2B & (1 << FOC2A)) != 0, "Timer2 ISR must force compare (FOC2A) when TCNT2==255 >= h-1");
    CHECK(OCR2A == 60, "Timer2 ISR must schedule s_a_lo after forced edge");
    CHECK(TCNT2 == 0, "Timer2 ISR must reset TCNT2 after forced edge");

    /* Normal non-late case: TCNT2 == 10 < h-1 (179) -> must NOT force FOC2A */
    TCCR2A = A_SET;
    TCCR2B = (1 << CS21);
    TCNT2  = 10;
    isr_TIMER2_COMPA_vect();
    CHECK((TCCR2B & (1 << FOC2A)) == 0, "Timer2 ISR must not force compare when TCNT2 < h-1");
    CHECK(OCR2A == 180, "Timer2 ISR must schedule s_a_hi in normal path");
}

static void test_auto_delay_with_flyback_saturation(void) {
    settings_defaults();
    s_frame_ms = 20;
    g_fake_et_active = 1;
    g_mock_delay_hook = fake_frame_hook;

    /* Case 1: Realistic flyback saturated for k=0..9 (raw=1023 | ET_SAT_BIT), then decays to 512 */
    for (uint8_t k = 0; k < ET_N; k++) {
        if (k < 10) g_fake_et[k] = (uint16_t)(1023U | ET_SAT_BIT);
        else {
            int val = 1023 - (k - 9) * 35;
            if (val < 512) val = 512;
            g_fake_et[k] = (uint16_t)val;
        }
    }
    s_auto_delay = AUTO_DLY_FALLBACK;
    uint8_t res = auto_delay_run();
    CHECK(res == 1, "auto_delay_run() must succeed (res==1) when early flyback is saturated");
    /* k=0..9 are saturated at 1023, k=10 is 988 (drop=35 > span/16=31) => k=10 => d = 4 + 10*1.6 + 2 = 22us */
    CHECK(s_auto_delay >= 18 && s_auto_delay <= 26, "auto_delay_run() must find flyback exit around 20-24us");

    /* Confirm et_get() STILL rejects curves containing ET_SAT_BIT (so et_fit is protected) */
    uint16_t eb[ET_N];
    s_et_skip = 0;
    s_et_seq++;
    CHECK(et_get(eb) == 0, "et_get() must reject ET curves with ET_SAT_BIT set");
    s_et_seq++;
    CHECK(et_get_ex(eb, 1) == 1, "et_get_ex(..., 1) must accept raw ET curves with ET_SAT_BIT");

    /* Case 2: All 40 points saturated -> must return 2 (saturated), NOT 0 (no coil) */
    for (uint8_t k = 0; k < ET_N; k++) g_fake_et[k] = (uint16_t)(1023U | ET_SAT_BIT);
    s_auto_delay = 22;
    res = auto_delay_run();
    CHECK(res == 2, "auto_delay_run() must return 2 when entire window is saturated");
    CHECK(s_auto_delay == 22, "auto_delay_run() must preserve previous s_auto_delay when saturated");

    /* Case 3: No coil (flat unsaturated baseline around 512) -> must return 0 */
    for (uint8_t k = 0; k < ET_N; k++) g_fake_et[k] = 512;
    s_auto_delay = 30;
    res = auto_delay_run();
    CHECK(res == 0, "auto_delay_run() must return 0 on flat unsaturated curve (no coil)");
    CHECK(s_auto_delay == AUTO_DLY_FALLBACK, "auto_delay_run() must set fallback delay when no coil");

    g_fake_et_active = 0;
    g_mock_delay_hook = 0;
}

static void test_per_tap_sample_counts_and_overload(void) {
    settings_defaults();
    dsp_reset();
    detect_reset();
    for (uint8_t i = 0; i < TAP_COUNT; i++) s_base[i] = (int32_t)(512L * 4L) << 12;

    /* 1 saturated sample in tap 0 -> n[0] = PT_BIN - 1, others = PT_BIN, sat = 1 -> NOT overload */
    frame_t f;
    memset(&f, 0, sizeof(f));
    f.n[0] = PT_BIN - 1; f.sum[0] = (uint16_t)(520U * f.n[0]);
    for (uint8_t i = 1; i < TAP_COUNT; i++) {
        f.n[i] = PT_BIN; f.sum[i] = (uint16_t)(512U * f.n[i]);
    }
    f.sat = 1;
    dsp_t d;
    dsp_frame(&f, &d);
    CHECK(d.ovl == 0, "Single saturated sample must not trigger OVERLOAD");
#if DBG_SCREEN
    CHECK(s_dbg_raw[0] == 520, "Tap 0 average must divide by f.n[0] (520), not fixed PT_BIN");
    CHECK(s_dbg_raw[1] == 512, "Tap 1 average must divide by f.n[1] (512)");
#endif

    /* Tap 0 completely saturated (n[0] == 0) -> MUST trigger OVERLOAD */
    f.n[0] = 0; f.sum[0] = 0; f.sat = PT_BIN;
    dsp_frame(&f, &d);
    CHECK(d.ovl == 1, "Empty tap (n[0]==0) must trigger OVERLOAD");

    /* >25% of ET_N saturated -> MUST trigger OVERLOAD */
    for (uint8_t i = 0; i < TAP_COUNT; i++) { f.n[i] = PT_BIN - 3; f.sum[i] = (uint16_t)(512U * f.n[i]); }
    f.sat = 12;
    dsp_frame(&f, &d);
    CHECK(d.ovl == 1, "More than ET_N/4 saturated samples must trigger OVERLOAD");
}

static void test_gold_audio_and_volume(void) {
    settings_defaults();
    s_bat_mv = 18500;
    s_volume = 10;
    s_pinpoint = 0;
    s_raw_iron = 0;
    audio_stop();

    det_t r;
    memset(&r, 0, sizeof(r));
    r.thr = 20;
    r.strength = 80;
    r.id10 = 350;
    r.fe = 110;

    /* Gold Sense = ON (1), default Tone 8: NONFE plays low 450 Hz, GOLD plays crisp two-tone */
    cfg.gold_mode = 1;
    cfg.tone = 8;
    r.cls = CLS_NONFE;
    audio_update(&r, 0);
    CHECK(s_audio_freq == 450, "Gold Sense ON must play 450 Hz for CLS_NONFE");

    r.cls = CLS_GOLD;
    audio_update(&r, 0);
    uint16_t f_even = s_audio_freq;
    audio_update(&r, 1);
    uint16_t f_odd = s_audio_freq;
    CHECK(f_even > 450, "Gold Sense ON must play higher tone for CLS_GOLD than CLS_NONFE");
    CHECK(f_odd > f_even, "Gold Sense ON must produce distinct two-tone on odd frames for CLS_GOLD");

    /* Tone 12 (VCO) with GOLD: odd-frame two-tone must NOT be swallowed by VCO smoothing */
    cfg.tone = 12;
    cfg.gold_mode = 2;
    audio_stop();
    audio_update(&r, 0);
    uint16_t vco_even = s_audio_freq;
    audio_update(&r, 1);
    uint16_t vco_odd = s_audio_freq;
    CHECK(vco_odd >= (uint16_t)(vco_even + (vco_even / 5U)), "Tone 12 GOLD two-tone must persist after VCO filter");

    /* Volume change at same frequency must update s_audio_vol */
    cfg.tone = 1;
    cfg.gold_mode = 0;
    r.cls = CLS_NONFE;
    s_volume = 10;
    audio_stop();
    audio_update(&r, 0);
    CHECK(s_audio_vol == 10 && s_audio_freq == TONE_F_HI, "audio_tone must record s_audio_vol==10");
    s_volume = 3;
    audio_update(&r, 0);
    CHECK(s_audio_vol == 3, "audio_update must reapply audio_tone when s_volume changes at constant frequency");
}

static void test_lcd_show_search_bounds_and_gold(void) {
    settings_defaults();
    s_bat_mv = 18500;
    s_pinpoint = 0;
    s_disc_hold = 0;
    g_mock_delay_hook = lcd_sniffer_hook;

    det_t r;
    memset(&r, 0, sizeof(r));
    r.thr = 25;
    r.strength = 100;

    /* 1. Debug screen 2 with max 4-digit ADC readings (1023) must fit in 16 chars without overflow */
#if DBG_SCREEN
    lcd_sniffer_reset();
    s_dbg_mode = 2;
    s_dbg_raw[0] = 1023; s_dbg_raw[1] = 1023; s_dbg_raw[2] = 1023;
    s_auto_delay = 22;
    s_nf = 160;
    show_search(&r, 0);
    CHECK(strcmp(g_lcd[0], "A1023B1023C1023 ") == 0, "Debug screen 2 must format 4-digit channels without overflow");
    s_dbg_mode = 0;
#endif

    /* 2. CLS_GOLD with valid id10 and fe must show GOLD, NOT NON-FE */
    lcd_sniffer_reset();
    r.cls = CLS_GOLD;
    r.id10 = 420;
    r.fe = 150;
    cfg.iron_reject = 15; /* iron_gate = 350 - 10*15 = 200 -> fr = (200 - 150)/2 = +25 */
    show_search(&r, 0);
    CHECK(strncmp(g_lcd[0], "ID:42 GOLD +25", 14) == 0, "show_search must display 'ID:42 GOLD +25' for CLS_GOLD");

    /* 3. CLS_NONFE with extreme fe=400 (raw fr = -150) must clamp to -99 and fit in 16 chars */
    lcd_sniffer_reset();
    r.cls = CLS_NONFE;
    r.id10 = 800;
    r.fe = 400;
    cfg.iron_reject = 25; /* iron_gate = 350 - 10*25 = 100 -> (100 - 400)/2 = -150 -> clamped to -99 */
    show_search(&r, 0);
    CHECK(strcmp(g_lcd[0], "ID:80 NON-FE:-99") == 0, "show_search must clamp fr to -99 so NON-FE fits in 16 cols");

    g_mock_delay_hook = 0;
}

static void test_resets_and_math(void) {
    /* dsp_reset clears s_nf_dl and s_nf_di */
    s_nf_dl[0] = 999; s_nf_dl[7] = 888; s_nf_di = 5;
    dsp_reset();
    CHECK(s_nf_di == 0 && s_nf_dl[0] == 0 && s_nf_dl[7] == 0, "dsp_reset must clear noise delay line");

    /* detect_reset clears s_tid_init, s_raw_iron, s_t8lev, s_vco_f, s_gt_hc */
    s_tid_init = 1; s_raw_iron = 3; s_t8lev = 2; s_vco_f = 950; s_gt_hc = 4;
    detect_reset();
    CHECK(s_tid_init == 0 && s_raw_iron == 0 && s_t8lev == 0 && s_vco_f == 0 && s_gt_hc == 0,
          "detect_reset must clear all classifier/audio state variables");

    /* Basic math sanity */
    CHECK(isqrt32(0) == 0 && isqrt32(10000) == 100 && isqrt32(65535) == 255, "isqrt32 accuracy");
    CHECK(log2q8(256) == 8 * 256, "log2q8(256) == 2048");
    const uint8_t vec[9] = {'1','2','3','4','5','6','7','8','9'};
    CHECK(crc16_ccitt(vec, 9) == 0x29B1, "CRC-16/CCITT-FALSE standard check value 0x29B1");

    /* Pure exponential decays must yield monotonic IDs across tau = 8, 16, 32 us */
    int32_t c8[ET_N], c16[ET_N], c32[ET_N];
    for (uint8_t k = 0; k < ET_N; k++) {
        c8[k]  = (int32_t)(1000.0 * exp(-(double)k * 1.6 / 8.0));
        c16[k] = (int32_t)(1000.0 * exp(-(double)k * 1.6 / 16.0));
        c32[k] = (int32_t)(1000.0 * exp(-(double)k * 1.6 / 32.0));
    }
    int16_t id8  = et_fit(c8,  ET_MIN_AMP_Q4);
    int16_t id16 = et_fit(c16, ET_MIN_AMP_Q4);
    int16_t id32 = et_fit(c32, ET_MIN_AMP_Q4);
    CHECK(id8 > 0 && id16 > id8 && id32 > id16 && id32 <= 990,
          "et_fit must extract strictly monotonic positive IDs for tau = 8, 16, 32 us");
}

int main(void) {
    test_adc_init();
    test_timer2_isr_wraparound();
    test_auto_delay_with_flyback_saturation();
    test_per_tap_sample_counts_and_overload();
    test_gold_audio_and_volume();
    test_lcd_show_search_bounds_and_gold();
    test_resets_and_math();

    printf("FelezJoo v16.19 host tests: %d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
