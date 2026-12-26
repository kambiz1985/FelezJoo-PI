#include <stdio.h>
#include "fj_lcd.h"
/* "B": mag neg h0 h1 h2 idx full | 16 codes     "I": id label value sign | 16 codes */
int main(void)
{
    char k, line[16]; int ok[2]={0}, bad[2]={0}, lab[3]={0};
    while (scanf(" %c", &k) == 1) {
        int v[7], e, good = 1, n = k=='B' ? 7 : 4;
        for (int i=0;i<n;i++) if (scanf("%d",&v[i])!=1) return 2;
        if (k=='B') { uint16_t h[3]={v[2],v[3],v[4]}; uint8_t idx=v[5];
                      fj_line_bar(line,v[0],v[1],h,&idx,(char)v[6]); }
        else { fj_fe_t fe={1,v[1],v[2],(char)v[3]}; fj_line_id(line,v[0],&fe); lab[v[1]]++; }
        for (int i=0;i<16;i++) { if (scanf("%d",&e)!=1) return 2; good &= (unsigned char)line[i]==e; }
        good ? ok[k=='I']++ : bad[k=='I']++;
    }
    printf("bar line ok %d bad %d ; id line ok %d bad %d (FE %d NON-FE %d FERRO %d)\n",ok[0],bad[0],ok[1],bad[1],lab[0],lab[1],lab[2]);
    return bad[0]||bad[1];
}
