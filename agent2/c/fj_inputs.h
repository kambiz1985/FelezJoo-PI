/* Inputs of the ID / FE math of x3 3.35 FULL.
 * Signal path: flash 0x2D8A..0x306A. Reference path: 0x3F4E..0x414C. */
#ifndef FJ_INPUTS_H
#define FJ_INPUTS_H
#include <stdint.h>
/* Three window sums of the sample table at 0x046F (words 0.., 18.., 36..). */
static inline void fj_sums(const uint16_t *t, uint16_t s[3])
{
    for (uint8_t j = 0; j < 3; j++) {
        s[j] = 0;
        for (uint8_t i = 0; i < 12; i++) s[j] += t[18 * j + i];
    }
}
/* Mean of the entries before the first zero; *n returns their count. */
static inline uint16_t fj_mean(const uint16_t *ring, uint8_t len, uint8_t *n)
{
    uint32_t sum = 0;
    uint8_t i = 0;
    while (i < len && ring[i]) sum += ring[i++];
    *n = i;
    return i ? (uint16_t)(sum / i) : 0xFFFF;
}
/* Signal drop below the reference; all zero unless all three windows drop.
 * Returns 0 when the frame must not enter the 20-deep history. */
static inline uint8_t fj_drop(const uint16_t ref[3], const uint16_t s[3], uint16_t d[3])
{
    uint8_t below = s[0] < ref[0] && s[1] < ref[1] && s[2] < ref[2];
    for (uint8_t j = 0; j < 3; j++) d[j] = below ? ref[j] - s[j] : 0;
    return d[0] > 0 && d[0] < 1500;
}
#endif
/* Use: c = mean(d0), a = mean(d1), ratio = mean(d2)/a, b = ref0, e = ref1. */
