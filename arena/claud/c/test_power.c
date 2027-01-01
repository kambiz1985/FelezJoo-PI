#include <stdio.h>
#include "fj_power.h"
/* "A": adc dv     "P": dv old volume flag_before state beep */
int main(void)
{
    char t; int aok=0,abad=0,ok=0,bad=0,n[3]={0},beeps=0;
    while (scanf(" %c",&t)==1) {
        unsigned a,b,c,d,e,f;
        if (t=='A') { if (scanf("%u %u",&a,&b)!=2) return 2; fj_batt_dv(a)==b?aok++:abad++; }
        else { if (scanf("%u %u %u %u %u %u",&a,&b,&c,&d,&e,&f)!=6) return 2;
            uint16_t flag=d; int good = fj_power(a,b)==e; good &= fj_power_beep(a,c,&flag)==f;
            good?ok++:bad++; n[e]++; beeps+=f; }
    }
    printf("voltage ok %d bad %d ; frames ok %d bad %d (normal %d, low %d, off %d, beeps %d)\n",aok,abad,ok,bad,n[0],n[1],n[2],beeps);
    return abad||bad;
}
