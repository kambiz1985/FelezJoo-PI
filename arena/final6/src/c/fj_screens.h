/* Non-target screens of x3 3.35 FULL. Each function writes one 16-char line. */
#ifndef FJ_SCREENS_H
#define FJ_SCREENS_H
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static inline void fj_put(char line[16], uint8_t col, const char *s)
{
    while (*s && col < 16) line[col++] = *s++;
}
/* Status line, flash 0x78E..0x856. view = RAM 0x0626. */
static inline void fj_status(char line[16], uint8_t view, uint8_t sens, int8_t dly,
                             uint16_t freq, uint16_t pulse)
{
    char t[48];
    memset(line, ' ', 16);
    if (view == 1) { line[0] = 0; line[1] = '='; return; }  /* custom char 0 */
    if (view) { fj_put(line, 0, " A    B    C    "); return; }
    uint8_t compact = sens >= 10 && dly >= 10 && freq >= 100;
    snprintf(t, sizeof t, compact ? "S%u D%uF%u P%u" : "S%u D%u F%u P%u",
             sens, (unsigned)(uint16_t)dly, freq, pulse);
    fj_put(line, 0, t);
}
/* Battery in 0.1 V (RAM Y+0x16C) at column 12, flash 0x4520..0x457C. */
static inline void fj_battery(char line[16], uint16_t dv)
{
    char t[16];
    snprintf(t, sizeof t, "%u.%u", dv / 10, dv % 10);
    fj_put(line, 12, t);
}
/* Lower line without a target, flash 0x3A4E..0x3BB4.
 * held: Y+40 before the call (updated), limit: RAM 0x061D */
static inline void fj_idle(char line[16], uint16_t avg, uint16_t thr, uint8_t pos,
                           uint8_t neg, uint16_t *held, uint16_t limit)
{
    memset(line, ' ', 16);
    if ((uint16_t)(thr + pos) >= avg) { fj_put(line, 0, "_          "); *held = 0; return; }
    if ((uint16_t)(thr + neg) >= avg) { fj_put(line, 0, "!          "); return; }
    *held = *held < 400 ? *held + 1 : 400;
    if ((uint16_t)(limit + 2) >= *held) { fj_put(line, 0, "!          "); return; }
    uint16_t v = (uint16_t)(avg - thr) / 3;
    char t[24];
    snprintf(t, sizeof t, "!      -%u", v > 999 ? 999 : v);
    fj_put(line, 0, t);
}
/* UP view 1: the raw sum. */
static inline void fj_view_sum(char line[16], uint16_t avg)
{
    char t[8];
    memset(line, ' ', 16);
    snprintf(t, sizeof t, "%u", avg);
    fj_put(line, 2, t);
}
/* UP view 2: (reference - drop) / 13 for the three windows. */
static inline void fj_view_abc(char line[16], const uint16_t ref[3], const uint16_t drop[3])
{
    char t[8];
    memset(line, ' ', 16);
    for (uint8_t j = 0; j < 3; j++) {
        snprintf(t, sizeof t, "%u", (unsigned)((uint16_t)(ref[j] - drop[j]) / 13));
        fj_put(line, 2 + 5 * j, t);
    }
}
#endif
