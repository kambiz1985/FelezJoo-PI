/* DOWN key balance of x3 3.35 FULL: main loop 0x4476 calls 0x858.
 * The scan and the Delay value are the start-up ones (fj_echo, fj_delay). */
#ifndef FJ_BALANCE_H
#define FJ_BALANCE_H
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "fj_base.h"
#include "fj_echo.h"
#include "fj_echo_delay.h"
typedef struct {
    fj_base_t base;            /* thr r11:r10, ring 0x054D, idx 0x062A, wait 0x0624 */
    uint8_t iron, iron_hi;     /* 0x061B, 0x061C */
    uint16_t held;             /* Y+40 */
    uint8_t header, y175;      /* Y+0x172, Y+0x175 */
    uint8_t m619, m61a;        /* 0x0619, 0x061A */
    uint8_t echo, delay;       /* 0x0620, 0x062B */
} fj_balance_t;
/* t: table at 0x046F after the 14 start-up phases. Returns 0 on "Coil Error". */
static inline uint8_t fj_balance(fj_balance_t *s, const uint16_t *t)
{
    s->echo = fj_echo(t);
    if (s->echo) {             /* 0x0D8E..0x0DD4 */
        s->delay = fj_delay(s->echo);
        s->base.thr = 0;
        for (uint8_t i = 1; i <= 100; i++) s->base.ring[i] = 0;
        s->base.idx = s->base.wait = 0;
        s->iron = s->iron_hi = 0;
    }
    /* after return, 0x447E..0x449A: done in both cases */
    s->held = 0;
    s->header = s->y175 = 0;
    s->m619 = s->m61a = 0;
    return s->echo != 0;
}
/* Second LCD line after a good scan, flash format at 0x02F3. */
static inline void fj_delay_line(char line[16], uint8_t delay, int8_t offset)
{
    char t[24];
    int n = snprintf(t, sizeof t, "    %u (+%u)", delay, (unsigned)(uint16_t)offset);
    memset(line, ' ', 16);
    memcpy(line, t, n < 16 ? n : 16);
}
#endif
