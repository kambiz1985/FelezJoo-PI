/* gcc test_fj_id.c -o t && ./t  : values read from the original in avr8js */
#include <stdio.h>
#include "fj_id.h"
int main(void)
{
    const uint16_t v[][3] = {{22,96,22},{113,257,43},{274,440,62},{416,570,72},{743,821,90}};
    int fail = 0;
    for (int i = 0; i < 5; i++)
        if (fj_target_id(v[i][0], v[i][1]) != v[i][2]) fail++;
    printf("%d/5 passed\n", 5 - fail);
    return fail;
}
