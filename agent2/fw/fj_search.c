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
#include "fj_hw.h"
#include "fj_lcd_hw.h"
#include "fj_search.h"
#include "../c/fj_screens.h"
#include "../c/fj_power.h"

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

/* ---- window 0x062C..0x062D ---- */
static uint8_t  s_win0, s_win1;

/* ---- adaptive baseline: s_ring[i] is RAM 0x054D + 2*i (0x054F = s_ring[1]) ---- */
static uint16_t s_thr;        /* r10:r11 */
static uint16_t s_ring[91];   /* 0x054F .. 0x05FD, 10 * Integ.W entries */
static uint8_t  s_idx;        /* 0x062A */
static uint8_t  s_wait;       /* 0x0624 */
static uint16_t s_prev;       /* Y+44: previous window sum */
static uint16_t s_iron;       /* 0x061B */
static uint16_t s_sig;        /* 0x053F */
static uint16_t s_mag;        /* 0x053D */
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
static uint16_t s_batt;       /* Y-0x16C, 0.1 V */
static uint16_t s_ref[3][20]; /* Y-relative 20-entry windows, cleared at 0x3464 */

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
 * (flash 0x0FC0..0x1032; float constants 0x3F200000 = 0.625, 0x3F000000 = 0.5). */
static void window_setup(uint8_t delay, uint8_t integ_s)
{
    s_win0 = (uint8_t)(0.625f * (float)delay + 0.5f);
    s_win1 = (uint8_t)(s_win0 + (uint8_t)(0.625f * (float)integ_s + 0.5f));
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
            fj_lcd_put(0, 0, l);                             /* 0x078E */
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
    s_integ_m = integ_m;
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
    s_sig = 0;
    s_mag = 0;
    s_hold = 0;
    s_hold2 = 0;
    s_blink = 0;
    s_status_dirty = 1;
    s_y75 = 0;
    s_y8b = 0;
    s_view = 0;
    s_batt = 0;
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

            if (!s_iron || (uint16_t)(avg + 20) >= s_thr || s_batt < 145)
                no_target();                                 /* 0x3464 */
            else { /* 0x2D8A signal path: item 9.3b, not implemented */ }
            idle_line(avg);                                  /* 0x3A16 */
        }

        fj_dbg_stage = 3;
        /* ---- UP key, flash 0x3BB6 (no key -> straight to the update) ---- */
        if (s_view == 0)
            baseline_update(avg);                            /* 0x3DE2 */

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
