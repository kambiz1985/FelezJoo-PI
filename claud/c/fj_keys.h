/* Main-screen keys of x3 3.35 FULL.
 * LEFT/RIGHT: flash 0x4170..0x42C8 (sensitivity). UP: 0x3BB6..0x3BD6.
 * OK (PB5) calls the menu at 0x1034; DOWN (PC2) re-balances (routine at 0x858). */
#ifndef FJ_KEYS_H
#define FJ_KEYS_H
#include <stdint.h>
typedef struct { uint8_t sens, i, first; } fj_sens_t; /* RAM 0x627, 0x61F, 0x62B */
static inline void fj_sens_start(fj_sens_t *k, uint8_t right_down, uint8_t left_down)
{
    (void)left_down;
    k->first = right_down ? 1 : 2;   /* RIGHT has priority */
    k->i = 0;
}
/* One pass of the repeat loop (about 175 ms); returns 0 when the loop ends.
 * The first key counts even if already released. */
static inline uint8_t fj_sens_step(fj_sens_t *k, uint8_t right_down, uint8_t left_down)
{
    if (k->i >= 9) return 0;
    if ((right_down || k->first == 1) && k->sens < 20) { k->sens++; k->i = 1; }
    if ((left_down || k->first == 2) && k->sens >= 2)  { k->sens--; k->i = 1; }
    k->first = 0;
    k->i++;
    return 1;
}
/* r17 for sensitivity 1..20 (flash table at 0x004D). */
static inline uint8_t fj_sens_threshold(uint8_t sens)
{
    static const uint8_t t[20] = {205,175,150,130,115,100,85,70,56,46,36,30,25,21,18,15,12,9,6,3};
    return t[sens - 1];
}
static inline uint8_t fj_view_next(uint8_t view) { return view < 2 ? view + 1 : 0; }
#endif
