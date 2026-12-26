#include <stdio.h>
#include "fj_screens.h"
/* kind, inputs, 16 character codes */
int main(void)
{
    char k, line[16]; int ok[5]={0}, bad[5]={0}, idle[3]={0};
    const char *names = "SBLVA";
    while (scanf(" %c", &k) == 1) {
        int idx = (int)(strchr(names, k) - names), v[8], e, good = 1;
        int n = k=='S'?5 : k=='B'?1 : k=='L'?6 : k=='V'?1 : 6;
        for (int i=0;i<n;i++) if (scanf("%d",&v[i])!=1) return 2;
        if (k=='S') fj_status(line,v[0],v[1],(int8_t)v[2],v[3],v[4]);
        else if (k=='B') { memset(line,' ',16); fj_battery(line,v[0]); }
        else if (k=='L') { uint16_t h=v[4]; fj_idle(line,v[0],v[1],v[2],v[3],&h,v[5]);
                           idle[line[0]=='_'?0 : line[7]=='-'?2 : 1]++; }
        else if (k=='V') fj_view_sum(line,v[0]);
        else { uint16_t r[3]={v[0],v[1],v[2]}, d[3]={v[3],v[4],v[5]}; fj_view_abc(line,r,d); }
        for (int i=0;i<16;i++) { if (scanf("%d",&e)!=1) return 2; good &= (unsigned char)line[i]==e; }
        good ? ok[idx]++ : bad[idx]++;
    }
    for (int i=0;i<5;i++) printf("%c ok %d bad %d ; ", names[i], ok[i], bad[i]);
    printf("\nidle states: '_' %d, '!' %d, '!-N' %d\n", idle[0], idle[1], idle[2]);
    return bad[0]||bad[1]||bad[2]||bad[3]||bad[4];
}
