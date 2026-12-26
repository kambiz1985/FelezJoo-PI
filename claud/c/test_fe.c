#include <stdio.h>
#include <string.h>
#include "fj_fe.h"
/* a b c e ratio_bits id k busy frames count | count_after shown label value sign */
int main(void)
{
    unsigned a,b,c,e,bits,id,k,busy,fr,cnt,after,shown,label,val,sign;
    int ok=0,bad=0,sh=0,lab[3]={0};
    while (scanf("%u %u %u %u %u %u %u %u %u %u %u %u %u %u %u",
           &a,&b,&c,&e,&bits,&id,&k,&busy,&fr,&cnt,&after,&shown,&label,&val,&sign)==15) {
        float ratio; uint32_t u=bits; memcpy(&ratio,&u,4);
        uint8_t n=cnt; fj_fe_t r=fj_fe(a,b,c,e,ratio,id,k,busy,fr,&n);
        int good = n==after && r.shown==shown;
        if (good && shown) { good = r.label==label && r.value==val && (unsigned)r.sign==sign; sh++; lab[label]++; }
        good ? ok++ : bad++;
    }
    printf("frames ok %d, mismatch %d; printed %d (FE %d, NON-FE %d, FERRO %d)\n",ok,bad,sh,lab[0],lab[1],lab[2]);
    return bad!=0;
}
