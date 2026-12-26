/* Auto delay / coil check of x3 3.35 FULL, flash 0x0BCC..0x0C98.
 * t[] is the start-up table at RAM 0x046F.
 * Returns the value stored at 0x0620; 0 means "Coil Error". */
#ifndef FJ_ECHO_H
#define FJ_ECHO_H
#include <stdint.h>
static inline uint8_t fj_echo(const uint16_t *t)
{
    for (uint8_t p = 4; p < 99; p++) {
        uint16_t v = t[p - 2];
        if (v < 31 || v >= 400) continue;
        /* unsigned on purpose: a falling step wraps and passes, as in the original */
        if ((uint16_t)(t[p] - t[p - 1]) < 11) continue;
        if ((uint16_t)(t[p - 1] - t[p - 2]) < 11) continue;
        return p - 2;
    }
    return 0;
}
#endif
