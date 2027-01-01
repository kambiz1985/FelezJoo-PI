#ifndef FJ_LCD_HW_H
#define FJ_LCD_HW_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>
void fj_lcd_init(void);
void fj_lcd_clear(void);
void fj_lcd_goto(uint8_t col, uint8_t row);
void fj_lcd_write(const char *s, uint8_t n);
void fj_lcd_char(uint8_t c);   /* one character at the cursor, cursor advances */
void fj_lcd_line(uint8_t row, const char line[16]);
void fj_lcd_put(uint8_t col, uint8_t row, const char *s);
void fj_lcd_glyph(uint8_t idx, const uint8_t *rows);   /* oracle 0x0F10: load one CGRAM glyph */
#ifdef __cplusplus
}
#endif

#endif
