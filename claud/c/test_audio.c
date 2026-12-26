#include <stdio.h>
#include "fj_audio.h"
/* kind(1 tone,2 hum,3 glide) pulse | 11 inputs | 8 state before | 8 state after */
int main(void)
{
    int k, p, v[11], s[8], e[8], ok[4]={0}, bad[4]={0}, seen[13]={0};
    while (scanf("%d %d", &k, &p) == 2) {
        for (int i=0;i<11;i++) if (scanf("%d",&v[i])!=1) return 2;
        for (int i=0;i<8;i++) if (scanf("%d",&s[i])!=1) return 2;
        for (int i=0;i<8;i++) if (scanf("%d",&e[i])!=1) return 2;
        fj_audio_in_t in={v[0],v[1],v[2],v[3],v[4],v[5],v[6],v[7],v[8],v[9],v[10]};
        fj_audio_t a={s[0],s[1],s[2],s[3],s[4],s[5],(int16_t)s[6],s[7]};
        if (k==1) { fj_tone(&a,&in); if (in.sig && !in.iron && in.voice && in.level>=145 && in.mode<13) seen[in.mode]++; }
        else if (k==2) fj_hum(&a,&in); else fj_glide(&a,&in,p);
        int g[8]={a.tccr2a,a.tccr2b,a.ocr2a,a.ocr0a,a.scratch,a.prev,(uint16_t)a.diff,a.cnt}, good=1;
        for (int i=0;i<8;i++) good&=g[i]==e[i];
        good?ok[k]++:bad[k]++;
    }
    printf("tone ok %d bad %d ; hum ok %d bad %d ; glide ok %d bad %d\nactive frames per sound 1..12:",ok[1],bad[1],ok[2],bad[2],ok[3],bad[3]);
    for(int m=1;m<=12;m++) printf(" %d",seen[m]);
    puts(""); return bad[1]||bad[2]||bad[3];
}
