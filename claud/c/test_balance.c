#include <stdio.h>
#include <string.h>
#include "fj_balance.h"
/* echo delay offset screen[16] table[100] | before: 110 values | after: 110 values
 * state order: thr idx wait iron iron_hi held header y175 m619 m61a ring[1..100] */
static void load(fj_balance_t *s, const unsigned *v)
{
    s->base.thr=v[0]; s->base.idx=v[1]; s->base.wait=v[2]; s->iron=v[3]; s->iron_hi=v[4];
    s->held=v[5]; s->header=v[6]; s->y175=v[7]; s->m619=v[8]; s->m61a=v[9];
    for (int i=1;i<=100;i++) s->base.ring[i]=v[9+i];
}
int main(void)
{
    unsigned echo, delay, off, txt[16], x, b[110], a[110]; uint16_t t[100];
    int ok=0, bad=0, fail=0, cleared=0;
    while (scanf("%u %u %u", &echo, &delay, &off) == 3) {
        for (int i=0;i<16;i++) if (scanf("%u",&txt[i])!=1) return 2;
        for (int i=0;i<100;i++) { if (scanf("%u",&x)!=1) return 2; t[i]=x; }
        for (int i=0;i<110;i++) if (scanf("%u",&b[i])!=1) return 2;
        for (int i=0;i<110;i++) if (scanf("%u",&a[i])!=1) return 2;
        fj_balance_t s, want; memset(&s,0,sizeof s); memset(&want,0,sizeof want);
        load(&s,b); load(&want,a);
        uint8_t good = fj_balance(&s,t) == (echo != 0);
        if (!echo) fail++; else {
            char line[16]; fj_delay_line(line,s.delay,(int8_t)off);
            for (int i=0;i<16;i++) good &= (unsigned char)line[i]==txt[i];
            good &= s.delay == delay; if (b[0]) cleared++; }
        good &= s.echo==echo && s.base.thr==want.base.thr && s.base.idx==want.base.idx
             && s.base.wait==want.base.wait && s.iron==want.iron && s.iron_hi==want.iron_hi
             && s.held==want.held && s.header==want.header && s.y175==want.y175
             && s.m619==want.m619 && s.m61a==want.m61a
             && !memcmp(&s.base.ring[1], &want.base.ring[1], 100*sizeof(uint16_t));
        good ? ok++ : bad++;
    }
    printf("balances ok %d, mismatch %d (coil error cases %d, baseline cleared %d)\n",ok,bad,fail,cleared);
    return bad != 0;
}
