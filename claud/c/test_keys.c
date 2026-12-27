#include <stdio.h>
#include "fj_keys.h"
/* "S": sens first i right left | sens_after i_after   "T": sens r17   "V": view | view_after */
int main(void)
{
    char t; int ok=0,bad=0,vok=0,vbad=0,tok=0,tbad=0;
    while (scanf(" %c",&t)==1) {
        int a,f,i,r,l,sa,ia;
        if (t=='S') { if (scanf("%d %d %d %d %d %d %d",&a,&f,&i,&r,&l,&sa,&ia)!=7) return 2;
            fj_sens_t k={a,i,f}; fj_sens_step(&k,r,l); (k.sens==sa && k.i==ia)?ok++:bad++; }
        else if (t=='T') { if (scanf("%d %d",&a,&sa)!=2) return 2; fj_sens_threshold(a)==sa?tok++:tbad++; }
        else { if (scanf("%d %d",&a,&sa)!=2) return 2; fj_view_next(a)==sa?vok++:vbad++; }
    }
    printf("sensitivity passes ok %d bad %d ; view ok %d bad %d ; threshold ok %d bad %d\n",ok,bad,vok,vbad,tok,tbad);
    return bad||vbad||tbad;
}
