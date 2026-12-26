/* Target audio of x3 3.35 FULL: flash 0x3564..0x37BE (tone), 0x37E0..0x3A36
 * (background tone) and 0x2A6E..0x2AB8 (per-pulse glide, sounds 9/10). */
#ifndef FJ_AUDIO_H
#define FJ_AUDIO_H
#include <stdint.h>
#include <math.h>
typedef struct {
    /* registers and RAM the code writes */
    uint8_t tccr2a, tccr2b, ocr2a, ocr0a;
    uint8_t scratch;  /* 0x062B */
    uint8_t prev;     /* Y+0x16E: last glide pitch */
    int16_t diff;     /* Y+0:Y+1 */
    uint8_t cnt;      /* Y+0x173 */
} fj_audio_t;
typedef struct {
    uint16_t sig;     /* 0x053F: target present */
    uint16_t mag;     /* 0x053D */
    uint16_t level;   /* Y+0x16C */
    uint16_t period;  /* r5:r4 */
    uint8_t iron;     /* r19: FE flag */
    uint8_t mode;     /* 0x0654: sound 1..12 */
    uint8_t voice;    /* 0x063F: non-zero = target sound, zero = background tone only */
    uint8_t hum;      /* 0x063E */
    uint8_t base;     /* 0x0625 */
    uint8_t neg;      /* r17 */
    uint8_t id;       /* Y+0x16F */
} fj_audio_in_t;

static inline void fj_tone(fj_audio_t *a, const fj_audio_in_t *in)
{
    if (!in->sig || in->iron || !in->voice || in->level < 145) {
        a->tccr2a = a->tccr2b = 0;
        a->prev = 0;
        return;
    }
    uint8_t m = in->mode;
    if ((int8_t)m >= 9) {
        a->tccr2a = 0x42; a->tccr2b = 5;
        if (m == 9 || m == 10) {
            uint8_t v = (uint8_t)((float)logf((float)(uint16_t)(in->mag / 3)) * 21.0f);
            if (m == 10) a->scratch = v < 191 ? (uint8_t)(255 - v) : 64;
            else         a->scratch = v < 191 ? (uint8_t)(v + 64) : 255;
            if (a->prev) {
                a->diff = (int16_t)(a->scratch - a->ocr2a);
                a->scratch = (uint8_t)(a->ocr2a + a->diff / 14);
            } else a->diff = 0;
            a->ocr2a = a->scratch;
            a->prev = a->scratch;
        } else if (m == 11) {
            a->ocr2a = in->id ? (uint8_t)(2 * in->id + 57) : 57;
        } else if (m == 12) {
            a->ocr2a = in->id ? (uint8_t)(255 - (uint8_t)(2 * in->id)) : 255;
        }
        return;
    }
    uint16_t x = (uint16_t)(in->mag - in->neg);
    a->scratch = (uint8_t)((x < 150 ? x / 10 : 15) + in->base);
    a->ocr2a = a->scratch < 45 ? a->scratch : 45;
    a->tccr2a = 0x83;
    uint8_t b = a->tccr2b;
    switch (m) {
    case 1: b = 4; break;
    case 2: b = 5; break;
    case 3: b = 6; break;
    case 4: b = b == 4 ? 5 : 4; break;
    case 5: b = b == 5 ? 6 : 5; break;
    case 6: b = b == 4 ? 6 : 4; break;
    case 7: b = b == 4 ? 5 : b == 5 ? 6 : 4; break;
    case 8: b = in->mag >= 1501 ? 6 : in->mag >= 151 ? 5 : 4; break;
    }
    a->tccr2b = b;
}
static inline void fj_hum(fj_audio_t *a, const fj_audio_in_t *in)
{
    if (in->level < 145 || in->voice || !in->hum) return;
    uint8_t steady = (uint8_t)((int8_t)in->hum * 14 + 0x72);
    if (!in->sig || in->iron) { a->ocr0a = steady; return; }
    a->cnt++;
    if (a->cnt >= in->period / 150) {
        a->ocr0a = a->ocr0a == 0x7F ? 0xA9 : 0x7F;
        a->cnt = 0;
    }
}
static inline void fj_glide(fj_audio_t *a, const fj_audio_in_t *in, uint8_t pulse)
{
    if (!in->sig || (in->mode != 9 && in->mode != 10) || !in->voice || in->iron) return;
    a->ocr2a = (uint8_t)((int16_t)(a->diff * (uint8_t)(pulse + 1)) / 14 + a->prev);
}
#endif
