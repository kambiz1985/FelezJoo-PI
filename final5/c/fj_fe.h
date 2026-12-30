/* FE value, sign and label of x3 3.35 FULL, flash 0x31E0..0x342C. */
#ifndef FJ_FE_H
#define FJ_FE_H
#include <stdint.h>
#include <math.h>
enum { FJ_FE, FJ_NONFE, FJ_FERRO };
typedef struct { uint8_t shown, label, value; char sign; } fj_fe_t;

/* a,b,c,e: 16-bit frame values (RAM Y+0x168, Y+50, Y+0x16A, Y+48)
 * ratio: the float behind ID (ID = trunc(100*ratio)), id: that byte
 * k: setting at RAM 0x0642, busy: RAM 0x0626, frames: target frame counter
 * count: hysteresis counter (Y+0x170), updated on every call */
static inline fj_fe_t fj_fe(uint16_t a, uint16_t b, uint16_t c, uint16_t e,
                            float ratio, uint8_t id, uint8_t k,
                            uint8_t busy, uint8_t frames, uint8_t *count)
{
    fj_fe_t r;
    float s = (float)logf(((float)a * (float)b) / ((float)c * (float)e)) + 0.65f;
    float x = s - (float)logf(ratio) * 0.769f;
    x = x - (float)k * 0.03f;
    uint8_t neg = signbit(x) != 0;
    r.sign = neg ? '-' : '+';
    if (neg) x = k ? -x : 0.0f;

    uint8_t iron = k && neg && id >= 25 && id < 74;
    if (iron) *count = *count < 4 ? *count + 1 : 4;
    else      *count = *count >= 2 ? *count - 2 : 0;

    r.shown = frames >= 3 && busy == 0;
    uint16_t v = (uint16_t)(x * 100.0f);
    r.value = v < 100 ? (uint8_t)v : 99;
    r.label = (frames >= 3 && *count >= 3) ? FJ_FE : FJ_NONFE;
    if (!k) { r.label = FJ_FERRO; r.value = 99 - r.value; r.sign = ' '; }
    return r;
}
#endif
