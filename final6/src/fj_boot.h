#ifndef FJ_BOOT_H
#define FJ_BOOT_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>
#ifndef FJ_BPAD
#define FJ_BPAD 12
#define FJ_BNOPS 3
#endif
#define FJ_BSTR2(x) #x
#define FJ_BSTR(x) FJ_BSTR2(x)
__asm__(".equ FJ_BPAD, " FJ_BSTR(FJ_BPAD) "\n.equ FJ_BNOPS, " FJ_BSTR(FJ_BNOPS) "\n");
extern uint16_t fj_btbl[100];
/* [0x0549]: the EEPROM settings word 4 (latched at 0x20A0), later reused by the
 * boot self-test as its verdict: 0x095D = "flash above 0x7000 is not blank". */
extern uint16_t fj_marker;
/* 0x0914..0x0924 taken: the self-test failed, so win0 is forced to 102. */
extern uint8_t  fj_boot_bad;
void fj_boot_selftest(void);
void fj_boot_acquire(void);
#ifdef __cplusplus
}
#endif

#endif
