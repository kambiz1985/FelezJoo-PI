/* Adaptive baseline of x3 3.35 FULL (flash 0x2B70..0x2CA0 and 0x3DE2..0x3EF6).
 * Call once per frame (14 pulses) with the smoothed window sum "avg". */
#ifndef FJ_BASE_H
#define FJ_BASE_H
#include <stdint.h>
typedef struct {
    uint16_t ring[128];  /* RAM 0x054D, entry 0 unused */
    uint16_t thr;        /* r11:r10 */
    uint8_t  idx;        /* 0x062A */
    uint8_t  wait;       /* 0x0624 */
} fj_base_t;

/* First five non-zero frames. */
static inline void fj_base_init(fj_base_t *b, uint16_t avg)
{
    for (uint8_t i = 1; i <= 5; i++)
        if (!b->ring[i]) { b->ring[i] = avg; break; }
    if (b->ring[5]) {
        uint32_t s = 0;
        for (uint8_t i = 1; i <= 5; i++) s += b->ring[i];
        b->thr = (uint16_t)(s / 5u - 1u);
        b->idx = 4;
    }
}
/* mode: RAM 0x0656, iron: 0x061B, neg_th: r17 */
static inline void fj_base_update(fj_base_t *b, uint16_t avg, uint8_t neg_th,
                                  uint8_t mode, uint16_t iron)
{
    if (!mode || (iron && b->ring[10]) || !b->thr) return;
    if (avg >= (uint16_t)(b->thr + neg_th) && b->wait != 4) {
        if (b->wait < 4) b->wait++; else b->wait = 4;
        return;
    }
    uint8_t n = (uint8_t)(mode * 10);
    b->idx = b->idx < n ? b->idx + 1 : 1;
    b->ring[b->idx] = avg;
    uint32_t s = 0;
    uint8_t i = 1;
    while (i <= n && b->ring[i]) s += b->ring[i++];
    if (i >= 6) b->thr = (uint16_t)(s / (uint8_t)(i - 1));
    b->wait = 0;
}
#endif
