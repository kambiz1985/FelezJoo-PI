#include <stdio.h>
#include "fj_menu.h"
/* "N" + 11 values starts a walk. Then: key | 32 character codes */
int main(void)
{
    fj_menu_t m; int ok=0,bad=0; char tag[4];
    while (scanf("%3s", tag)==1) {
        if (tag[0]=='N') {
            unsigned v[11]; for (int i=0;i<11;i++) if (scanf("%u",&v[i])!=1) return 2;
            for (int i=0;i<11;i++) m.v[i]=v[i];
            m.cursor=0; m.row=0; continue;
        }
        int key = tag[0]-'0', e, good=1; char l[32];
        if (key<4) fj_menu_key(&m,key);
        fj_menu_screen(&m,l,l+16);
        for (int i=0;i<32;i++) { if (scanf("%d",&e)!=1) return 2; good &= (unsigned char)l[i]==e; }
        good?ok++:bad++;
    }
    printf("screens ok %d, mismatch %d\n",ok,bad);
    return bad!=0;
}
