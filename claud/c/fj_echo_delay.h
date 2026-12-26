/* Start-up of x3 3.35 FULL: sample timing (flash 0x08E0..0x0BCA)
 * and Delay value (flash 0x0D1A..0x0D48). */
#ifndef FJ_ECHO_DELAY_H
#define FJ_ECHO_DELAY_H
#include <stdint.h>
/* 14 phases (1..14), 7 samples each; word index in the table at RAM 0x046F. */
static inline uint8_t fj_boot_index(uint8_t phase, uint8_t k) { return phase + 14 * k; }
/* S/H time after pulse off in 0.05 us cycles. */
static inline uint16_t fj_boot_sh_cycles(uint8_t phase, uint8_t k)
{
    return 87 + 32 * (phase - 1) + (k ? 428 + 432 * (k - 1) : 0);
}
/* Result goes to RAM 0x062B; valid for echo != 0. */
static inline uint8_t fj_delay(uint8_t echo) { return (uint8_t)(echo * 1.6f + 3.7f); }
#endif
