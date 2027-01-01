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
#include "fj_search.h"
#include "fj_boot.h"
#include "c/fj_echo.h"
#include "c/fj_echo_delay.h"
#include "c/fj_screens.h"
#include "c/fj_power.h"

/* Sensitivity table, flash 0x004D (20 bytes, lpm at 0x42F0). */
static const uint8_t fj_sens_tab[20] = {
    205, 175, 150, 130, 115, 100, 85, 70, 56, 46, 36, 30, 25, 21, 18, 15, 12, 9, 6, 3
};

/* ---- settings (RAM mirrors) ---- */
static uint8_t  s_delay;      /* 0x0641 */
static uint8_t  s_integ_m;    /* 0x0656 */
static uint8_t  s_tone;       /* 0x0657 */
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
uint8_t  fj_y6e;               /* Y+0x16E (read by the asm glide step) */
#define s_y6e fj_y6e
static uint8_t  s_bar FJSYM(s_bar);  /* 0x062B */
static uint8_t  s_blinkcnt;     /* Y+0x173 */
static uint16_t s_mag3[3];      /* Y+0x34 */
static uint8_t  s_m3idx;        /* r20 */
static uint8_t  s_speed;        /* EEPROM[4], menu "Speed" */
static uint8_t  s_iron_r;       /* EEPROM[5], menu "Iron Reject" */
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

/* The oracle does every accumulate, word read and 32-bit divide through a
 * call (0x50C4, 0x51DC, 0x5170); keeping them out of line reproduces its
 * per-entry cost and therefore the frame period. */
static __attribute__((noinline)) uint16_t rd16(const uint16_t *p) { return *p; }
static __attribute__((noinline)) uint32_t acc32(uint32_t a, uint16_t v) { return a + v; }
static __attribute__((noinline)) uint16_t div32(uint32_t a, uint8_t b) { return (uint16_t)(a / b); }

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
    if (s[0] < s_refv[0] && s[1] < s_refv[1] && s[2] >= s_refv[2]) {   /* 0x2E48 */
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
    if (!s_sig || s_mean[0] < 10 || s_mean[1] < 10 || s_mean[2] < 10) return;
    s_blink = 0;                                                      /* 0x30A8 */
    if (s_mean[0] >= 1500) return;                                    /* 0x30BE */
    float ratio = (float)s_mean[2] / (float)s_mean[1];                /* 0x30C8 */
    s_idraw = (uint16_t)(100.0f * ratio);                             /* 0x3100 */
    s_id = s_idraw >= 100 ? 99 : (uint8_t)s_idraw;                    /* 0x3120 */
    if (s_histn >= 3 && s_view == 0) s_y75 = 1;                       /* 0x3140..0x3156 */
    /* display init 0x3156..0x31D4 not reproduced yet */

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
            if (s_y6e) {
                int16_t d = (int16_t)((int16_t)s_bar - (int16_t)OCR2A);
                fj_glide_delta = d;                                 /* Y+0 for the frame loop */
                s_bar = (uint8_t)(OCR2A + d / 14);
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
    u2s(b, s_mag);
    fj_lcd_goto(8, 1);                                               /* 0x39CA */
    for (const char *p = b; *p; p++) fj_lcd_char((uint8_t)*p);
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
            s_delay = fj_delay(echo);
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
    case M_GROUND: return s_ground;
    case M_SPEED: return s_speed;
    case M_IRON: return s_iron_r;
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
    case M_GROUND: s_ground = (uint8_t)v; break;
    case M_SPEED: s_speed = (uint8_t)v; break;
    case M_IRON: s_iron_r = (uint8_t)v; break;
    case M_LIGHT: s_light = (uint8_t)v; OCR0A = (uint8_t)(v * 14 - 142); break;
    case M_CONTRAST: s_contrast = (uint8_t)v; OCR0B = (uint8_t)(v * 2); break;
    case M_VOLUME: s_volume = (uint8_t)v; break;
    case M_TONE: s_tone = (uint8_t)v; s_sound = (uint8_t)v; break;
    default: break;
    }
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
static void menu(void)
{
    uint8_t cur = 0, top = 0;
    char l0[16], l1[16];
    uint8_t released = 0;
    for (;;) {
        m_line(cur == top ? cur : top, cur, l0);
        m_line((uint8_t)(top + 1), cur, l1);
        fj_lcd_line(0, l0);
        fj_lcd_line(1, l1);
        fj_delay_ms(4);            /* 0x4B68(4) */
        if (K_DOWN) {
            if (cur < M_N - 1) cur++;
            if (cur > top + 1) top = (uint8_t)(cur - 1);
            fj_delay_ms(200);
        } else if (K_UP) {
            if (cur) cur--;
            if (cur < top) top = cur;
            fj_delay_ms(200);
        } else if (K_RIGHT || K_LEFT) {
            int d = K_RIGHT ? 1 : -1;
            int v = (int)m_get(cur);
            switch (cur) {
            case M_FREQ: v += d; if (v < 35) v = 999; if (v > 999) v = 35; break;
            case M_PULSE: v += 5 * d; if (v < 100) v = 500; if (v > 500) v = 100; break;
            case M_DELAY: v += 2 * d; if (v < 0) v = 0; if (v > 98) v = 98; break;
            case M_INTEG: v += 2 * d; if (v < 10) v = 98; if (v > 98) v = 10; break;
            case M_GROUND: v += d; if (v < 0) v = 10; if (v > 10) v = 0; break;
            case M_SPEED: v += d; if (v < 1) v = 10; if (v > 10) v = 1; break;
            case M_IRON: v += d; if (v < 0) v = 30; if (v > 30) v = 0; break;
            case M_LIGHT: v += d; if (v < 0) v = 10; if (v > 10) v = 0; break;
            case M_CONTRAST: v += d; if (v < 0) v = 43; if (v > 43) v = 0; break;
            case M_VOLUME: v += d; if (v < 0) v = 10; if (v > 10) v = 0; break;
            case M_TONE: v += d; if (v < 1) v = 12; if (v > 12) v = 1; break;
            default: break;
            }
            if (cur <= M_TONE) m_set(cur, v);
            fj_delay_ms(150);
        }
        if (!K_OK) released = 1;
        else if (released) break;      /* the OK that opened the menu must be released first */
    }
    eeprom_update_word((uint16_t *)FJ_EE_FREQ, s_freq);
    eeprom_update_word((uint16_t *)FJ_EE_PULSE, s_pulse);
    eeprom_update_byte((uint8_t *)FJ_EE_DELAY, s_delay);
    eeprom_update_byte((uint8_t *)FJ_EE_INTEG_S, s_integ_s);
    eeprom_update_byte((uint8_t *)FJ_EE_TONE, s_tone);
    eeprom_update_byte((uint8_t *)FJ_EE_FE_K, s_ground);
    eeprom_update_byte((uint8_t *)FJ_EE_SENS, s_sens);
    eeprom_update_byte((uint8_t *)FJ_EE_LIGHT, s_light);
    eeprom_update_byte((uint8_t *)FJ_EE_VOLUME, s_volume);
    while (K_OK) { }
    fj_lcd_clear();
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
    fj_delay_us(25);                                         /* 0x3BA6: 500 cycles */
    fj_delay_us(50);                                         /* 0x3BAE: 1000 cycles */
}

void fj_search_init(uint8_t sens, uint8_t delay, uint8_t integ_s, uint8_t integ_m)
{
    s_sens = sens;
    s_delay = delay;
    s_integ_s = integ_s;
    s_integ_m = integ_m;
    s_contrast = eeprom_read_byte((const uint8_t *)FJ_EE_CONTRAST);
    s_speed = eeprom_read_byte((const uint8_t *)FJ_EE_SPEED);
    s_iron_r = eeprom_read_byte((const uint8_t *)FJ_EE_IRON);
    s_tone = eeprom_read_byte((const uint8_t *)FJ_EE_TONE);
    s_light = eeprom_read_byte((const uint8_t *)FJ_EE_LIGHT);
    s_volume = eeprom_read_byte((const uint8_t *)FJ_EE_VOLUME);
    s_freq = eeprom_read_word((const uint16_t *)FJ_EE_FREQ);
    s_pulse = eeprom_read_word((const uint16_t *)FJ_EE_PULSE);
    window_setup(delay, integ_s);
    s_limit = (uint16_t)((s_tone >= 6 && s_tone < 11)
                         ? (uint32_t)s_freq * (uint8_t)(10 - s_tone) / 70u   /* 0x0F4C */
                         : (uint32_t)s_freq * (uint8_t)(6 - s_tone) / 14u);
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
    s_ground = eeprom_read_byte((const uint8_t *)FJ_EE_FE_K);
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
    s_sound = eeprom_read_byte((const uint8_t *)10);   /* 0x0654 */
    /* 0x063F / 0x0654 are already loaded when the search loop starts, so the
     * per-pulse glide gate of the very first frame sees the real values. */
    fj_sound_u8 = s_sound;
    fj_vol_u8 = s_volume;
    fj_fe_label_u8 = 0;
    /* NOTE: the original lets the *first* frame run the tone glide because
     * 0x053F still holds the acquisition's last sample when the search loop
     * starts (0x2B5E clears it inside that same frame).  Seeding fj_sig_u8
     * here reproduces that, but the glide's C implementation costs a different
     * number of cycles than the inline original and pushes 1 of the 14 pulses
     * out of tolerance, so it is deliberately left disabled: keeping the
     * TX/ADC train identical is worth more than the +1 in OCR2A. */
    s_note_off = eeprom_read_byte((const uint8_t *)0x25);
    s_y6e = 0;
    s_bar = 0;
    s_blinkcnt = 0;
    s_m3idx = 0;
    for (uint8_t j = 0; j < 3; j++) s_mag3[j] = 0;
    sens_thresholds();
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
            char l[16];
            memset(l, ' ', 16);
            memcpy(l, "Balancing  ", 11);                    /* RAM 0x0472 */
            fj_lcd_put(0, 1, l);
        } else {
            /* ---- detection flag, flash 0x2CBC..0x2D42 ---- */
            uint8_t flag = (s_thr >= (uint16_t)(avg + s_neg_th)) ? 1 : 0;
            if (s_limit < s_iron || (s_iron >= 2 &&
                (uint16_t)(avg - 0x96 + 3u * s_neg_th) < s_thr)) {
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

        fj_dbg_stage = 4;
        /* ---- frame pacing, flash 0x43C0..0x442E: pad the loop to the period ---- */
        {
            uint16_t pace = (uint16_t)(0x0CFE + 31u * s_integ_m);
            if (s_y8b) pace = (uint16_t)(pace - 0x04B0);
            else if (s_sig) pace = (uint16_t)(pace - 0x0190);
            if (s_view == 1) pace = (uint16_t)(pace - 0x0269);
            if (s_view == 2) pace = (uint16_t)(pace - 0x051A);
            if (pace < fj_period_us) fj_delay_us((uint16_t)(fj_period_us - pace + 6));
        }

        fj_dbg_stage = 5;
        ok_down();                                           /* 0x4450 */
        /* ---- battery, flash 0x44C4 ---- */
        s_batt = fj_batt_dv(adc_read(0x41));
        {
            char b[6];                                       /* RAM 0x04EC "%u.%u" */
            uint8_t n = u2s(b, s_batt / 10u);
            b[n] = '.';
            u2s(b + n + 1, s_batt % 10u);
            b[n + 2] = 0;
            fj_lcd_put(12, 1, b);
        }
        fj_dbg_stage = 6;
    }
}
