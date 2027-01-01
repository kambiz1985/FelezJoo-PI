/* Start-up / balance acquisition of x3 3.35 FULL (flash 0x0928..0x0BCA):
 * 14 phases x 7 samples, transcribed so that cycle counts match. */
#include <avr/io.h>
#include <stdint.h>
#include "fj_boot.h"

uint16_t fj_btbl[100];                 /* RAM 0x046F */
uint8_t  fj_bphase, fj_bblank;
uint16_t fj_blead, fj_bs[6];
extern uint16_t fj_pulse_us, fj_period_us;
extern uint16_t fj_s[5];

#define CONVERT \
"    lds r30, 0x7A\n    ori r30, 0x40\n    sts 0x7A, r30\n" \
"4:  lds r30, 0x7A\n    andi r30, 0x40\n    brne 4b\n"
#define STORE16(name) \
"    lds r30, 0x78\n    lds r31, 0x79\n    sts " name ", r30\n    sts " name "+1, r31\n"
/* copy one temporary into the next row of the table (Z += 14 words) */
#define PUT(off) \
"    adiw r30, 28\n    lds r24, fj_bs+" #off "\n    lds r25, fj_bs+" #off "+1\n" \
"    st Z, r24\n    std Z+1, r25\n"

__attribute__((naked)) void fj_boot_acquire(void)
{
__asm__ __volatile__(
"    push r8\n    push r9\n    push r12\n    push r13\n"
"    lds r8, fj_pulse_us\n    lds r9, fj_pulse_us+1\n"
"    ldi r30, 1\n    sts fj_bphase, r30\n"
"boot_top:\n"
"    ldi r30, 0\n    sts 0x7A, r30\n"
"    lds r30, fj_bphase\n    sts fj_bblank, r30\n"
"    ldi r30, 0xFF\n    ldi r31, 0x01\n    sub r30, r8\n    sbc r31, r9\n"
"    sts fj_blead, r30\n    sts fj_blead+1, r31\n"
"    sbis 0x0B, 6\n    rjmp .+4\n    cbi 0x0B, 6\n    rjmp .+2\n    sbi 0x0B, 6\n"
"    ldi r30, 0x85\n    sts 0x7A, r30\n"
     CONVERT
"    lds r26, fj_blead\n    lds r27, fj_blead+1\n    rcall fj_delay698\n"
"    cbi 0x05, 2\n"
"    movw r26, r8\n    rcall fj_delay698\n"
"    sbi 0x05, 2\n"
"    nop\n"
"    ldi r24, 5\n    ldi r25, 0\n8:  sbiw r24, 1\n    brne 8b\n"
"17: lds r30, fj_bblank\n    subi r30, 1\n    sts fj_bblank, r30\n"
"    cpi r30, 0\n    breq 9f\n    nop\n    nop\n"
"    ldi r24, 5\n    ldi r25, 0\n10: sbiw r24, 1\n    brne 10b\n    rjmp 17b\n"
"9:  ldi r30, 0\n    out 0x24, r30\n    out 0x25, r30\n"
     CONVERT "    lds r12, 0x78\n    lds r13, 0x79\n"
     CONVERT STORE16("fj_bs")
     CONVERT STORE16("fj_bs+2")
     CONVERT STORE16("fj_bs+4")
     CONVERT STORE16("fj_bs+6")
     CONVERT STORE16("fj_bs+8")
     CONVERT STORE16("fj_bs+10")
"    ldi r30, 0xA3\n    out 0x24, r30\n    ldi r30, 0x02\n    out 0x25, r30\n"
"    lds r30, fj_bphase\n    ldi r31, 0\n    lsl r30\n    rol r31\n"
"    subi r30, lo8(-(fj_btbl))\n    sbci r31, hi8(-(fj_btbl))\n"
"    st Z, r12\n    std Z+1, r13\n"
     PUT(0) PUT(2) PUT(4) PUT(6) PUT(8) PUT(10)
"    lds r26, fj_bphase\n    cpi r26, 14\n    brlo 11f\n    rjmp boot_done\n"
"11: ldi r24, lo8(FJ_BPAD)\n    ldi r25, hi8(FJ_BPAD)\n12: sbiw r24, 1\n    brne 12b\n"
"    .rept FJ_BNOPS\n    nop\n    .endr\n"
"    ldi r30, 15\n    sub r30, r26\n    sts fj_bblank, r30\n"
"    nop\n    ldi r24, 5\n    ldi r25, 0\n13: sbiw r24, 1\n    brne 13b\n"
"18: lds r30, fj_bblank\n    subi r30, 1\n    sts fj_bblank, r30\n"
"    cpi r30, 0\n    breq 14f\n    nop\n    nop\n"
"    ldi r24, 5\n    ldi r25, 0\n15: sbiw r24, 1\n    brne 15b\n    rjmp 18b\n"
"14: lds r26, fj_period_us\n    lds r27, fj_period_us+1\n    subi r26, 0xE4\n    sbci r27, 0x02\n"
"    rcall fj_delay698\n"
"    ldi r24, 2\n    ldi r25, 0\n16: sbiw r24, 1\n    brne 16b\n"
"    lds r30, fj_bphase\n    subi r30, 0xFF\n    sts fj_bphase, r30\n"
"    rjmp boot_top\n"
"boot_done:\n"
/* 0x0A4E / 0x0A70: the acquisition leaves its 5th and 6th sample in the
 * shared buffer words 0x053D (mag) and 0x053F (sig). */
"    lds r24, fj_bs+6\n    lds r25, fj_bs+7\n    sts fj_s+6, r24\n    sts fj_s+7, r25\n"
"    lds r24, fj_bs+8\n    lds r25, fj_bs+9\n    sts fj_s+8, r24\n    sts fj_s+9, r25\n"
"    pop r13\n    pop r12\n    pop r9\n    pop r8\n    ret\n");
}
