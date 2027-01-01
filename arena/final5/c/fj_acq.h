#ifndef FJ_ACQ_H
#define FJ_ACQ_H
#include <stdint.h>
#define FJ_PHASES 14
#define FJ_SAMPLES 5
/* Buffer at RAM 0x046F in the original: 70 raw ADC words. */
static inline uint8_t fj_index(uint8_t phase, uint8_t k) { return phase + FJ_PHASES * k; }
/* Sample-and-hold time after pulse off, in 0.05 us CPU cycles (20 MHz).
 * Measured with echo = 5, pulse 160 us, 200 Hz. */
static inline uint16_t fj_sh_cycles(uint8_t phase, uint8_t k)
{
    static const uint16_t c[FJ_SAMPLES] = {0, 428, 860, 1292, 1724};
    return 215 + 32 * phase + c[k];
}
#endif
