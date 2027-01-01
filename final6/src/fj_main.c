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
    uint8_t light = eeprom_read_byte((uint8_t *)6), contrast = eeprom_read_byte((uint8_t *)8);
    uint8_t volume = eeprom_read_byte((uint8_t *)7);
    /* I/O timeline measured on the original (avr8js, addresses = data space):
     *   40 ms   OCR0B = 4      (0x54C8, contrast PWM ramp at power-up)
     *   4589 ms OCR0B = 0      (0x232C, end of the banner)
     *   4634 ms OCR0A = Light*14-142   (0x23DC, skipped when BackLight == 0)
     *   4709 ms OCR2A = (Volume-1)*5, TCCR2A = 0x83, TCCR2B = 4, 50 ms beep (0x2464)
     * The clone previously set OCR0A/OCR0B immediately: visible as a different
     * backlight/contrast during the whole splash. */
    OCR0B = 4;
    TCCR0A = 0xA3; TCCR0B = 0x02; ADMUX = 0x40; ADCSRB = 0; ADCSRA = 0x85;
    uint16_t freq = eeprom_read_word((uint16_t *)0);
    fj_pulse_us = eeprom_read_word((uint16_t *)2);
    /* A blank EEPROM (0xFFFF) would give a 15 us period. The original always
     * ships with a programmed EEPROM; this guard only replaces those two
     * impossible values with the factory ones (200 Hz, 160 us) and never
     * changes behaviour when the EEPROM holds valid data. */
    if (freq < 35 || freq > 999) freq = 200;
    if (fj_pulse_us < 100 || fj_pulse_us > 500) fj_pulse_us = 160;
    fj_period_us = (uint16_t)((1000000UL + freq / 2) / freq);
    uint8_t offset = eeprom_read_byte((uint8_t *)9), sens = eeprom_read_byte((uint8_t *)15);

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
    /* 0x4759 ms, pc 0x5266: the original then completes the marker by writing
     * 0x09 over byte 4.  Measured placement: right after the power-up beep
     * block — with Volume=2 the write lands at 4759 ms, with Volume=0 at
     * 4709 ms (probe_eew.js), i.e. outside the `if (volume)` branch. */
    eeprom_write_byte((uint8_t *)4, 0x09);
    _delay_ms(5104);                       /* keeps the Delay screen at 9860 ms */

    text(0, "     Delay:");
    fj_boot_selftest();                    /* 0x08F2..0x0924 */
    fj_boot_acquire();
    uint8_t echo = fj_echo(fj_btbl);
    if (echo) {
        fj_echo_idx = echo;
        char l[16]; fj_delay_line(l, fj_delay(echo), (int8_t)offset); fj_lcd_line(1, l);
    } else text(1, "  Coil Error !");
    _delay_ms(650);
    fj_lcd_clear();
    {
        char l[16]; fj_status(l, 0, sens, (int8_t)offset, freq, fj_pulse_us); fj_lcd_line(0, l);
        _delay_ms(60);
        memset(l, ' ', 16); fj_put(l, 0, echo ? "Balancing" : "Coil Error");
        fj_battery(l, fj_batt_dv(adc_read(0x41)));
        fj_lcd_line(1, l);
    }
    fj_search_init(sens, offset, eeprom_read_byte((uint8_t *)FJ_EE_INTEG_S),
                   eeprom_read_byte((uint8_t *)FJ_EE_INTEG_M));
    fj_search();                            /* stage 9.3a */
}
