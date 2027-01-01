#ifndef FJ_HW_H
#define FJ_HW_H
#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>
#ifndef FJ_PAD
#define FJ_PAD 10
#define FJ_NOPS 1
#endif
#define FJ_STR2(x) #x
#define FJ_STR(x) FJ_STR2(x)
__asm__(".global fj_delay698\n.equ FJ_PAD, " FJ_STR(FJ_PAD) "\n.equ FJ_NOPS, " FJ_STR(FJ_NOPS) "\n");
extern uint16_t fj_tbl[70], fj_pulse_us, fj_period_us;
extern uint8_t fj_echo_idx;
extern uint8_t fj_phase;
extern uint16_t fj_s[5];
void fj_frame(void);
void fj_delay_us(uint16_t us);   /* C entry of the 0x0698 delay */
#ifdef __cplusplus
}
#endif

#endif
