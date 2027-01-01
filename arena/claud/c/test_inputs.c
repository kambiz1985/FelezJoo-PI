#include <stdio.h>
#include "fj_inputs.h"
/* "R": table[48] idx ring[3][30] | b e f
 * "S": table[48] ref[3] idx ring[3][20] | c a n3 n */
static int rd(uint16_t *p, int n){unsigned x;for(int i=0;i<n;i++){if(scanf("%u",&x)!=1)return 0;p[i]=x;}return 1;}
int main(void)
{
    char k; int ok[2]={0}, bad[2]={0};
    while (scanf(" %c",&k)==1) {
        uint16_t t[48], s[3], ref[3], d[3], h[3][30], out[4], idx; uint8_t n; int good=1;
        int len = k=='R'?30:20;
        if(!rd(t,48)) return 2;
        if(k=='S' && !rd(ref,3)) return 2;
        if(!rd(&idx,1)||!rd(h[0],len)||!rd(h[1],len)||!rd(h[2],len)||!rd(out,k=='R'?3:4)) return 2;
        fj_sums(t,s);
        if(k=='R'){ for(int j=0;j<3;j++){h[j][idx]=s[j]; good&=fj_mean(h[j],30,&n)==out[j];} }
        else { uint8_t push=fj_drop(ref,s,d);
               if(!push) continue;   /* original computes no means here */
               for(int j=0;j<3;j++){ h[j][idx]=d[j]; good&=fj_mean(h[j],20,&n)==out[j]; }
               fj_mean(h[0],20,&n); good&=n==out[3]; }
        good?ok[k=='S']++:bad[k=='S']++;
    }
    printf("reference ok %d bad %d ; signal ok %d bad %d\n",ok[0],bad[0],ok[1],bad[1]);
    return bad[0]||bad[1];
}
