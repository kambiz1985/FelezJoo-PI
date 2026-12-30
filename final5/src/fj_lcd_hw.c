/* HD44780 4-bit driver. Wiring of the board: RS=PD0, E=PD1, D4..D6=PD2..PD4, D7=PB0.
 * Written for this rewrite (not transcribed from the original). */
#include <avr/io.h>
#include <util/delay.h>
#include "fj_lcd_hw.h"
#include "fj_glyphs.h"
static void nibble(uint8_t n)
{
    PORTD = (PORTD & ~0x1C) | ((n & 7) << 2);
    if (n & 8) PORTB |= 1; else PORTB &= ~1;
    /* E pulse timing of the original: 0x4716 (three 33-iteration loops, 4.9 us) */
    _delay_us(5); PORTD |= 2; _delay_us(5); PORTD &= ~2; _delay_us(5);
}
static void send(uint8_t b, uint8_t rs)
{
    if (rs) PORTD |= 1; else PORTD &= ~1;
    nibble(b >> 4); nibble(b & 15);
    _delay_us(50);                          /* 0x4770: 250-iteration loop */
}
void fj_lcd_clear(void) { send(0x01, 0); _delay_ms(2); }
static uint8_t s_col, s_row;
void fj_lcd_goto(uint8_t col, uint8_t row) { send(0x80 | (row ? 0x40 : 0) | col, 0); s_col = col; s_row = row; }
void fj_lcd_char(uint8_t c) { send(c, 1); s_col = (uint8_t)((s_col + 1) & 0x3F); }
void fj_lcd_write(const char *s, uint8_t n) { while (n--) send((uint8_t)*s++, 1); }
void fj_lcd_line(uint8_t row, const char line[16]) { fj_lcd_goto(0, row); fj_lcd_write(line, 16); }
void fj_lcd_init(void)
{
    _delay_ms(40); PORTD &= ~1;
    nibble(3); _delay_ms(5); nibble(3); _delay_us(150); nibble(3); _delay_us(150); nibble(2); _delay_us(150);
    send(0x28, 0); send(0x0C, 0); send(0x06, 0); fj_lcd_clear();
    send(0x40, 0);
    for (uint8_t i = 0; i < 72; i++) send(pgm_read_byte(&fj_glyphs[i]), 1);
    fj_lcd_clear();
}
void fj_lcd_put(uint8_t col, uint8_t row, const char *s)
{
    fj_lcd_goto(col, row);
    while (*s) fj_lcd_write(s++, 1);
}
