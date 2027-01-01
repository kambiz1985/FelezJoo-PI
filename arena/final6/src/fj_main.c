/* Stage 9.2: power-up of x3 3.35 FULL up to the first search screen. */
#include <avr/io.h>
#include <avr/eeprom.h>
#include <util/delay.h>
#include <string.h>
#include "fj_hw.h"
#include "fj_boot.h"
#include "fj_lcd_hw.h"
#include "c/fj_screens.h"
#include "c/fj_power.h"
#include "c/fj_balance.h"
#include "fj_search.h"

static uint16_t adc_read(uint8_t mux)
{
    ADMUX = mux; ADCSRA |= 0x40; while (ADCSRA & 0x40) { }
    uint16_t v = ADC; ADMUX = 0x40; return v;
}
static void text(uint8_t row, const char *s)
{
    char l[16]; memset(l, ' ', 16); fj_put(l, 0, s); fj_lcd_line(row, l);
}
#define K_OK_PIN   ((PINB & 0x20) == 0)      /* sbic 0x03,5 at 0x2520: true = pressed */
/* 0x2494..0x2542 — the contrast screen the original shows when EEPROM[8] is out
 * of range (< 0 or >= 51) or when the settings had to be repaired.  Every 250 ms
 * the counter advances by 2, OCR0B follows the counter and the row shows
 * counter/2; OK (PINB5) stores counter/2 into EEPROM[8] and leaves, otherwise the
 * counter wraps at 100 and keeps ramping.  Verified against the oracle with a
 * blank EEPROM and with only contrast invalid (probe_blank.js):
 *   4770 ms "   Press OK !   |       0", +1 every 250 ms, OK at t -> EE[8] = t/2. */
static uint8_t contrast_prompt(void)
{
    text(0, "   Press OK !   ");
    uint8_t c = 0, disp = 0;
    for (;;) {
        if (c >= 101) break;                      /* 0x24C4 */
        OCR0B = c;                                /* 0x24C8 */
        disp = (uint8_t)(c >> 1);                 /* 0x24CE */
        {   char l[16];
            memset(l, ' ', 16);
            uint8_t n = 0, v = disp;
            char b[8];
            do { b[n++] = (char)('0' + v % 10u); v /= 10u; } while (v);
            for (uint8_t i = 0; i < n; i++) l[7 + i] = b[n - 1 - i];
            fj_lcd_line(1, l);
        }
        _delay_ms(250);                           /* 0x250A */
        if (c == 100) c = 0;                      /* 0x2512 */
        if (K_OK_PIN) c = 101;                    /* 0x2520: OK held -> leave */
        c = (uint8_t)(c + 2);                     /* 0x252A */
    }
    eeprom_write_byte((uint8_t *)FJ_EE_CONTRAST, disp);   /* 0x2536 */
    return disp;
}
int main(void)
{
    /* 0x0140..0x0174: on every reset the original writes the settings marker
     * 0x0908 into EEPROM bytes 4/5 unconditionally (raw EEPROM register
     * sequences, no read-compare: EEAR=4/EEDR=8, EEAR=5/EEDR=9).  Verified by
     * hooking the EEPROM backend of the oracle: two writes at t=0 with
     * pc=0x152 and pc=0x170. */
    eeprom_write_byte((uint8_t *)4, 0x08);
    eeprom_write_byte((uint8_t *)5, 0x09);
    /* 0x2052..0x20A8: the settings loader reads the same word into RAM 0x0549
     * (read at ~4589 ms, i.e. after the stamp above, so it always sees 0x0908)
     * and rewrites the 2015 (0x07DF) default when the cell is 0 or 0xFFFF. */
    fj_marker = eeprom_read_word((uint16_t *)4);
    if (fj_marker == 0 || fj_marker == 0xFFFF) {
        eeprom_write_word((uint16_t *)4, 2015);
        fj_marker = 2015;
    }
    /* register values read from the running original */
    PORTB = 0x24; DDRB = 0xDF; PORTC = 0x3C; DDRC = 0x00; PORTD = 0x54; DDRD = 0xFF;
    fj_cfg_load();                     /* 0x2052..0x22E0, incl. the repair write-back */
    uint8_t light = fj_cfg.light, contrast = fj_cfg.contrast;
    uint8_t volume = fj_cfg.volume;
    /* I/O timeline measured on the original (avr8js, addresses = data space):
     *   40 ms   OCR0B = 4      (0x54C8, contrast PWM ramp at power-up)
     *   4589 ms OCR0B = 0      (0x232C, end of the banner)
     *   4634 ms OCR0A = Light*14-142   (0x23DC, skipped when BackLight == 0)
     *   4709 ms OCR2A = (Volume-1)*5, TCCR2A = 0x83, TCCR2B = 4, 50 ms beep (0x2464)
     * The clone previously set OCR0A/OCR0B immediately: visible as a different
     * backlight/contrast during the whole splash. */
    OCR0B = 4;
    TCCR0A = 0xA3; TCCR0B = 0x02; ADMUX = 0x40; ADCSRB = 0; ADCSRA = 0x85;
    uint16_t freq = fj_cfg.freq;       /* range-checked by fj_cfg_load() */
    fj_pulse_us = fj_cfg.pulse;
    fj_period_us = (uint16_t)((1000000UL + freq / 2) / freq);
    uint8_t offset = fj_cfg.delay, sens = fj_cfg.sens;

    fj_lcd_init();
    _delay_ms(FJ_T0);
    text(0, "[METALLDETECTOR]"); _delay_ms(1000);
    for (uint8_t i = 0; i < 2; i++) {
        text(1, "<<<<<<START>>>>>"); _delay_ms(1000);
        text(1, ""); _delay_ms(i ? 30 : 1000);
    }
    OCR0B = 0;                             /* 0x232C */
    fj_lcd_clear();
    if (light) OCR0A = (uint8_t)(light * 14 - 142);   /* 0x23DC */
    _delay_ms(93);                         /* 0x23DC -> 0x2450: 75 ms after the backlight */
    if (volume) {                          /* 0x2450: power-up beep */
        OCR2A = (uint8_t)((volume - 1) * 5);
        TCCR2A = 0x83;
        TCCR2B = 4;
        _delay_ms(50);
        TCCR2A = 0;
        TCCR2B = 0;
    }
    /* 0x2486: the marker is incremented once the boot is complete, which turns
     * the 0x0908 stamped at reset into 0x0909.  Measured placement: right after
     * the power-up beep block — with Volume=2 the write lands at 4759 ms, with
     * Volume=0 at 4709 ms (probe_eew.js), i.e. outside `if (volume)`.
     * probe_eew.js counts the *byte* writes: the oracle performs exactly ONE
     * write at 4759 ms, [4] 8->9 (pc=0x5266), and nothing on [5], while a
     * word write would touch both cells (the clone did and showed 4 writes
     * instead of 3).  So this is a byte write of the low byte of word 4 + 1;
     * since the reset stamp above is unconditional the operand is always 9. */
    eeprom_write_byte((uint8_t *)4, (uint8_t)((eeprom_read_word((uint16_t *)4) + 1) & 0xff));
    /* 0x2494: contrast validity decides whether the "Press OK !" screen runs. */
    {
        int8_t c = (int8_t)contrast;
        if (c < 0 || c >= 51 || fj_cfg_repaired) {
            contrast = contrast_prompt();
            fj_lcd_clear();
            _delay_ms(4960);               /* key -> "Delay:" is 5140 ms */
        } else {
            OCR0B = (uint8_t)(contrast * 2);   /* 0x2554 */
            _delay_ms(5104);               /* keeps the Delay screen at 9860 ms */
        }
    }

    text(0, "     Delay:");
    fj_boot_selftest();                    /* 0x08F2..0x0924 */
    fj_boot_acquire();
    uint8_t echo = fj_echo(fj_btbl);
    if (echo) {
        fj_echo_idx = echo;
        char l[16]; fj_delay_line(l, fj_delay(echo), (int8_t)offset); fj_lcd_line(1, l);
    } else text(1, "  Coil Error !");
    _delay_ms(654);   /* measured: value screen complete 9934 ms in both images, clear at 10588 (oracle) vs 10584 with 650 ms (probe_step12f.js) */
    fj_lcd_clear();
    {
        /* Measured on the oracle (probe_step12f.js, 1 ms sampling): the status
         * line completes at 10593 ms and the first search frame enters at
         * 10593.29 ms; "Balancing" is written only after that frame's sum
         * (10659 ms, the thr==0 block at 0x2B70 in fj_search).  The clone used
         * to wait 60 ms here and pre-write "Balancing", which put its first
         * frame 56.7 ms late (10649.94 vs 10593.29 ms) and shifted the frame
         * phase against any later stimulus by almost a full frame. */
        char l[16]; fj_status(l, 0, sens, (int8_t)offset, freq, fj_pulse_us); fj_lcd_line(0, l);
    }
    fj_search_init(sens, offset, fj_cfg.integ_s, fj_cfg.ground);
    fj_search();                            /* stage 9.3a */
}
