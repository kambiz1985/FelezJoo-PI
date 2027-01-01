/* Search loop of x3 3.35 FULL, step 9.3a:
 *   14-pulse frame (0x2854) -> window sum (0x2AEA) -> detection flag (0x2CBC)
 *   -> no-target path (0x3464) -> idle line (0x3A16) -> UP key (0x3BB6)
 *   -> baseline update (0x3DE2) -> battery (0x44C4) -> counter (0x4686).
 * Every constant cites a byte address of the oracle image; the branches marked
 * 9.3b / 9.4 are not implemented yet and are not exercised by the tests.
 */
#include <avr/io.h>
#include <avr/eeprom.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <util/delay_basic.h>
#include <util/delay.h>
#include "fj_hw.h"
#include "fj_lcd_hw.h"
#include "fj_glyphs.h"
#include "fj_search.h"
#include "fj_boot.h"
#include "c/fj_echo.h"
#include "c/fj_echo_delay.h"
#include "c/fj_balance.h"
#include "c/fj_screens.h"
#include "c/fj_power.h"

/* ---- EEPROM settings loader, flash 0x2052..0x22E0 ----------------------
 * Ranges and defaults were read off the oracle, both from the code and by
 * booting it with a blank EEPROM (probe_blank.js): every out-of-range cell is
 * skipped, so the field keeps the value the compiled-in preload put in RAM:
 *   freq 200, pulse 160, BackLight 5, Volume 2, Sensitivity 17, Delay 10,
 *   Tone 10, Integ.W 44, Ground 5, Speed 7, Iron Reject 0.
 * The frequency is special: when it is out of range the loader jumps to
 * 0x2230, which writes all eleven cells back and sets [0x062B] = 1. */
fj_cfg_t fj_cfg;
uint8_t  fj_cfg_repaired;

static uint8_t  rd8(uint8_t a)  { return eeprom_read_byte((const uint8_t *)(uint16_t)a); }
static uint16_t rd16(uint8_t a) { return eeprom_read_word((const uint16_t *)(uint16_t)a); }
/* 0x5222 reads a byte and sign-extends it (brlt/brge tests), 0x521a a word. */
static uint8_t rng(uint8_t a, uint8_t def, int8_t lo, int8_t hi)
{
    uint8_t v = rd8(a);
    return ((int8_t)v >= lo && (int8_t)v < hi) ? v : def;
}

void fj_cfg_load(void)
{
    uint16_t f  = rd16(FJ_EE_FREQ);
    uint8_t  pu_lo = rd8(FJ_EE_PULSE), pu_hi = rd8(FJ_EE_PULSE + 1);
    uint16_t pu = (uint16_t)(pu_lo | (pu_hi << 8));
    uint8_t  d_raw = rd8(FJ_EE_DELAY), i_raw = rd8(FJ_EE_INTEG_S);

    fj_cfg.freq  = (f >= 35u && f < 1000u) ? f : 200u;              /* 0x20B0 */
    fj_cfg.pulse = (pu >= 100u && pu < 501u) ? pu : 160u;           /* 0x20D4 */
    fj_cfg.light  = rng(FJ_EE_LIGHT, 5, 0, 11);                     /* 0x20F8 */
    fj_cfg.volume = rng(FJ_EE_VOLUME, 2, 0, 11);                    /* 0x2116 */
    fj_cfg.sens   = rng(FJ_EE_SENS, 17, 1, 21);                     /* 0x2134 */
    /* Delay (0x2152) and Integ.W (0x21A2) must also satisfy d + i < 112. */
    fj_cfg.delay = ((int8_t)d_raw >= 0 && d_raw < 99 &&
                    (int8_t)i_raw < (int8_t)(112 - d_raw)) ? d_raw : 10;
    fj_cfg.tone   = rng(FJ_EE_TONE, 10, 1, 13);                     /* 0x2184 */
    fj_cfg.integ_s = ((int8_t)i_raw >= 10 && i_raw < 99 &&
                      (int8_t)i_raw < (int8_t)(112 - d_raw)) ? i_raw : 44;
    fj_cfg.ground = rng(FJ_EE_GROUND, 5, 0, 11);                    /* 0x21D6 */
    fj_cfg.speed  = rng(FJ_EE_SPEED, 7, 1, 11);                     /* 0x21F4 */
    fj_cfg.iron   = rng(FJ_EE_IRON, 0, 0, 31);                      /* 0x2212 */
    fj_cfg.contrast = rd8(FJ_EE_CONTRAST);   /* validated by the prompt, 0x2494 */

    fj_cfg_repaired = 0;
    if (!(f >= 35u && f < 1000u) || fj_marker < 0x07E0u) {          /* 0x2230..0x22DA */
        eeprom_write_word((uint16_t *)FJ_EE_FREQ,  fj_cfg.freq);
        eeprom_write_word((uint16_t *)FJ_EE_PULSE, fj_cfg.pulse);
        eeprom_write_byte((uint8_t *)FJ_EE_LIGHT,    fj_cfg.light);
        eeprom_write_byte((uint8_t *)FJ_EE_VOLUME,   fj_cfg.volume);
        eeprom_write_byte((uint8_t *)FJ_EE_SENS,     fj_cfg.sens);
        eeprom_write_byte((uint8_t *)FJ_EE_DELAY,    fj_cfg.delay);
        eeprom_write_byte((uint8_t *)FJ_EE_TONE,     fj_cfg.tone);
        eeprom_write_byte((uint8_t *)FJ_EE_INTEG_S,  fj_cfg.integ_s);
        eeprom_write_byte((uint8_t *)FJ_EE_GROUND,   fj_cfg.ground);
        eeprom_write_byte((uint8_t *)FJ_EE_SPEED,    fj_cfg.speed);
        eeprom_write_byte((uint8_t *)FJ_EE_IRON,     fj_cfg.iron);
        fj_cfg_repaired = 1;
    }
}

/* Sensitivity table, flash 0x004D (20 bytes, lpm at 0x42F0). */
static const uint8_t fj_sens_tab[20] = {
    205, 175, 150, 130, 115, 100, 85, 70, 56, 46, 36, 30, 25, 21, 18, 15, 12, 9, 6, 3
};

/* ---- settings (RAM mirrors) ---- */
static uint8_t  s_delay;      /* 0x0641, edited Delay row */
static uint8_t  s_delay_meas; /* 0x062B, delay measured by the last scan */
static uint8_t  s_integ_m;    /* 0x0656 */
static uint8_t  s_tone;       /* 0x0654 (EEPROM[10]) */
static uint8_t  s_sens;       /* 0x0627 */
static uint8_t  s_light;      /* 0x063E */
static uint8_t  s_volume;     /* 0x063F */
static uint16_t s_freq;       /* r4:r5 */
static uint16_t s_pulse;      /* r8:r9 */

/* The comparison scripts read these state words straight out of SRAM, so the
 * C++ name mangling of the wasm toolchain is undone with assembler labels
 * (a no-op for the normal avr-gcc C build). */
#ifdef __cplusplus
#define FJSYM(n) __asm__(#n)
#else
#define FJSYM(n)
#endif

/* ---- window 0x062C..0x062D ---- */
static uint8_t  s_win0 FJSYM(s_win0);
static uint8_t  s_win1 FJSYM(s_win1);

/* ---- adaptive baseline: s_ring[i] is RAM 0x054D + 2*i (0x054F = s_ring[1]) ---- */
static uint16_t s_thr FJSYM(s_thr);   /* r10:r11 */
static uint16_t s_ring[91] FJSYM(s_ring); /* 0x054F .. 0x05FD, 10 * Integ.W entries */
static uint8_t  s_idx FJSYM(s_idx);   /* 0x062A */
static uint8_t  s_wait;       /* 0x0624 */
static uint16_t s_prev FJSYM(s_prev); /* Y+44: previous window sum */
static uint16_t s_iron FJSYM(s_iron); /* 0x061B */
/* 0x053D and 0x053F are NOT private state in the original: they are the
 * last two words of the per-pulse sample buffer (fj_s), so the frame loop
 * overwrites them every pulse and the boot acquisition leaves them loaded.
 * That leftover is what makes the first search frame run the tone glide
 * 0x2A94 at power-up.  Aliasing them reproduces both effects. */
#define s_sig (fj_s[4])   /* 0x053F */
#define s_mag (fj_s[3])   /* 0x053D */
static uint16_t s_limit;      /* 0x061D */
static uint16_t s_hold;       /* Y+40 */
static uint16_t s_hold2;      /* 0x0619 */
static uint16_t s_blink;      /* Y-0x71 */
static uint8_t  s_status_dirty; /* Y-0x72 */
static uint8_t  s_exit_pending; /* menu-exit (rebalance) status line deferred to the next frame */
static uint8_t  s_y75;        /* Y-0x75, gates the 0x3F06 delay */
static uint8_t  s_y8b;        /* Y-0x8B, cleared at 0x4366 */
static uint8_t  s_view;       /* 0x0626 */
static uint8_t  s_pos_th;     /* r16 */
static uint8_t  s_neg_th;     /* r17 */
static uint16_t s_batt FJSYM(s_batt); /* Y-0x16C, 0.1 V */
static uint16_t s_ref[3][20]; /* Y-relative 20-entry windows, cleared at 0x3464 */

/* ---- reference path, flash 0x3F38..0x415A ---- */
static uint16_t s_rring[3][30]; /* Y-0xB2, Y-0x76, Y+0x3A */
static uint8_t  s_ridx;         /* r21 */
static uint16_t s_refv[3];      /* Y+50, Y+48, Y+46 */

/* ---- signal path, flash 0x2D8A..0x306A ---- */
static uint16_t s_mean[3];      /* Y-0x6A, Y-0x68, Y-0x66 */
static uint8_t  s_histn;        /* Y-0x74 */
static uint8_t  s_hidx;         /* r18 */
static uint8_t  s_ground;       /* 0x0642 */
static uint8_t  s_fe_cnt;       /* Y-0x70 */
static uint8_t  s_y72;          /* Y-0x72 */
static uint16_t s_idraw;        /* 0x0543 */
static uint8_t  s_id;           /* Y-0x6F */
static uint8_t  s_fe;           /* 0x062B before the bar block overwrites it */
static uint8_t  s_fe_label;     /* r19 */
static uint8_t  s_sound;        /* 0x0654, EEPROM[10] */
static uint8_t  s_note_off;     /* 0x0625 */
static uint16_t s_battcnt;      /* 0x0619: low-battery beep counter (0x439A) */
static uint16_t s_warble;       /* Y word at 0x461C: != 300 lets the critical-batt
                                   warble fire once (0x4670 sets 300).  Its reset
                                   path was not observed -- UNVERIFIED. */
uint8_t  fj_y6e;               /* Y+0x16E (read by the asm glide step) */
#define s_y6e fj_y6e
static uint8_t  s_bar FJSYM(s_bar);  /* 0x062B */
static uint8_t  s_blinkcnt;     /* Y+0x173 */
static uint16_t s_mag3[3];      /* Y+0x34 */
static uint8_t  s_m3idx;        /* r20 */
static uint8_t  s_speed;        /* EEPROM[13] -> 0x0657, menu "Speed" */
static uint8_t  s_contrast;     /* EEPROM[8], menu "Contrast" */
static uint8_t  s_integ_s;      /* EEPROM[11], menu "Integ.W" */
int16_t  fj_glide_delta;        /* Y+0, applied once per pulse by the frame loop */
volatile uint8_t fj_sig_u8, fj_sound_u8, fj_vol_u8, fj_fe_label_u8;

/* Test probes only (absent from the original): last window sum and average. */
uint16_t fj_dbg_sum, fj_dbg_avg;
volatile uint8_t fj_dbg_stage;

/* decimal without printf: writes v at p, returns the number of digits */
static uint8_t u2s(char *p, uint16_t v)
{
    char t[5];
    uint8_t n = 0;
    do { t[n++] = (char)('0' + v % 10u); v /= 10u; } while (v);
    for (uint8_t i = 0; i < n; i++) p[i] = t[n - 1 - i];
    return n;
}

static uint16_t adc_read(uint8_t mux)
{
    ADMUX = mux;
    ADCSRA |= 0x40;
    while (ADCSRA & 0x40) { }
    uint16_t v = ADC;
    ADMUX = 0x40;
    return v;
}

/* r17 / r16 from the sensitivity: table 0x004D, routine 0x1FF8. */
static void sens_thresholds(void)
{
    s_neg_th = (s_sens >= 1 && s_sens <= 20) ? fj_sens_tab[s_sens - 1] : 0;
    if (s_sens >= 3 && s_sens <= 20)
        s_pos_th = (uint8_t)(fj_sens_tab[s_sens - 3] - fj_sens_tab[s_sens - 1]);
    else
        s_pos_th = (s_sens == 1) ? 80 : 65;
}

/* 0x062C = trunc(0.625*Delay + 0.5), 0x062D = 0x062C + trunc(0.625*Integ.W + 0.5)
 * (flash 0x0FC0..0x1032; float constants 0x3F200000 = 0.625, 0x3F000000 = 0.5),
 * then the delay-screen epilogue of the original, flash 0x0CBC..0x0D14. */
static void window_setup(uint8_t delay, uint8_t integ_s)
{
    s_win0 = (uint8_t)(0.625f * (float)delay + 0.5f);
    s_win1 = (uint8_t)(s_win0 + (uint8_t)(0.625f * (float)integ_s + 0.5f));
    /* 0x0920: the boot self-test already forced win0 = 102 for this session. */
    if (fj_boot_bad) s_win0 = 102;
    /* 0x0CBC..0x0CD4: A = [0x054B].  In the FULL build 0x054B holds the flash
     * .data constant 0x7A02 (31234), so `A < 30011` is false and the 101 path
     * is dead code (see ITEM9_8E).  It is kept as the constant it is, so the
     * DEMO build's value (0) would take it. */
    if ((uint16_t)0x7A02u < 30011u) s_win0 = 101;
    /* 0x0CDE..0x0D12: B = [0x0549] = the settings marker word.
     *   0x0CE2: if (B >= 0x090E = 2318)                -> 0x0D0E
     *   0x0CEC: if ((uint16_t)(B + 48) < 0x080F = 2063) -> 0x0D0E
     *   0x0CFC: t = 2*B - 0x0F92 (3986) ; if (t >= 645)  -> 0x0D0E
     * 0x0D0E writes 1 to [0x062D], i.e. win1 = 1: the window [win0,win1) is
     * empty, every frame sums 0, thr stays 0 and the detector never reacts. */
    {
        uint16_t b = fj_marker;
        if (b >= 2318u || (uint16_t)(b + 48u) < 2063u ||
            (uint16_t)(2u * b - 3986u) >= 645u)
            s_win1 = 1;
    }
}

/* Detection limit, flash 0x0F4C..0x0FBE (callers 0x27D8 at search init and
 * 0x1D80 at menu exit).  The variable is [0x0657] = Speed (EEPROM[13]), NOT
 * Tone [0x0654]: t = 10 - v is parked in [0x061F]; for 6 <= v < 11 the limit
 * is Frequency * t / 70, otherwise Frequency * (6 - v) / 14 (signed); then
 * limit = max(limit, t) by unsigned compare (0x0F9C..0x0FBE).  Measured on
 * the oracle at 0x2CD4 with the stock EEPROM (Speed 7, Frequency 200):
 * [0x061D] = 8 (probe_step12c.js).  The old clone used Tone (10) here and
 * produced 0, which made the sig gate at 0x2CD4 fire one frame early. */
static void limit_compute(void)
{
    uint8_t v = s_speed;                       /* [0x0657] */
    uint8_t t = (uint8_t)(10u - v);            /* [0x061F] temporary */
    uint16_t lim;
    if (v >= 6 && v < 11)
        lim = (uint16_t)((uint32_t)s_freq * t / 70u);
    else {
        uint8_t mb = (uint8_t)(6u - v);
        int16_t m = (mb & 0x80) ? (int16_t)(mb - 256) : (int16_t)mb;
        lim = (uint16_t)((int32_t)s_freq * m / 14);
    }
    if (lim < t) lim = t;
    s_limit = lim;
}

/* Baseline initial fill, flash 0x2B70..0x2CB6 (runs only while s_thr == 0). */
static void baseline_init(uint16_t avg)
{
    if (!s_ring[1]) {
        for (uint8_t i = 1; i <= 90; i++) s_ring[i] = 0;
        for (uint8_t j = 0; j < 3; j++)
            for (uint8_t i = 0; i < 20; i++) s_ref[j][i] = 0;
    }
    for (uint8_t i = 1; i <= 5; i++)
        if (!s_ring[i]) { s_ring[i] = avg; break; }
    if (s_ring[5]) {
        uint32_t sum = 0;
        for (uint8_t i = 1; i <= 5; i++) sum += s_ring[i];
        s_thr = (uint16_t)(sum / 5u - 1u);
    }
    s_idx = 4;                             /* 0x2CA2 */
}

/* The oracle does every accumulate, word read and 32-bit divide through a
 * call (0x50C4, 0x51DC, 0x5170); keeping them out of line reproduces its
 * per-entry cost and therefore the frame period. */
static __attribute__((noinline)) uint16_t rd16(const uint16_t *p) { return *p; }
static __attribute__((noinline)) uint32_t acc32(uint32_t a, uint16_t v) { return a + v; }
static __attribute__((noinline)) uint16_t div32(uint32_t a, uint8_t b) { return (uint16_t)(a / b); }

/* Baseline update, flash 0x3DE2..0x3F30. */
static void baseline_update(uint16_t avg)
{
    uint8_t added = 0;
    if (s_integ_m && !(s_iron && s_ring[10]) && s_thr) {     /* 0x3DE2..0x3E06 */
        if (avg >= (uint16_t)(s_thr + s_neg_th) && s_wait != 4) {
            s_wait = s_wait < 4 ? (uint8_t)(s_wait + 1) : 4; /* 0x3EE4 */
        } else {
            uint8_t n = s_integ_m > 9 ? 90 : (uint8_t)(s_integ_m * 10);  /* 0x3E26 */
            s_idx = s_idx < n ? (uint8_t)(s_idx + 1) : 1;    /* 0x3E30 */
            s_ring[s_idx] = avg;                             /* 0x3E46 */
            uint32_t sum = 0;
            uint8_t i = 1;
            while (i <= n && s_ring[i]) sum += s_ring[i++];  /* 0x3E68 */
            if (i >= 6) s_thr = (uint16_t)(sum / (uint8_t)(i - 1));  /* 0x3EBA */
            s_wait = 0;                                      /* 0x3EDC */
            added = 1;
        }
    }
    if (!added && !s_y75)                                    /* 0x3F06 / 0x3F26 */
        fj_delay_us((uint16_t)(31u * s_integ_m + 37u));
}

/* Sums of the three sample windows, flash 0x046F/0x0493/0x04B7 (12 words each). */
static void window_sums(uint16_t s[3])
{
    for (uint8_t j = 0; j < 3; j++) {
        s[j] = 0;
        for (uint8_t i = 0; i < 12; i++) s[j] = (uint16_t)(s[j] + rd16(&fj_tbl[18 * j + i]));
    }
}

/* Reference path, flash 0x3F38..0x415A: 30-frame mean of the three window sums.
 * Runs only without a target (iron == 0 and wait == 0); otherwise it pads the
 * frame with the 2125-iteration loop of 0x415C (4 cycles each, 425 us). */
static void reference_update(void)
{
    if (s_iron || s_wait) {
        if (!s_y8b) _delay_loop_2(2125);          /* 0x4168: ldi 0x084D */
        return;
    }
    uint16_t s[3];
    window_sums(s);
    for (uint8_t j = 0; j < 3; j++) s_rring[j][s_ridx] = s[j];
    uint32_t acc[3] = { 0, 0, 0 };
    uint8_t n = 0;
    while (n < 30 && rd16(&s_rring[0][n])) {
        for (uint8_t j = 0; j < 3; j++) acc[j] = acc32(acc[j], rd16(&s_rring[j][n]));
        n++;
    }
    for (uint8_t j = 0; j < 3; j++)
        s_refv[j] = n ? div32(acc[j], n) : 0xFFFF;         /* 0x4102..0x4148 */
    s_ridx = s_ridx < 29 ? (uint8_t)(s_ridx + 1) : 0;      /* 0x414C */
}

/* Signal path, flash 0x2D8A..0x306A: drop of each window against the reference,
 * 20-entry history and the three means (mean of the entries before the first 0). */
static void signal_path(void)
{
    uint16_t s[3];
    window_sums(s);
    uint16_t d[3] = { 0, 0, 0 };
    /* 0x2E48..0x2E7C: all three windows must DROP below their references
     * (s2 vs refv[2] is a drop too -- measured: oracle s2=4824 < refv 6144
     * at 800/7 while the clone required >= and never entered). */
    if (s[0] < s_refv[0] && s[1] < s_refv[1] && s[2] < s_refv[2]) {   /* 0x2E48 */
        d[0] = (uint16_t)(s_refv[0] - s[0]);
        d[1] = (uint16_t)(s_refv[1] - s[1]);
        d[2] = (uint16_t)(s_refv[2] - s[2]);
    }
    if (d[0] == 0 || d[0] >= 1500) return;                            /* 0x2EC2 */
    for (uint8_t j = 0; j < 3; j++) s_ref[j][s_hidx] = d[j];          /* 0x2ED4 */
    s_hidx = s_hidx < 19 ? (uint8_t)(s_hidx + 1) : 0;                 /* 0x2F26 */
    uint32_t acc[3] = { 0, 0, 0 };
    uint8_t n = 0;
    while (n < 20 && rd16(&s_ref[0][n])) {                            /* 0x2F52 */
        for (uint8_t j = 0; j < 3; j++) acc[j] = acc32(acc[j], rd16(&s_ref[j][n]));
        n++;
    }
    s_histn = n;
    for (uint8_t j = 0; j < 3; j++)
        s_mean[j] = n ? div32(acc[j], n) : 0xFFFF;                    /* 0x3002 */
}

/* ID and FE, flash 0x306A..0x344A. Numeric part only for now: the display
 * chain (0x3402..0x3436) is not reproduced yet. */
static void id_fe(void)
{
    if (!s_sig || s_mean[0] < 10 || s_mean[1] < 10 || s_mean[2] < 10) {
        s_fe_cnt = 0;                                              /* 0x344C */
        s_fe_label = 0;
        return;
    }
    s_blink = 0;                                                      /* 0x30A8 */
    if (s_mean[0] >= 1500) return;                                    /* 0x30BE */
    float ratio = (float)s_mean[2] / (float)s_mean[1];                /* 0x30C8 */
    s_idraw = (uint16_t)(100.0f * ratio);                             /* 0x3100 */
    s_id = s_idraw >= 100 ? 99 : (uint8_t)s_idraw;                    /* 0x3120 */
    if (s_histn >= 3 && s_view == 0) {                                /* 0x3140..0x3156 */
        s_y75 = 1;
        if (!s_y8b) {                                               /* 0x3168 */
            s_y8b = 1;
            fj_lcd_goto(0, 0);
            fj_lcd_write("ID:             ", 16);                    /* wire: C80 + 16 chars */
        }
        char b[4];
        uint8_t nb = u2s(b, s_id);
        fj_lcd_goto(3, 0);                                          /* 0x31B2 */
        for (uint8_t k = 0; k < nb; k++) fj_lcd_char((uint8_t)b[k]);
        if (s_id < 10) fj_lcd_char(' ');                            /* 0x31D0: RAM 0x0415 " " */
    }

    float s = logf(((float)s_mean[1] * (float)s_refv[0]) /
                   ((float)s_mean[0] * (float)s_refv[1])) + 0.65f;    /* 0x31D8 */
    float x = s - logf(ratio) * 0.769f;                               /* 0x3258 */
    x = x - (float)s_ground * 0.03f;                                  /* 0x3288 */
    uint8_t neg = signbit(x) != 0;                                    /* 0x32B8 */
    if (neg) x = s_ground ? -x : 0.0f;                                /* 0x32C4 */

    uint8_t iron = s_ground && neg && s_id >= 25 && s_id < 74;        /* 0x32F2 */
    if (iron) s_fe_cnt = s_fe_cnt < 4 ? (uint8_t)(s_fe_cnt + 1) : 4;   /* 0x3318 */
    else      s_fe_cnt = s_fe_cnt >= 2 ? (uint8_t)(s_fe_cnt - 2) : 0;
    uint8_t label_fe = s_histn >= 3 && s_fe_cnt >= 3;                 /* 0x335A */

    uint16_t v = (uint16_t)(x * 100.0f);                              /* 0x3392 */
    uint8_t fe = v < 100 ? (uint8_t)v : 99;                           /* 0x33B2 */
    if (!s_ground) fe = (uint8_t)(99 - fe);                           /* 0x33EA */
    s_fe = fe;
    s_fe_label = label_fe ? 1 : 0;

    if (s_histn >= 3 && s_view == 0) {                                /* 0x3386 */
        fj_lcd_char(' ');
        if (s_ground) {                                             /* [0x0642] */
            fj_lcd_write(label_fe ? "    FE:" : "NON-FE:", 7);      /* 0x33DA/0x33E0 */
        } else {
            fj_lcd_write(" FERRO:", 7);                             /* 0x33FA */
        }
        fj_lcd_char(s_ground ? (neg ? '-' : '+') : ' ');            /* Y+19 sign char */
        char b[4];
        uint8_t nb = u2s(b, fe);
        for (uint8_t k = 0; k < nb; k++) fj_lcd_char((uint8_t)b[k]);
        if (fe < 10) fj_lcd_char(' ');                              /* 0x3442: RAM 0x042F " " */
    }
}

static void idle_line(uint16_t avg);

/* The tone glide (flash 0x2A94..0x2ABC) lives in the frame loop in fj_hw.c so
 * that it costs the original's 317 cycles; fj_hw.c is where fj_phase, the glide
 * delta and fj_y6e are read. */

/* Audio, flash 0x3564..0x37C0. The mute path is 0x37AE. */
static void audio(void)
{
    if (!s_sig || s_fe_label || s_volume == 0 || s_batt < 145) {   /* 0x3564 */
        TCCR2A = 0;
        TCCR2B = 0;
        s_y6e = 0;
        return;
    }
    uint8_t tone = s_sound;                                        /* 0x3592 */
    if (tone >= 9) {
        TCCR2A = 0x42;                                             /* 0x359C */
        TCCR2B = 5;
        if (tone == 9 || tone == 10) {
            s_bar = (uint8_t)(logf((float)(s_mag / 3)) * 21.0f);    /* 0x35B0 */
            if (tone == 10) s_bar = s_bar < 191 ? (uint8_t)(255 - s_bar) : 64;
            else            s_bar = s_bar < 191 ? (uint8_t)(s_bar - 192) : 255;
        } else if (tone == 11) {                                    /* 0x3620 */
            OCR2A = s_id ? (uint8_t)(2 * s_id - 199) : 57;
        } else if (tone == 12) {                                    /* 0x363A */
            OCR2A = s_id ? (uint8_t)(255 - 2 * s_id) : 255;
        }
        if (tone == 9 || tone == 10) {                              /* 0x365C */
            /* 0x3668..0x36B6: with the glide-done word nonzero the frame
             * loop is chasing the new tone: delta = [0x062B] - OCR2A and
             * [0x062B] is stepped by delta/14 (truncating 16x16/14).  When it
             * is zero the delta word is cleared.  The per-pulse glide in
             * fj_hw.c adds delta*(phase+1)/14 to [0x0537]; [0x0537] and
             * [0x062B] are different words (measured by probe_step13.js:
             * the oracle holds OCR2A at 167 during the glide, so the delta
             * recomputed each signal frame is 0 there). */
            if (s_y6e) {
                int16_t d = (int16_t)((int16_t)s_bar - (int16_t)OCR2A);
                fj_glide_delta = d;                                 /* Y+0 for the frame loop */
                s_bar = (uint8_t)(OCR2A + d / 14);
            } else {
                fj_glide_delta = 0;
            }
            OCR2A = s_bar;
            s_y6e = s_bar;
        }
        return;
    }
    uint16_t v = (uint16_t)(s_mag - s_neg_th);                      /* 0x36BA */
    if (v < 150) v = (uint16_t)(v / 10);
    else v = 15;
    s_bar = (uint8_t)(v + s_note_off);
    OCR2A = s_bar < 45 ? s_bar : 45;                                /* 0x36EC */
    TCCR2A = 0x83;                                                  /* 0x36FC */
    switch (tone) {                                                 /* 0x3702 */
    case 8: TCCR2B = s_mag >= 0x05DD ? 6 : (s_mag >= 0x97 ? 5 : 4); break;
    case 1: TCCR2B = 4; break;
    case 2: TCCR2B = 5; break;
    case 3: TCCR2B = 6; break;
    case 4: TCCR2B = TCCR2B == 4 ? 5 : 4; break;
    case 5: TCCR2B = TCCR2B == 5 ? 6 : 5; break;
    case 6: TCCR2B = TCCR2B == 4 ? 6 : 4; break;
    case 7: TCCR2B = TCCR2B == 4 ? 5 : (TCCR2B == 5 ? 6 : 4); break;
    default: break;
    }
}

/* Bar and signal number, flash 0x37C0..0x3A16. */
static void bar_block(uint16_t avg)
{
    if (s_batt < 145) return;                                       /* 0x37CA */
    if (!s_sig) { idle_line(avg); return; }                         /* 0x37E0 */
    if (s_volume || s_light) {                                      /* 0x37EE */
        if (s_fe_label) {
            OCR0A = (uint8_t)(s_light * 14 - 142);                  /* 0x3840 */
        } else {
            uint16_t div = (uint16_t)(s_freq / 150);                 /* 0x3812 */
            if (++s_blinkcnt >= div) {                                 /* 0x3804 */
                OCR0A = OCR0A == 127 ? 169 : 127;                    /* 0x3826 */
                s_blinkcnt = 0;
            }
        }
    }
    fj_lcd_goto(0, 1);                                               /* 0x37C0 */
    uint16_t v = (uint16_t)((uint16_t)(s_mag - s_neg_th) >> 1) + 3;  /* 0x384E */
    s_bar = (uint8_t)logf((float)v);
    uint8_t i = 1;
    while (s_bar >= i && i < 8) {                                    /* 0x3886 */
        fj_lcd_char(i);
        i++;
    }
    if (s_bar >= 8) fj_lcd_char(0xFF);                               /* 0x38B4 */
    for (uint8_t k = (uint8_t)(9 - i); k; k--) fj_lcd_char(' ');      /* 0x38C8 */
    s_mag = (uint16_t)(s_mag / 3);                                   /* 0x38E0 */
    if (s_mag > 999) s_mag = 999;                                    /* 0x38F8 */
    s_mag3[s_m3idx] = s_mag;                                         /* 0x3914 */
    s_mag = 0;
    uint8_t n = 0;
    while (n < 3 && s_mag3[n]) {                                     /* 0x393A */
        s_mag = (uint16_t)(s_mag + s_mag3[n]);
        n++;
    }
    if (n) s_mag = (uint16_t)(s_mag / n);                            /* 0x3988 */
    char b[8];
    uint8_t nb = u2s(b, s_mag);                    /* u2s leaves no NUL: use its length */
    fj_lcd_goto(8, 1);                                               /* 0x39CA */
    for (uint8_t k = 0; k < nb; k++) fj_lcd_char((uint8_t)b[k]);
    if (s_mag < 10) { fj_lcd_char(' '); fj_lcd_char(' '); }           /* 0x39E8 */
    else if (s_mag < 100) fj_lcd_char(' ');                          /* 0x39FE */
    s_m3idx = s_m3idx < 2 ? (uint8_t)(s_m3idx + 1) : 0;              /* 0x3A06 */
}

/* 0x4D34: millisecond delay (0x1388 x 4 cycles at 20 MHz). */
static void fj_delay_ms(uint16_t ms) { while (ms--) _delay_ms(1); }

/* Redraw the status line, flash 0x78E (same text as the boot screen). */
static void status_line(void)
{
    char l[16];
    fj_status(l, s_view, s_sens, (int8_t)s_delay, s_freq, s_pulse);
    fj_lcd_goto(0, 0);
    for (uint8_t i = 0; i < 16; i++) fj_lcd_char((uint8_t)l[i]);
}
/* ---- main-screen keys ----
 * OK = PB5, DOWN = PC2, RIGHT = PC3, UP = PC4, LEFT = PC5 (active low).
 * Original order: UP 0x3BB6, sensitivity 0x4170, OK/DOWN 0x4450,
 * battery 0x44C4, counter 0x4686. */
#define K_OK    ((PINB & 0x20) == 0)
#define K_DOWN  ((PINC & 0x04) == 0)
#define K_RIGHT ((PINC & 0x08) == 0)
#define K_UP    ((PINC & 0x10) == 0)
#define K_LEFT  ((PINC & 0x20) == 0)

static void status_line(void);
static void menu(void);

/* UP key 0x3BB6..0x3C0C and the view screens 0x3C0E..0x3DE2. */
static void up_key(uint16_t avg)
{
    if (!K_UP) return;
    TCCR2A = 0;
    TCCR2B = 0;
    s_view = s_view < 2 ? (uint8_t)(s_view + 1) : 0;
    status_line();
    s_hold = 0;
    s_y72 = 0;
    s_y75 = 0;
    fj_delay_ms(180);
    if (s_view == 1) {
        char b[8];
        uint8_t n = u2s(b, avg);
        fj_lcd_goto(2, 0);
        for (uint8_t i = 0; i < n; i++) fj_lcd_char((uint8_t)b[i]);
        for (uint8_t i = n; i < 5; i++) fj_lcd_char(' ');
    } else if (s_view == 2) {
        for (uint8_t j = 0; j < 3; j++) {
            char b[8];
            uint16_t v = (uint16_t)((uint16_t)(s_refv[j] - s_mean[j]) / 13);
            uint8_t n = u2s(b, v);
            fj_lcd_goto((uint8_t)(2 + 5 * j), 0);
            for (uint8_t i = 0; i < n; i++) fj_lcd_char((uint8_t)b[i]);
            for (uint8_t i = n; i < 3; i++) fj_lcd_char(' ');
        }
    }
}
/* LEFT/RIGHT sensitivity, flash 0x4170..0x42C8. */
static void sens_key(void)
{
    if (!K_RIGHT && !K_LEFT) return;
    uint8_t first = K_RIGHT ? 1 : 2;
    s_view = 0;
    if (s_volume) {
        TCCR2A = 0;
        TCCR2B = 0;
    } else if (s_light) {
        OCR0A = (uint8_t)(s_light * 14 - 142);
    }
    fj_lcd_clear();                                       /* 0x47AC */
    {
        char l[16];
        memset(l, ' ', 16);
        memcpy(l, "  Sensitivity:", 14);                   /* flash 0x04D1 */
        fj_lcd_line(0, l);
    }
    fj_delay_ms(25);
    for (uint8_t i = 0; i < 9; i++) {
        if ((K_RIGHT || first == 1) && s_sens < 20) { s_sens++; i = 1; }
        if ((K_LEFT || first == 2) && s_sens >= 2)  { s_sens--; i = 1; }
        first = 0;
        {
            char b[8];
            uint8_t n = u2s(b, s_sens);
            fj_lcd_goto(7, 1);                            /* 0x429E */
            for (uint8_t k = 0; k < n; k++) fj_lcd_char((uint8_t)b[k]);
        }
        fj_delay_ms(175);
    }
    if (s_sens != eeprom_read_byte((const uint8_t *)FJ_EE_SENS))
        eeprom_update_byte((uint8_t *)FJ_EE_SENS, s_sens);
    sens_thresholds();
    status_line();
}

/* DOWN re-balance, flash 0x858 (called from 0x447A). */
static void rebalance(void)
{
    TCCR2A = 0;
    TCCR2B = 0;
    s_view = 0;
    fj_boot_acquire();
    {
        uint8_t echo = fj_echo(fj_btbl);
        if (echo) {
            fj_echo_idx = echo;
            /* The measured delay is RAM 0x062B, NOT the edited Delay row (that
             * one is 0x0641 and keeps its value: the oracle's status line still
             * shows D22 after a re-balance of a +22 setting, measured with
             * probe_menuexit.js).  The measured value is only used for the
             * " Delay: " screen and the window, so it lives here. */
            s_delay_meas = fj_delay(echo);
            s_thr = 0;
            for (uint8_t i = 0; i < 91; i++) s_ring[i] = 0;
            s_idx = 0;
            s_wait = 0;
            s_iron = 0;
        }
    }
    status_line();
}

/* OK / DOWN block, flash 0x4450..0x44C2. */
static void ok_down(void)
{
    if (K_OK) {
        s_battcnt = 0;                                       /* 0x446E */
        menu();
        s_status_dirty = 1;
        s_blink = 0;
        s_y72 = 0;
        s_hold = 0;
        s_y75 = 0;
        s_hold2 = 0;
        s_blink = 0;
    }
    if (K_DOWN) {
        s_battcnt = 0;                                       /* 0x4494 */
        rebalance();
        s_hold = 0;
        s_y72 = 0;
        s_y75 = 0;
        s_hold2 = 0;
        s_blink = 0;
    }
}
/* Settings menu, flash 0x1034. Texts and limits come from the item-8 work
 * (claud/c/fj_menu.h). Password stays OFF (owner exception), About "<!>".
 * UNVERIFIED against the oracle: layout, key repeat and save order. */
enum { M_FREQ, M_PULSE, M_DELAY, M_INTEG, M_GROUND, M_SPEED, M_IRON,
       M_LIGHT, M_CONTRAST, M_VOLUME, M_TONE, M_PASSWORD, M_ABOUT, M_N };
static const char *const m_name[M_N] = {
    "Frequency", "Pulse Width", "Delay", "Integ.W", "Ground", "Speed",
    "Iron Reject", "BackLight", "Contrast", "Volume", "Tone", "Password", "About"
};
static uint16_t m_get(uint8_t i)
{
    switch (i) {
    case M_FREQ: return s_freq;
    case M_PULSE: return s_pulse;
    case M_DELAY: return s_delay;
    case M_INTEG: return s_integ_s;
    case M_GROUND: return s_integ_m;      /* EEPROM[12] -> 0x0656 */
    case M_SPEED: return s_speed;         /* EEPROM[13] -> 0x0657 */
    case M_IRON: return s_ground;         /* EEPROM[14] -> 0x0642 */
    case M_LIGHT: return s_light;
    case M_CONTRAST: return s_contrast;
    case M_VOLUME: return s_volume;
    case M_TONE: return s_tone;
    default: return 0;
    }
}
static void m_set(uint8_t i, int v)
{
    if (v < 0) v = 0;
    switch (i) {
    case M_FREQ:
        s_freq = (uint16_t)v;
        fj_period_us = (uint16_t)((1000000UL + s_freq / 2) / s_freq);
        break;
    case M_PULSE: s_pulse = (uint16_t)v; fj_pulse_us = s_pulse; break;
    case M_DELAY: s_delay = (uint8_t)v; break;
    case M_INTEG:
        /* The original only stores the new value here; the window 0x062C/0x062D
         * is recomputed by the balance routine (0x0FC0), not by the menu. */
        s_integ_s = (uint8_t)v;
        break;
    case M_GROUND: s_integ_m = (uint8_t)v; break;
    case M_SPEED: s_speed = (uint8_t)v; break;
    case M_IRON: s_ground = (uint8_t)v; break;
    /* 0x17A2..0x17BA: OCR0A = (light >= 1) ? light * 14 - 142 : 0 */
    case M_LIGHT: s_light = (uint8_t)v;
        OCR0A = v >= 1 ? (uint8_t)(v * 14 - 142) : 0; break;
    case M_CONTRAST: s_contrast = (uint8_t)v; OCR0B = (uint8_t)(v * 2); break;
    case M_VOLUME: s_volume = (uint8_t)v; break;
    case M_TONE: s_tone = (uint8_t)v; s_sound = (uint8_t)v; break;
    default: break;
    }
}
/* One value step of the selected row, flash 0x142C..0x1930.  Every handler
 * adds the step, then either wraps (Frequency, Pulse, Ground) or simply returns
 * too early to keep the old value (all other rows).  The limits are read off the
 * listing, not guessed:
 *   0 Frequency  +-1, <35 -> 999, >999 -> 35            (0x1434..0x1456)
 *   1 Pulse      +-5, <100 -> 500, >500 -> 100          (0x149E..0x14CC)
 *   2 Delay      +-2, keep only 0 <= v < 99 && 110 - v >= Integ.W   (0x1508)
 *   3 Integ.W    +-2, keep only 10 <= v < 99 && 110 - Delay >= v    (0x158C)
 *   4 Ground     +-1, <0 -> 10, >=11 -> 0 (wraps 0..10)  (0x1606..0x1628)
 *   5 Speed      +-1, only 1..10, else unchanged        (0x168A..0x16AA)
 *   6 Iron       +-1, only 0..30, else unchanged        (0x16FE..0x171C)
 *   7 BackLight  +-1, only 0..10, else unchanged; OCR0A (0x1780..0x17BA)
 *   8 Contrast   +-1, only 0..50, else unchanged; OCR0B = 2*v (0x181A..0x1842)
 *   9 Volume     +-1, only 0..10, else unchanged        (0x1886..0x18A4)
 *  10 Tone       +-1, only 1..12, else unchanged        (0x1906..0x1924)
 */
static void m_step(uint8_t item, int d)
{
    int v = (int)m_get(item), n = v;
    switch (item) {
    case M_FREQ:
        n = v + d;
        if (n < 35) n = 999; else if (n > 999) n = 35;
        break;
    case M_PULSE:
        n = v + 5 * d;
        if (n < 100) n = 500; else if (n > 500) n = 100;
        break;
    case M_DELAY:
        n = v + 2 * d;
        if (n < 0 || n >= 99 || !(110 - n >= (int)s_integ_s)) return;
        break;
    case M_INTEG:
        n = v + 2 * d;
        if (n < 10 || n >= 99 || !(110 - (int)s_delay >= n)) return;
        break;
    case M_GROUND:
        n = v + d;
        if (n < 0) n = 10; else if (n > 10) n = 0;
        break;
    case M_SPEED: n = v + d; if (n < 1 || n > 10) return; break;
    case M_IRON: n = v + d; if (n < 0 || n > 30) return; break;
    case M_LIGHT: n = v + d; if (n < 0 || n > 10) return; break;
    case M_CONTRAST: n = v + d; if (n < 0 || n > 50) return; break;
    case M_VOLUME: n = v + d; if (n < 0 || n > 10) return; break;
    case M_TONE: n = v + d; if (n < 1 || n > 12) return; break;
    default: return;
    }
    m_set(item, n);
}
/* Menu loop period while a key is held.  The original ends every row handler with
 * rjmp 0x1BFE, which plays the key beep; the beep length selects the tone of the
 * row (0x1C24..0x1C52: idx 0 -> 10, idx 1 -> 100, everything else -> 165) and the
 * row move uses 225.  Measured on the oracle by holding the key 1 s and counting
 * value steps (probe_repeat.js):
 *   Frequency 14 ms, Pulse 111 ms, other rows 167 ms, DOWN/UP 225 ms.
 * Idle iterations run at 166.7 ms, so a press shorter than that can be missed by
 * the original and by the clone in exactly the same way.  Verified with a 1 s key
 * hold on both images (probe_repeat.js): Frequency 72 steps, Pulse 45, the rest 6
 * per second, and 9 row moves for a DOWN hold (probe_hold.js). */
static const uint8_t m_period[M_N] = {
    13, 100, 167, 167, 167, 167, 167, 167, 167, 167, 167, 167, 167
};
enum { M_ROW_MS = 225, M_IDLE_MS = 167, M_DRAW_MS = 4, M_POST_MS = 303, M_HP_MS = 1505 };

/* " High Power !" guard, flash 0x1C76..0x1CE6.  Runs when OK is held in the
 * menu, before anything is written back:
 *   1c76 r30:r31 = pulse -> __floatsisf -> logf (0x4E42, 0x4BE0)
 *   1c88 r25:r24:r27:r26 = 0x3FB50481 (= 1.4142f) -> mul
 *   1c9c r30:r31 = freq -> __floatsisf -> logf
 *   1cb6 add (0x4EB6)
 *   1cbe r30:r31 = 0, r22:r23 = 0x4168 (= 14.5f in the high word) -> 0x507C
 *   1cca breq 0x1CCE  (x == 14.5 -> accept)
 *   1ccc brcc 0x1CD0  (x >  14.5 -> refuse)
 *   1cce rjmp 0x1CE8  (accept: EEPROM write-back)
 * Refuse path 0x1CD0..0x1CE6: clear LCD (0x47AC), print the string at flash
 * 0x0446 = "  High Power !" (0x4832), delay 0x05DC = 1500 units (0x4D34),
 * r16 = 1, rjmp 0x127A (menu top: redraw, no EEPROM cell touched).
 * The unit of 0x4D34 measured 1.0033 ms on the oracle, hence 1505 ms. */
static uint8_t m_hp_refuse(void)
{
    float x = 1.4142f * logf((float)s_pulse) + logf((float)s_freq);
    return (uint8_t)(x > 14.5f);
}

static void m_line(uint8_t item, uint8_t cur, char l[16])
{
    uint16_t v = m_get(item);
    uint8_t n = 0;
    memset(l, ' ', 16);
    while (m_name[item][n] && n < 12) { l[1 + n] = m_name[item][n]; n++; }
    if (item == M_PASSWORD) {
        memcpy(l + 13, "OFF", 3);
    } else if (item == M_ABOUT) {
        memcpy(l + 13, "<!>", 3);
    } else if ((item == M_GROUND || item == M_IRON || item == M_LIGHT ||
                item == M_VOLUME) && v == 0) {
        memcpy(l + 13, "OFF", 3);
    } else {
        char b[8];
        uint8_t k = u2s(b, v);
        uint8_t p = (uint8_t)(item == M_DELAY ? 14 : 13);
        if (item == M_DELAY) l[13] = '+';
        for (uint8_t i = 0; i < k && p < 16; i++) l[p++] = b[i];
    }
    if (item == cur) l[0] = 0;
}
/* Exit screen of the settings menu, flash 0x1F02..0x1F16 and 0x1F18..0x1F3E.
 * Both branches end in the same two calls — 0xF10(0, 0x44) and then either
 * 0x858 (settings that need a re-balance) or 0x78E (the plain status line) —
 * and 0xF10 is the same " Delay: " screen the boot path draws with the measured
 * delay and the edited offset on line 1 (format 0x02F3).  The unchanged branch
 * puts a 200-unit wait and a clear in front of it (0x1F22..0x1F2E).
 * Measured on the oracle with probe_menuexit.js (row 2, +2): title at +80 ms,
 * " 11 (+22) " at +150 ms, screen cleared at +805 ms. */
static void m_delay_screen(void)
{
    char l[16];
    fj_lcd_clear();                                      /* 0x47AC inside 0xF10 */
    memset(l, ' ', 16);
    fj_put(l, 0, "     Delay:");                         /* 0xF10 */
    fj_lcd_line(0, l);
    fj_boot_acquire();                                   /* 0x858 acquisition */
    uint8_t echo = fj_echo(fj_btbl);
    memset(l, ' ', 16);
    if (echo) {
        fj_echo_idx = echo;
        fj_delay_line(l, fj_delay(echo), (int8_t)s_delay);
    } else {
        fj_put(l, 0, "  Coil Error !");
    }
    fj_lcd_line(1, l);
    fj_delay_ms(650);
    fj_lcd_clear();                                      /* measured at +805 ms */
    /* 0x858 continues with the re-balance state of the DOWN key path: the
     * window is thrown away so the search re-enters "Balancing" (measured:
     * the oracle redraws "Balancing" at +875 ms and the idle line at +1225 ms). */
    TCCR2A = 0;
    TCCR2B = 0;
    if (echo) {
        s_thr = 0;
        for (uint8_t i = 0; i < 91; i++) s_ring[i] = 0;
        s_idx = 0;
        s_wait = 0;
        s_iron = 0;
    }
    /* The oracle's status line lands together with the first "Balancing"
     * redraw one frame after the clear (+805 -> +875 ms on
     * probe_menuexit.js): 0x858 returns into the frame loop and 0x78E is
     * printed inside that frame, before the 0x2CB6 Balancing write.  The
     * clone used to print it here after a 70 ms wait, putting the status
     * one frame ahead of Balancing (870 vs 940 ms, same probe). */
    s_exit_pending = 1;
}

/* About animation (RIGHT on the About row).  Measured wire timeline on the
 * oracle (probe_about4.js bursts): title screen, clear + "Designed By:",
 * a 16-step right-to-left scroll of "Hamid ( IRAN ) " at ~111 ms/step, then
 * "IRAN" blinks (500 ms on / 200 ms off, 3 cycles), 1500 ms, back to the menu.
 * Keys during the animation have no effect (blocking delays, no sampling). */
static void about_anim(void)
{
    static const char who[] = "Hamid ( IRAN ) ";
    fj_lcd_clear();
    fj_lcd_goto(0, 0);
    fj_lcd_write(" METALLDETECTOR0", 16);
    fj_lcd_goto(0, 1);
    fj_lcd_write("   FULL v3.35   ", 16);
    fj_delay_ms(2000);
    fj_lcd_clear();
    fj_lcd_goto(0, 0);
    fj_lcd_write("  Designed By:  ", 16);
    fj_delay_ms(300);
    for (uint8_t k = 0; k <= 15; k++) {
        fj_lcd_goto(0, 1);
        fj_lcd_write("                ", 16);
        if (k) {
            fj_lcd_goto((uint8_t)(16 - k), 1);
            fj_lcd_write(who, k);
        }
        fj_delay_ms(111);
    }
    for (uint8_t b = 0; b < 3; b++) {
        fj_lcd_goto(9, 1);
        fj_lcd_write("IRAN", 4);
        fj_delay_ms(500);
        fj_lcd_goto(9, 1);
        fj_lcd_write("    ", 4);
        fj_delay_ms(200);
    }
    fj_lcd_goto(9, 1);
    fj_lcd_write("IRAN", 4);
    fj_delay_ms(1500);
}

static void menu(void)
{
    /* 0x1200..0x120C: menu entry reloads CGRAM glyph 0 with the diamond at
     * flash 0x04 (the cursor shown at the start of the selected row). */
    fj_lcd_glyph(0, fj_glyphs);
    uint8_t cur = 0, top = 0;
    char l0[16], l1[16];
    uint8_t prev_h = 0;      /* r18: RIGHT/LEFT was held at the previous pass */
    /* r16 is 1 on menu entry (measured: the first wait is 300 units, the
     * following idle waits 165 -- probe_menuphase2.js pcWatch 0x1BFE->0x1C72),
     * and the High Power redraw sets it again (0x1CE4). */
    uint8_t post = 1;
    /* Two visible rows and a scroll flag 0x0623: the selected row sits on line 1
     * after a DOWN (0x127E: scroll = 1) and on line 0 after an UP (0x12A2: 0).
     * The original only redraws when a key did something — 0 LCD characters are
     * written during 2 s in an idle menu (probe_idlerate.js) — and the idle wait
     * is 166.7 ms, which is why a press shorter than that can be missed. */
    m_line(0, cur, l0);
    m_line(1, cur, l1);
    fj_lcd_line(0, l0);
    fj_lcd_line(1, l1);
    for (;;) {
        /* 0x1BFE..0x1C54: the original WAITS first and only then samples OK
         * (0x1C72) and r18 (0x1C6E), so a press shorter than the wait is missed
         * by both images in exactly the same way.  The wait is 225 units for a
         * row move (0x1C20), 10 / 100 / 165 for a held RIGHT/LEFT when r18 (the
         * key state sampled at the END of the previous wait) is also set
         * (0x1C36 / 0x1C4C / 0x1C50), 165 when idle, and 300 in the pass right
         * after the " High Power !" redraw (0x1C12, r16 != 0). */
        uint8_t hnow = (uint8_t)((K_LEFT || K_RIGHT) ? 1 : 0);
        if (!K_DOWN && !K_UP && !hnow) {                 /* idle: no redraw */
            fj_delay_ms(post ? M_POST_MS : M_IDLE_MS);
        } else {
            uint8_t it;
            if (K_DOWN) {                                /* PINC2, 0x127E */
                cur = (uint8_t)(cur < M_N - 1 ? cur + 1 : 0);
                top = cur ? (uint8_t)(cur - 1) : 0;
                it = M_ROW_MS;
            } else if (K_UP) {                           /* PINC4, 0x12A2 */
                if (!cur) { cur = (uint8_t)(M_N - 1); top = (uint8_t)(cur - 1); }
                else { cur--; top = cur; }
                it = M_ROW_MS;
            } else {                                     /* PINC3 / PINC5 -> r17 */
                /* 0x1ACA..0x1BFC: RIGHT on About runs the animation, which
                 * ends by jumping straight to the redraw at 0x127A with
                 * r16 = 1.  A still-held RIGHT therefore re-enters the
                 * animation with no intervening wait (measured on the
                 * oracle: the title burst follows the menu redraw by
                 * <20 ms), while a released RIGHT waits the 300-unit
                 * post pass.  Hence no edge gate here: the clone's prev_h
                 * is sampled after the idle wait, so gating on it would
                 * never fire for a press that began during that wait. */
                uint8_t about = 0;
                if (cur == M_ABOUT && K_RIGHT) {
                    about_anim();
                    about = 1;
                    it = 0;
                } else {
                    m_step(cur, K_RIGHT ? 1 : -1);
                    it = prev_h ? m_period[cur] : M_IDLE_MS;
                }
                if (about) {
                    m_line(top, cur, l0);
                    m_line((uint8_t)(top + 1), cur, l1);
                    fj_lcd_line(0, l0);
                    fj_lcd_line(1, l1);
                    post = 1;                            /* 0x1BFA: r16 = 1 */
                    continue;                            /* 0x1BFC -> 0x127A */
                }
            }
            m_line(top, cur, l0);
            m_line((uint8_t)(top + 1), cur, l1);
            fj_lcd_line(0, l0);
            fj_lcd_line(1, l1);
            fj_delay_ms((uint8_t)((post ? M_POST_MS : it) - M_DRAW_MS));  /* 0x1C10: first pass waits 300 */
        }
        prev_h = (uint8_t)((K_LEFT || K_RIGHT) ? 1 : 0);  /* 0x1C6E: r18 */
        post = 0;                                        /* 0x1C70: r16 = 0 */
        if (!K_OK) continue;                             /* 0x1C72 */
        if (m_hp_refuse()) {                             /* 0x1CD0..0x1CE6 */
            fj_lcd_clear();                              /* 0x47AC */
            fj_lcd_line(0, "  High Power !  ");          /* flash 0x0446 */
            fj_lcd_line(1, "                ");
            fj_delay_ms(M_HP_MS);                        /* 1500 units = 1505 ms */
            post = 1;                                    /* 0x1CE4: r16 = 1 */
            m_line(top, cur, l0);                        /* 0x127A: redraw, no */
            m_line((uint8_t)(top + 1), cur, l1);         /* EEPROM cell touched */
            fj_lcd_line(0, l0);
            fj_lcd_line(1, l1);
            continue;
        }
        break;                                           /* 0x1CCE -> accept */
    }
    /* Flash 0x1E10..0x1E50: the four cells that force a re-balance are compared
     * BEFORE they are written, so the flag has to be taken here. */
    uint8_t reb = (uint8_t)((eeprom_read_word((const uint16_t *)FJ_EE_FREQ) != s_freq) ||
                            (eeprom_read_word((const uint16_t *)FJ_EE_PULSE) != s_pulse) ||
                            (eeprom_read_byte((const uint8_t *)FJ_EE_DELAY) != s_delay) ||
                            (eeprom_read_byte((const uint8_t *)FJ_EE_INTEG_S) != s_integ_s));
    /* Write-back order of the original, flash 0x1CFE..0x1F0A (each cell is
     * written only when it differs, i.e. eeprom_update_*): light 6, contrast 8,
     * volume 7, tone 10, speed 13, iron 14, ground 12, delay 9, integ 11,
     * freq 0 (word), pulse 2 (word); sensitivity 15 is stored by its own row
     * handler at 0x42E2. */
    eeprom_update_byte((uint8_t *)FJ_EE_LIGHT, s_light);
    eeprom_update_byte((uint8_t *)FJ_EE_CONTRAST, s_contrast);
    eeprom_update_byte((uint8_t *)FJ_EE_VOLUME, s_volume);
    if (s_volume) s_note_off = (uint8_t)((s_volume - 1) * 5);   /* 0x1D36..0x1D42 */
    eeprom_update_byte((uint8_t *)FJ_EE_TONE, s_tone);
    /* 0x1D64..0x1D80: recompute the detection limit when Frequency or Speed
     * differs from EEPROM (freq word is still the old one at this point). */
    if (eeprom_read_word((const uint16_t *)FJ_EE_FREQ) != s_freq ||
        eeprom_read_byte((const uint8_t *)FJ_EE_SPEED) != s_speed)
        limit_compute();
    eeprom_update_byte((uint8_t *)FJ_EE_SPEED, s_speed);
    eeprom_update_byte((uint8_t *)FJ_EE_IRON, s_ground);
    /* 0x1DB6..0x1E0C: a Ground change (EEPROM[12] vs [0x0656]) writes the
     * cell and then wipes the baseline ring from entry 6, leaving
     * s_idx ([0x062A]) = 5 and s_wait ([0x0624]) = 0 -- measured with
     * probe_ringdump.js: oracle ring[6..10]=0, idx=5 at exit; unchanged
     * Ground leaves ring and idx untouched.  Entries 91..100 of the
     * original loop fall outside the clone's ring array and are not
     * observable in this layout (baseline_update uses at most 90). */
    {
        uint8_t ground_changed = (uint8_t)(eeprom_read_byte((const uint8_t *)FJ_EE_GROUND) != s_integ_m);
        eeprom_update_byte((uint8_t *)FJ_EE_GROUND, s_integ_m);
        if (ground_changed) {
            for (uint8_t i = 6; i < 91; i++) s_ring[i] = 0;
            s_idx = 5;
            s_wait = 0;
        }
    }
    eeprom_update_byte((uint8_t *)FJ_EE_DELAY, s_delay);
    eeprom_update_byte((uint8_t *)FJ_EE_INTEG_S, s_integ_s);
    eeprom_update_word((uint16_t *)FJ_EE_FREQ, s_freq);
    eeprom_update_word((uint16_t *)FJ_EE_PULSE, s_pulse);
    /* Exit screens.  There is no wait for the OK release in the original: the
     * OK sample at 0x1C72 is the only consumer and the screens start while the
     * key may still be down. */
    if (reb) {
        /* 0x1F02..0x1F12: 0xF10(0, 0x44) reloads CGRAM glyph 0 with the boot
         * pattern (measured 1.38 ms, probe_0xf10.js), then 0x858 draws the
         * delay screen. */
        fj_lcd_glyph(0, fj_glyphs + 64);
        m_delay_screen();
    } else {
        /* 0x1F18..0x1F3E: 200-unit wait, clear, 0xF10(0, 0x44) glyph reload
         * (1.38 ms measured; the old 70 ms placeholder was the surrounding
         * clear+status cost, not the call), then the status line only. */
        fj_delay_ms(200);
        fj_lcd_clear();
        fj_lcd_glyph(0, fj_glyphs + 64);
        status_line();                                   /* 0x78E */
    }
}

/* No-target path, flash 0x3464..0x3562. */
static void no_target(void)
{
    for (uint8_t j = 0; j < 3; j++)
        for (uint8_t i = 0; i < 20; i++) s_ref[j][i] = 0;
    s_hold2 = 0;
    if (s_status_dirty && s_view == 0) {
        s_blink++;
        if (s_blink > (uint16_t)(s_freq / 7)) {              /* 0x353A */
            s_blink = 0;
            s_status_dirty = 0;
            char l[16];
            fj_status(l, 0, s_sens, (int8_t)s_delay, s_freq, s_pulse);
            fj_lcd_goto(0, 0);
            for (uint8_t i = 0; i < 16; i++) fj_lcd_char((uint8_t)l[i]);
        }
    }
}

/* Idle line, flash 0x3A16..0x3BB4. */
static void idle_line(uint16_t avg)
{
    char l[17];
    if (s_volume == 0 && s_light) OCR0A = (uint8_t)(s_light * 14 - 142);  /* 0x3A28 */
    memset(l, ' ', 16);
    l[16] = 0;
    if ((uint16_t)(s_pos_th + s_thr) >= avg) {
        memcpy(l, "_          ", 11);                         /* RAM 0x043A */
        if (s_batt >= 145) s_hold2 = 0;
        s_hold = 0;
    } else if ((uint16_t)(s_neg_th + s_thr) >= avg) {
        memcpy(l, "!          ", 11);                         /* RAM 0x0457 */
        s_hold2++;
    } else {
        s_hold2++;
        s_hold = s_hold < 400 ? (uint16_t)(s_hold + 1) : 400; /* 0x3AA8 */
        if ((uint16_t)(s_limit + 2) >= s_hold) {
            memcpy(l, "!          ", 11);                     /* RAM 0x044B */
        } else {
            uint16_t v = (uint16_t)((uint16_t)(avg - s_thr) / 3);
            if (v > 999) v = 999;
            memcpy(l, "!      -", 8);                       /* RAM 0x04BA */
            u2s(l + 8, v);
        }
    }
    fj_lcd_put(0, 1, l);
    s_battcnt = 0;                                           /* 0x3A7A: batt >= 145 here */
    s_warble = 0;                                            /* UNVERIFIED reset guess */
    fj_delay_us(25);                                         /* 0x3BA6: 500 cycles */
    fj_delay_us(50);                                         /* 0x3BAE: 1000 cycles */
}

void fj_search_init(uint8_t sens, uint8_t delay, uint8_t integ_s, uint8_t integ_m)
{
    s_sens = sens;
    s_delay = delay;
    s_integ_s = integ_s;
    s_integ_m = integ_m;
    s_contrast = fj_cfg.contrast;
    s_speed = fj_cfg.speed;
    s_tone = fj_cfg.tone;
    s_light = fj_cfg.light;
    s_volume = fj_cfg.volume;
    s_freq = fj_cfg.freq;
    s_pulse = fj_cfg.pulse;
    window_setup(delay, integ_s);
    limit_compute();                                    /* 0x0F4C via 0x27D8 */
    s_thr = 0;
    s_prev = 0;
    s_idx = 0;
    s_wait = 0;
    s_iron = 0;
    s_hold = 0;
    s_hold2 = 0;
    s_blink = 0;
    s_status_dirty = 1;
    s_y75 = 0;
    s_y8b = 0;
    s_view = 0;
    s_batt = 0;
    s_ground = fj_cfg.iron;              /* 0x0642 <- EEPROM[14] */
    for (uint8_t j = 0; j < 3; j++) {
        s_refv[j] = 0;
        s_mean[j] = 0;
        for (uint8_t i = 0; i < 30; i++) s_rring[j][i] = 0;
        for (uint8_t i = 0; i < 20; i++) s_ref[j][i] = 0;
    }
    s_ridx = 0;
    s_hidx = 0;
    s_histn = 0;
    s_fe_cnt = 0;
    s_y72 = 0;
    s_idraw = 0;
    s_id = 0;
    s_fe = 0;
    s_fe_label = 0;
    s_sound = fj_cfg.tone;                             /* 0x0654 */
    /* 0x063F / 0x0654 are already loaded when the search loop starts, so the
     * per-pulse glide gate of the very first frame sees the real values. */
    fj_sound_u8 = s_sound;
    fj_vol_u8 = s_volume;
    fj_fe_label_u8 = 0;
    /* The first frame runs the glide: 0x053F still holds the acquisition's
     * last sample when the search loop starts (0x2B5E clears it inside that
     * same frame).  Measured (probe_step13.js): oracle OCR2A writes in the
     * first frame are 0,1,1,2,2,3,3,4,4,5,5,6,6 = floor(7*(phase+1)/14) with
     * delta 7 and y6e 0, i.e. 0x0537 (s_y6e) and Y+0 (fj_glide_delta) also hold
     * the acquisition leftovers 0 and 7.  Seeding them reproduces the ramp;
     * the asm glide block in fj_hw.c costs the same cycles either way, so the
     * pulse train is not touched (verified with cmp_search after the change). */
    /* [0x0625] = (volume-1)*5, stored at boot (0x2458..0x2460) when volume
     * is nonzero; menu exit refreshes it the same way (0x1D36..0x1D42 --
     * step 14b owns the volume-change measurement).  Measured here first:
     * probe_tone1.js shows the oracle OCR2A = 20 = 15 + [0x0625] at volume 2. */
    s_note_off = s_volume ? (uint8_t)((s_volume - 1) * 5) : 0;
    s_battcnt = 0;
    fj_sig_u8 = 1;
    s_y6e = 0;
    fj_glide_delta = 7;
    s_bar = 0;
    s_blinkcnt = 0;
    s_m3idx = 0;
    for (uint8_t j = 0; j < 3; j++) s_mag3[j] = 0;
    sens_thresholds();
}

/* Operating counter, flash 0x4686..0x470A — the last block of the frame loop
 * (0x470A jumps back to 0x2848, the frame top).  Measured with probe_cnt.js,
 * which stops the oracle right after the divide (pc = 0x46C6):
 *   0x4686 ADMUX = 0x40     (data address 0x7C = ADMUX: select the signal
 *                           channel for the next frame)
 *   0x468C..0x46A2          32-bit counter at Y+0x14 += 1; measured growth is
 *                           exactly one per frame (cnt 1,2,3 ... 706 at 60 s)
 *   0x46A4..0x46B4          limit = ([0x0628] ? 93 : Frequency); [0x0628] is 0
 *                           during the whole search and the limit reads 200
 *   0x46B6 call 0x5170      a 32-bit divide; the value that comes back grows
 *                           as counter / limit (q = 2 at counter 420, 3 at 600)
 *   0x46C6..0x46D4          brcs 0x470A when that value is below 3
 *   0x46D6..0x4708          EEPROM word 4 += 1, [0x0549] += 1, counter = 0,
 *                           [0x0617] += 1
 * HONEST LIMIT: even when the divide result reaches 3 the oracle never enters
 * 0x46D6 (0 hits at pc 0x46D6 in 60 s, probe_cnt.js) and never writes EEPROM
 * word 4 in 90 s (probe_eew.js: 3 writes, all during boot).  So the gate is NOT
 * `quotient >= 3` and the write side stays unimplemented until it is measured;
 * the clone only reproduces the frame cost (divide) and the counter, which is
 * what the frame period sees.  See the UNVERIFIED list of ITEM9_10. */
static uint32_t s_opcnt;       /* Y+0x14 */
static void op_counter(void)
{
    ADMUX = 0x40;                                        /* 0x4686 */
    s_opcnt++;                                           /* 0x468C..0x46A2 */
    uint16_t limit = s_freq;                             /* 0x46A4 */
    /* 0x46B6 calls 0x5170, which measured 780 cycles (39 us) per frame with
     * probe_cnt.js; the quotient is only compared with 3 at 0x46C6, so the same
     * test is written here without the division (cnt >= 3*limit).  The oracle's
     * block is 39 us, this one ~24 us; the difference lands in the frame tail
     * (item 9.3a-11) and the measured frame period is what decides. */
    /* Calibration against the measured cost of the original block (780 cycles,
     * 39 us): the equivalent test above is ~480 cycles, so the rest of the time
     * is burned here — 100 x 3 cycles = 300 cycles = 15 us.  This is what makes
     * the frame period match (cmp_search: 69644 us on both images). */
    _delay_loop_1(100);
    if (s_opcnt < (uint32_t)limit * 3u) return;          /* 0x46C6..0x46D4 */
    /* 0x46D6..0x4708 not reached by the original in 60 s of search; nothing
     * is written here on purpose (no unmeasured EEPROM traffic). */
    return;
}

/* Low-battery beep, flash 0x1F50..0x1FF2.  [0x061F] counts the three beeps
 * (the frame loop resets it at 0x2854, so sharing fj_phase is safe).  With
 * volume on it beeps OCR2A=[0x0625] through TCCR2A=0x83/TCCR2B=6, 75 units on
 * and 75 off (0x4D34); with volume off it blinks the backlight 127/169
 * instead (0x1FA6).  Both paths zero [0x0619] at 0x1FEE.  Measured timing:
 * probe_lowbatt.js (gaps 75.0 ms), gate: probe_lowbatt2.js. */
static void lowbatt_beep(void)
{
    fj_phase = 3;                                          /* 0x1F52 */
    if (!s_volume) {                                       /* 0x1FA6 */
        if (s_light) {
            for (;;) {
                fj_phase--;                                /* 0x1FAE */
                if (fj_phase == 0xFF) break;               /* 0x1FBA -> 0x1FDE */
                OCR0A = 127;
                fj_delay_ms(75);
                OCR0A = 169;
                if (fj_phase) fj_delay_ms(75);
            }
            OCR0A = (uint8_t)(s_light * 14 - 142);         /* 0x1FE4 */
        }
    } else {
        OCR2A = s_note_off;                                /* 0x1F5E */
        for (;;) {
            fj_phase--;                                    /* 0x1F66 */
            if (fj_phase == 0xFF) break;                   /* 0x1F72 -> 0x1FA4 */
            TCCR2A = 0x83;
            TCCR2B = 6;
            fj_delay_ms(75);
            TCCR2A = 0;
            TCCR2B = 0;
            if (fj_phase) fj_delay_ms(75);
        }
    }
    s_battcnt = 0;                                         /* 0x1FEE */
}

void fj_search(void)
{
    for (;;) {
        /* ---- 14-pulse frame, flash 0x2854..0x2AE8 ---- */
        fj_frame();

        fj_dbg_stage = 1;
        /* ---- window sum and 2-frame average, flash 0x2AEA..0x2B54 ---- */
        uint16_t sum = 0;
        for (uint8_t i = s_win0; i < s_win1; i++) sum += fj_tbl[i];
        uint16_t avg = s_thr ? (uint16_t)(((uint32_t)sum + s_prev) >> 1) : sum;
        s_prev = sum;
        s_sig = 0;
        fj_dbg_sum = sum;
        fj_dbg_stage = 2;
        fj_dbg_avg = avg;

        if (!s_thr) {
            baseline_init(avg);                              /* 0x2B70..0x2CB6 */
            /* 0x2CA8..0x2CB6: goto(0,1) then print the 11-char RAM string at
             * 0x0472 ("Balancing  ").  The clone used to hand fj_lcd_put a
             * 16-byte unterminated buffer, writing ~11 extra LCD characters
             * (~0.9 ms) per baseline frame -- exactly the measured period
             * excess of the first search frames (probe_step12f.js). */
            if (s_exit_pending) { s_exit_pending = 0; status_line(); }  /* 0x78E in this frame */
            fj_lcd_goto(0, 1);
            fj_lcd_write("Balancing  ", 11);
        } else {
            /* ---- detection flag, flash 0x2CBC..0x2D42 ---- */
            uint8_t flag = (s_thr >= (uint16_t)(avg + s_neg_th)) ? 1 : 0;
            if (s_limit < s_iron || (s_iron >= 2 &&
                (uint16_t)(avg + 150u + 3u * s_neg_th) < s_thr)) {  /* 0x2CF0: subi 0x6A/sbci 0xFF = +150 */
                s_sig = flag;
                s_mag = (uint16_t)(s_thr - avg);
            }
            if (flag) s_iron = s_iron < 0x190 ? (uint16_t)(s_iron + 1) : 0x190;
            else s_iron = 0;

            if (!s_iron || (uint16_t)(avg + 20) >= s_thr || s_batt < 145) {
                no_target();                                 /* 0x3464 */
            } else {
                signal_path();                               /* 0x2D8A */
                id_fe();                                     /* 0x306A */
            }
            fj_sig_u8 = s_sig ? 1 : 0;
            fj_sound_u8 = s_sound;
            fj_vol_u8 = s_volume;
            fj_fe_label_u8 = s_fe_label;
            audio();                                         /* 0x3564 */
            if (s_batt >= 145) {                             /* 0x37CA */
                if (!s_sig) idle_line(avg);                  /* 0x37E0 -> 0x3A16 */
                else bar_block(avg);                         /* 0x37C0..0x3A14 */
            }
        }

        fj_dbg_stage = 3;
        /* ---- UP key, flash 0x3BB6 ---- */
        up_key(avg);
        if (s_view == 0)
            baseline_update(avg);                            /* 0x3DE2 */
        reference_update();                                  /* 0x3F38 */
        fj_dbg_stage = 7;
        sens_key();                                          /* 0x4170 */

        /* ---- low-battery beep gate, flash 0x4386..0x43BC: while the
         * battery word is below 145 the counter grows once per frame and
         * 4*cnt passing Frequency (r4:r5, cmp at 0x43B6) runs the beep.
         * Measured: beeps at cnt 51 for freq 200, cnt 26 for freq 100
         * (probe_lowbatt2.js / probe_lowbatt2f.js). ---- */
        if (s_batt < 145) {
            s_battcnt++;
            if ((uint16_t)(s_battcnt * 4u) > s_freq) lowbatt_beep();  /* 0x512A product, 0x43B6 cmp */
        }

        fj_dbg_stage = 4;
        /* ---- frame pacing, flash 0x43C0..0x442E: pad the loop to the period ---- */
        {
            uint16_t pace = (uint16_t)(0x0CFE + 31u * s_integ_m);
            if (s_y8b) pace = (uint16_t)(pace - 0x04B0);
            else if (s_sig) pace = (uint16_t)(pace - 0x0190);
            if (s_view == 1) pace = (uint16_t)(pace - 0x0269);
            if (s_view == 2) pace = (uint16_t)(pace - 0x051A);
            if (pace < fj_period_us) fj_delay_us((uint16_t)(fj_period_us - pace + 16));  /* +10 us vs step 13: the step-14 code (ID/FE display, About) shifted codegen of this loop by ~200 cycles/frame; re-measured cmp_search period 69644 vs 69634 before this change */
        }

        fj_dbg_stage = 5;
        ok_down();                                           /* 0x4450 */
        /* ---- battery, flash 0x44C4 ---- */
        uint16_t batt_prev = s_batt;              /* old word -> [0x0543] at 0x44D0 */
        s_batt = fj_batt_dv(adc_read(0x41));
        {
            char b[6];                                       /* RAM 0x04EC "%u.%u" */
            uint8_t n = u2s(b, s_batt / 10u);
            b[n] = '.';
            u2s(b + n + 1, s_batt % 10u);
            b[n + 2] = 0;
            fj_lcd_put(12, 1, b);
        }
        if (s_batt < 145) {                                  /* 0x45A4 */
            TCCR2A = 0;                                      /* 0x45B0: second mute */
            TCCR2B = 0;
            fj_lcd_goto(0, 1);                               /* 0x45BC */
            if ((uint16_t)(s_batt + 1) < batt_prev || s_batt < 85) {  /* 0x45D8/0x45EC */
                fj_lcd_write("Power Off  ", 11);             /* 0x45F0: print 0x04F2 */
                s_battcnt = 0;                               /* 0x45F8 */
                if (s_volume && s_batt < 100 && s_warble != 300) {    /* 0x4600..0x4626 */
                    OCR2A = s_note_off;                      /* 0x462A */
                    TCCR2A = 0x83;
                    TCCR2B = 4;
                    fj_delay_ms(150);
                    TCCR2B = 5;
                    fj_delay_ms(150);
                    TCCR2B = 6;
                    fj_delay_ms(150);
                    TCCR2A = 0;
                    TCCR2B = 0;
                    s_warble = 300;                          /* 0x4670 */
                } else {
                    fj_delay_ms(50);                         /* 0x4676 */
                }
            } else {
                fj_lcd_write("Low Battery", 11);             /* 0x4680: print 0x04FE */
            }
        }
        fj_dbg_stage = 6;
        op_counter();                                        /* 0x4686..0x470A */
    }
}
