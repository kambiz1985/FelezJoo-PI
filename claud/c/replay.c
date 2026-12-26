#include <stdio.h>
#include <string.h>
#include "fj_base.h"
/* trace line: avg r17 mode iron hold thr idx wait ring[128] ; state BEFORE the update */
int main(void)
{
    fj_base_t b; unsigned v[8], p[8]; int have = 0, ok = 0, bad = 0, chg = 0;
    memset(&b, 0, sizeof b);
    while (scanf("%u %u %u %u %u %u %u %u", v,v+1,v+2,v+3,v+4,v+5,v+6,v+7) == 8) {
        unsigned r[128]; for (int i = 0; i < 128; i++) if (scanf("%u", r+i) != 1) return 2;
        if (have) {
            int same = b.thr == v[5] && b.idx == v[6] && b.wait == v[7];
            for (int i = 1; i <= 50; i++) same &= b.ring[i] == r[i];
            same ? ok++ : bad++; if (v[5] != p[5]) chg++;
        }
        for (int i = 0; i < 128; i++) b.ring[i] = r[i];
        b.thr = v[5]; b.idx = v[6]; b.wait = v[7];
        fj_base_update(&b, v[0], v[1], v[2], v[3]);
        memcpy(p, v, sizeof v); have = 1;
    }
    printf("frames ok %d, mismatch %d, frames where thr changed %d\n", ok, bad, chg);
    return bad != 0;
}
