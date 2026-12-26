#include <stdio.h>
#include "fj_echo.h"
/* line: expected t[0..99] */
int main(void)
{
    unsigned e, x; uint16_t t[100]; int ok = 0, bad = 0;
    while (scanf("%u", &e) == 1) {
        for (int i = 0; i < 100; i++) { if (scanf("%u", &x) != 1) return 2; t[i] = x; }
        fj_echo(t) == e ? ok++ : bad++;
    }
    printf("cases ok %d, mismatch %d\n", ok, bad);
    return bad != 0;
}
