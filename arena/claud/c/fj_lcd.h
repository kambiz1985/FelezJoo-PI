/* Target screen of x3 3.35 FULL. Line 1 (lower): flash 0x37C0..0x3A14.
 * Line 0 (upper): 0x3156..0x3460. */
#ifndef FJ_LCD_H
#define FJ_LCD_H
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "fj_fe.h"
/* Signal bar (custom chars 1..7, 0xFF when full) and 3-frame average of mag/3.
 * hist/idx: ring at Y+0x34 and r20; both are updated. */
static inline void fj_line_bar(char line[16], uint16_t mag, uint8_t neg,
                               uint16_t hist[3], uint8_t *idx, char full)
{
    uint16_t x = (uint16_t)(mag - neg);
    uint8_t n = (uint8_t)(float)logf((float)(uint16_t)((x >> 1) + 3));
    memset(line, ' ', 16);
    for (uint8_t i = 1; i <= n && i < 8; i++) line[i - 1] = i;
    if (n >= 8) line[7] = full;

    uint16_t v = mag / 3;
    hist[*idx] = v > 999 ? 999 : v;
    *idx = *idx < 2 ? *idx + 1 : 0;
    uint16_t sum = 0;
    uint8_t k = 0;
    while (k < 3 && hist[k]) sum += hist[k++];
    char num[8];
    int len = snprintf(num, sizeof num, "%u", k ? (unsigned)(uint16_t)(sum / k) : 0xFFFFu);
    memcpy(line + 8, num, len);
}
static inline void fj_line_id(char line[16], uint8_t id, const fj_fe_t *fe)
{
    static const char *const label[] = {"    FE:", "NON-FE:", " FERRO:"};
    char t[40];
    snprintf(t, sizeof t, "ID:%u %s%s%c%u ", id, id < 10 ? " " : "",
             label[fe->label], fe->sign, fe->value);
    memset(line, ' ', 16);
    size_t len = strlen(t);
    memcpy(line, t, len < 16 ? len : 16);
}
#endif
