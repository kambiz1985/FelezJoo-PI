/* Search-mode acquisition of x3 3.35 FULL (flash 0x2854..0x2AEA, delay 0x0698),
 * transcribed instruction for instruction so that cycle counts match. */
#include <avr/io.h>
#include <stdint.h>
#include "fj_hw.h"

uint16_t fj_tbl[70];          /* RAM 0x046F in the original */
uint8_t  fj_echo_idx = 5;     /* 0x0620 */
uint16_t fj_pulse_us = 160;   /* r9:r8 */
uint16_t fj_period_us = 5000; /* r7:r6 = round(1e6 / frequency) */
uint8_t  fj_phase, fj_blank;  /* 0x061F, 0x0621 */
uint16_t fj_lead;             /* 0x0543 */
uint16_t fj_s[5];             /* 0x0537..0x053F: s[3] = 0x053D (mag), s[4] = 0x053F (sig) */
uint8_t  fj_darg[2];          /* argument slot of the delay routine */

/* 0x0698: delay(r27:r26) microseconds */
__asm__(
"    .section .text\n"
"fj_delay698:\n"
"    sts fj_darg+1, r27\n"
"    sts fj_darg, r26\n"
"    lds r30, fj_darg\n"
"    lds r31, fj_darg+1\n"
"    sbiw r30, 6\n"
"    sts fj_darg, r30\n"
"    sts fj_darg+1, r31\n"
"    nop\n"
"    ldi r24, 4\n    ldi r25, 0\n1:  sbiw r24, 1\n    brne 1b\n"
/* one block per bit of the remaining count */
".macro fjbit byte, mask, lo, hi\n"
"    lds r30, fj_darg+\\byte\n"
"    andi r30, \\mask\n"
"    breq 3f\n"
"    ldi r24, \\lo\n    ldi r25, \\hi\n2:  sbiw r24, 1\n    brne 2b\n"
"3:\n"
".endm\n"
"    fjbit 0, 0x01, 5, 0\n"
"    fjbit 0, 0x02, 10, 0\n"
"    fjbit 0, 0x04, 20, 0\n"
"    fjbit 0, 0x08, 40, 0\n"
"    fjbit 0, 0x10, 80, 0\n"
"    fjbit 0, 0x20, 160, 0\n"
"    fjbit 0, 0x40, 0x40, 1\n"
"    fjbit 0, 0x80, 0x80, 2\n"
"    fjbit 1, 0x01, 0, 5\n"
"    fjbit 1, 0x02, 0, 10\n"
"    fjbit 1, 0x04, 0, 20\n"
"    fjbit 1, 0x08, 0, 40\n"
"    fjbit 1, 0x10, 0, 80\n"
"    fjbit 1, 0x20, 0, 160\n"
"    lds r30, fj_darg+1\n"
"    andi r30, 0x40\n"
"    breq 3f\n"
"    ldi r24, 0\n    ldi r25, 0xA0\n2:  sbiw r24, 1\n    brne 2b\n"
"    ldi r24, 0\n    ldi r25, 0xA0\n2:  sbiw r24, 1\n    brne 2b\n"
"3:  adiw r30, 0\n"           /* 2 cycles, like the stack adjust */
"    ret\n"
"    .global fj_delay_us\n"
"fj_delay_us:\n"
"    movw r26, r24\n"
"    rjmp fj_delay698\n");

/* 0x5136: signed 16x16 -> low 16 bits, r31:r30 = r31:r30 * r27:r26.
 * Brought along because the glide calls it: the original uses these software
 * routines (not the hardware multiplier), and their cost is part of the
 * measured per-pulse cycle count. */
__asm__(
"    .section .text\n"
"    .global fj_mul16\n"
"fj_mul16:\n"
"    rcall fj_sign16\n"
"    rcall fj_umul16\n"
"    brtc 1f\n"
"    rcall fj_neg16\n"
"1:  ret\n"
/* 0x5166: signed 16/16, quotient in r31:r30, remainder in r27:r26 */
"    .global fj_div16\n"
"fj_div16:\n"
"    rcall fj_sign16\n"
"    rcall fj_udiv16\n"
"    brtc 2f\n"
"    rcall fj_neg16\n"
"2:  ret\n"
/* 0x51C0: clear T, negate negative operands, T = xor of the sign bits */
"fj_sign16:\n"
"    clt\n"
"    sbrs r31, 7\n    rjmp 3f\n"
"    rcall fj_neg16\n    set\n"
"3:  sbrs r27, 7\n    rjmp 4f\n"
"    com r26\n    com r27\n    adiw r26, 1\n"
"    bld r0, 0\n    inc r0\n    bst r0, 0\n"
"4:  ret\n"
/* 0x50D8: -r31:r30 */
"fj_neg16:\n"
"    neg r31\n    neg r30\n    sbci r31, 0\n    ret\n"
/* 0x511A: unsigned 16x16 -> low 16 bits */
"fj_umul16:\n"
"    mul r31, r26\n    mov r31, r0\n"
"    mul r30, r27\n    add r31, r0\n"
"    mul r30, r26\n    mov r30, r0\n    add r31, r1\n"
"    ret\n"
/* 0x5140: unsigned 16/16 restoring division, 16 rounds */
"fj_udiv16:\n"
"    eor r0, r0\n    eor r1, r1\n    ldi r25, 16\n"
"5:  add r26, r26\n    adc r27, r27\n    adc r0, r0\n    adc r1, r1\n"
"    sub r0, r30\n    sbc r1, r31\n    brcc 6f\n"
"    add r0, r30\n    adc r1, r31\n    rjmp 7f\n"
"6:  ori r26, 1\n"
"7:  dec r25\n    brne 5b\n"
"    movw r30, r26\n    movw r26, r0\n    ret\n"
"    .text\n");

/* one conversion: start, wait for ADSC to clear */
#define CONVERT \
"    lds r30, 0x7A\n    ori r30, 0x40\n    sts 0x7A, r30\n" \
"4:  lds r30, 0x7A\n    andi r30, 0x40\n    brne 4b\n"
#define STORE16(name) \
"    lds r30, 0x78\n    lds r31, 0x79\n    sts " name ", r30\n    sts " name "+1, r31\n"
#define BLANK \
"    nop\n    ldi r24, 5\n    ldi r25, 0\n5:  sbiw r24, 1\n    brne 5b\n" \
"16: lds r30, fj_blank\n    subi r30, 1\n    sts fj_blank, r30\n" \
"    cpi r30, 0\n    breq 6f\n    nop\n    nop\n" \
"    ldi r24, 5\n    ldi r25, 0\n7:  sbiw r24, 1\n    brne 7b\n    rjmp 16b\n" \
"6:\n"

__attribute__((naked)) void fj_frame(void)
{
__asm__ __volatile__(
"    push r8\n    push r9\n    push r12\n    push r13\n"
"    lds r8, fj_pulse_us\n    lds r9, fj_pulse_us+1\n"
"    ldi r30, 0\n    sts fj_phase, r30\n"
"phase_top:\n"
"    ldi r30, 0\n    sts 0x7A, r30\n"                      /* ADC off */
"    lds r30, fj_phase\n    lds r26, fj_echo_idx\n    add r30, r26\n    sts fj_blank, r30\n"
"    ldi r30, 0xFF\n    ldi r31, 0x01\n    sub r30, r8\n    sbc r31, r9\n"
"    sts fj_lead, r30\n    sts fj_lead+1, r31\n"
"    sbis 0x0B, 6\n    rjmp .+4\n    cbi 0x0B, 6\n    rjmp .+2\n    sbi 0x0B, 6\n"
"    ldi r30, 0x85\n    sts 0x7A, r30\n"
     CONVERT                                              /* warm-up */
"    lds r26, fj_lead\n    lds r27, fj_lead+1\n    call fj_delay698\n"
"    cbi 0x05, 2\n"                                        /* TX on  */
"    movw r26, r8\n    call fj_delay698\n"
"    sbi 0x05, 2\n"                                        /* TX off */
"    nop\n"
"    ldi r24, 5\n    ldi r25, 0\n8:  sbiw r24, 1\n    brne 8b\n"
"17: lds r30, fj_blank\n    subi r30, 1\n    sts fj_blank, r30\n"
"    cpi r30, 0\n    breq 9f\n    nop\n    nop\n"
"    ldi r24, 5\n    ldi r25, 0\n10: sbiw r24, 1\n    brne 10b\n    rjmp 17b\n"
"9:  ldi r30, 0\n    out 0x24, r30\n    out 0x25, r30\n"   /* timer0 quiet */
     CONVERT "    lds r12, 0x78\n    lds r13, 0x79\n"
     CONVERT STORE16("fj_s")
     CONVERT STORE16("fj_s+2")
     CONVERT STORE16("fj_s+4")
     CONVERT STORE16("fj_s+6")
"    ldi r30, 0xA3\n    out 0x24, r30\n    ldi r30, 0x02\n    out 0x25, r30\n"
/* tbl[phase + 14*k] = sample k */
"    lds r30, fj_phase\n    ldi r31, 0\n    lsl r30\n    rol r31\n"
"    subi r30, lo8(-(fj_tbl))\n    sbci r31, hi8(-(fj_tbl))\n"
"    st Z, r12\n    std Z+1, r13\n"
"    lds r24, fj_s\n    lds r25, fj_s+1\n    std Z+28, r24\n    std Z+29, r25\n"
"    lds r24, fj_s+2\n    lds r25, fj_s+3\n    std Z+56, r24\n    std Z+57, r25\n"
"    adiw r30, 56\n"
"    lds r24, fj_s+4\n    lds r25, fj_s+5\n    std Z+28, r24\n    std Z+29, r25\n"
"    lds r24, fj_s+6\n    lds r25, fj_s+7\n    std Z+56, r24\n    std Z+57, r25\n"
"    lds r26, fj_phase\n    cpi r26, 13\n    brlo 11f\n    rjmp frame_done\n"
/* stands for the rest of the original's store code; length set by calibration */
"11: ldi r24, lo8(FJ_PAD)\n    ldi r25, hi8(FJ_PAD)\n12: sbiw r24, 1\n    brne 12b\n"
"    .rept FJ_NOPS\n    nop\n    .endr\n"
"    lds r26, fj_echo_idx\n    ldi r30, 0x73\n    sub r30, r26\n    lds r26, fj_phase\n"
"    sub r30, r26\n    sts fj_blank, r30\n"
     BLANK
/* 0x2A6E..0x2A92: the original's own test.  It looks at the 16-bit signal
 * word 0x053F/0x0540 (= fj_s[4]), at the tone 0x0654 for 9/10, at the volume
 * 0x063F and at r19, which holds the FE label in the original.  Every failing
 * path ends in the shot-shaping delays at 0x2ABE. */
"    lds r19, fj_fe_label_u8\n"
"    lds r30, fj_s+8\n    lds r31, fj_s+9\n    sbiw r30, 0\n    breq 20f\n"
"    lds r26, fj_sound_u8\n    cpi r26, 9\n    breq 21f\n    cpi r26, 10\n    brne 20f\n"
"21: lds r30, fj_vol_u8\n    cpi r30, 0\n    breq 20f\n"
"    cpi r19, 0\n    breq fj_glide_entry\n"
"20: rjmp 22f\n"
/* 0x2A94..0x2ABC: one step of the tone glide, transcribed instruction for
 * instruction (0x5136 = signed 16x16 multiply, 0x5166 = signed 16/16 divide).
 * 0x2AAE..0x2AB4 reach 0x0537 (s_y6e) through the frame pointer r28; here it
 * is one lds plus three nop cycles, which costs exactly the same 5 cycles. */
".global fj_glide_entry\n"
"fj_glide_entry:\n"
"    lds r30, fj_phase\n    subi r30, 0xFF\n"
"    lds r26, fj_glide_delta\n    lds r27, fj_glide_delta+1\n    ldi r31, 0\n"
"    call fj_mul16\n"
"    movw r26, r30\n    ldi r30, 14\n    ldi r31, 0\n    call fj_div16\n"
"    lds r26, fj_y6e\n    nop\n    nop\n    nop\n"
"    add r30, r26\n    sts 0x00B3, r30\n"
"    rjmp 22f\n"
/* 0x2ABE..0x2ACA, verbatim: the delays that shape the pulse when the glide
 * does not run. */
"22: ldi r24, 0x6B\n13: dec r24\n    brne 13b\n"
"    ldi r24, 2\n    ldi r25, 0\n14: sbiw r24, 1\n    brne 14b\n"
"23:"
"    lds r26, fj_period_us\n    lds r27, fj_period_us+1\n    subi r26, 0x68\n    sbci r27, 0x03\n"
"    call fj_delay698\n"
"    ldi r24, 1\n    ldi r25, 0\n15: sbiw r24, 1\n    brne 15b\n"
"    lds r30, fj_phase\n    subi r30, 0xFF\n    sts fj_phase, r30\n"
"    rjmp phase_top\n"
"frame_done:\n"
"    pop r13\n    pop r12\n    pop r9\n    pop r8\n    ret\n");
}
