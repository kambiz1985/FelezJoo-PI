/* Target ID of x3 3.35 FULL: trunc(100*A/B), limited to 99.
 * Source: manus/AUDIT_REPORT.md, claim A1. */
#ifndef FJ_ID_H
#define FJ_ID_H
#include <stdint.h>
static inline uint8_t fj_target_id(uint16_t a, uint16_t b)
{
    if (b == 0) return 0;   /* assumption: not observed in the original */
    uint32_t id = 100UL * a / b;
    return id > 99 ? 99 : (uint8_t)id;
}
#endif
