/* Stage 9.2: power-up of x3 3.35 FULL up to the first search screen. */
#include <avr/io.h>
#include <avr/eeprom.h>
#include <util/delay.h>
#include <string.h>
#include "fj_hw.h"
#include "fj_boot.h"
#include "fj_lcd_hw.h"
#include "../c/fj_screens.h"
#include "../c/fj_power.h"
#include "../c/fj_balance.h"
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
    /* register values read from the running original */
    PORTB = 0x24; DDRB = 0xDF; PORTC = 0x3C; DDRC = 0x00; PORTD = 0x54; DDRD = 0xFF;
    uint8_t light = eeprom_read_byte((uint8_t *)6), contrast = eeprom_read_byte((uint8_t *)8);
    OCR0A = (uint8_t)(light * 14 - 142); OCR0B = (uint8_t)(contrast * 2);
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
    fj_lcd_clear();
    _delay_ms(5247);                       /* pause seen in the original */

    text(0, "     Delay:");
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
        fj_lcd_line(1, l);      /* the battery field is drawn by the frame loop */
    }
    fj_search_init(sens, offset, eeprom_read_byte((uint8_t *)FJ_EE_INTEG_S),
                   eeprom_read_byte((uint8_t *)FJ_EE_INTEG_M));
    fj_search();                            /* stage 9.3a */
}
