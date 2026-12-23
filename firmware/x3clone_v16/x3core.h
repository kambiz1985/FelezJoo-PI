/*
 * x3core.h - pure integer core of the x3clone classifier.
 * No AVR dependencies, so the same code is compiled into the firmware and
 * into the host test (test_core.c).  Tags match CLASSIFIER_SPEC.md.
 */
#ifndef X3CORE_H
#define X3CORE_H

#include <stdint.h>

#define ID_CLAMP      99u
#define MAG_CLAMP     999u
#define R17_HIT       18u
#define HITFRAMES_MAX 144u
#define HITFRAMES_ACC 8u

/* [P] matches 0x5170: 32 iterations, shift/subtract, integer only. */
static inline uint16_t isqrt32(uint32_t n)
{
    uint32_t rem = n, root = 0, bit = 1UL << 30;
    while (bit > rem) bit >>= 2;
    while (bit) {
        if (rem >= root + bit) { rem -= root + bit; root = (root >> 1) + bit; }
        else root >>= 1;
        bit >>= 2;
    }
    return (uint16_t)root;
}

/* [P] ID = min(trunc(100*A/B), 99); B == 0 -> 0, no crash. */
static inline uint16_t compute_id(uint16_t A, uint16_t B)
{
    if (B == 0) return 0;
    uint32_t v = (100UL * (uint32_t)A) / (uint32_t)B;
    return (v > ID_CLAMP) ? ID_CLAMP : (uint16_t)v;
}

/* [P] magnitude = (sum - thr) / 3, clamped to 999. */
static inline uint16_t compute_magnitude(uint16_t sum, uint16_t thr)
{
    if (sum <= thr) return 0;
    uint16_t m = (uint16_t)((sum - thr) / 3u);
    return (m > MAG_CLAMP) ? MAG_CLAMP : m;
}

/* [P] detection at 0x2CBC..0x2D22 */
static inline uint8_t detect(uint16_t sum, uint16_t thr, uint8_t *hit_frames)
{
    uint8_t hit = ((int16_t)thr - (int16_t)sum) >= (int16_t)R17_HIT;
    if (hit) { if (*hit_frames < HITFRAMES_MAX) (*hit_frames)++; }
    else *hit_frames = 0;
    if (*hit_frames > HITFRAMES_ACC) return 1;
    if (*hit_frames >= 2 && (uint16_t)(sum + 150u + 3u * R17_HIT) < thr) return 1;
    return 0;
}

#endif
