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
void fj_boot_acquire(void);
#ifdef __cplusplus
}
#endif

#endif
