/* Host test for the pure core.  Values come from the oracle traces
 * (CLASSIFIER_SPEC.md): A/B logged at runtime, ID printed by the original. */
#include <stdio.h>
#include <assert.h>
#include "x3core.h"

static const struct { unsigned tau, A, B, id; } K[] = {
    { 20,   22,  96, 22 },
    { 35,  113, 257, 43 },
    { 45,  182, 340, 53 },   /* held out */
    { 60,  274, 440, 62 },
    { 90,  416, 570, 72 },
    {120,  512, 649, 78 },   /* held out */
    {200,  657, 759, 86 },   /* held out */
    {300,  743, 821, 90 },
};

int main(void)
{
    int n = 0;

    for (unsigned i = 0; i < sizeof K / sizeof K[0]; i++) {
        uint16_t got = compute_id((uint16_t)K[i].A, (uint16_t)K[i].B);
        if (got != K[i].id) {
            printf("FAIL tau %u: A=%u B=%u id=%u want %u\n",
                   K[i].tau, K[i].A, K[i].B, got, K[i].id);
            return 1;
        }
        n++;
    }

    /* isqrt against exact squares */
    assert(isqrt32(0) == 0);
    assert(isqrt32(1) == 1);
    assert(isqrt32(99) == 9);
    assert(isqrt32(100) == 10);
    assert(isqrt32(65535) == 255);
    assert(isqrt32(1024) == 32);
    assert(isqrt32(4000000UL) == 2000);
    n += 7;

    /* clamp and B == 0 */
    assert(compute_id(1000, 1000) == 99);
    assert(compute_id(2000, 1000) == 99);
    assert(compute_id(0, 0) == 0);
    n += 3;

    /* magnitude */
    assert(compute_magnitude(300, 300) == 0);
    assert(compute_magnitude(330, 300) == 10);
    assert(compute_magnitude(60000, 0) == 999);
    n += 3;

    /* detection: alert needs sum > thr + 7 */
    {
        uint8_t hf = 0;
        assert(detect(400, 300, &hf) == 0);
        assert(detect(200, 300, &hf) == 0);
        assert(hf == 1);
        for (int i = 0; i < 10; i++) detect(200, 300, &hf);
        assert(hf > HITFRAMES_ACC);
        assert(detect(200, 300, &hf) == 1);
        n += 4;
    }

    printf("core: %d assertions passed\n", n);
    return 0;
}
