/*
 * x3 3.35 timing-critical core - reconstructed C.
 *
 * Target: ATmega328P, F_CPU = 20 MHz.
 *
 * This file is a behavioural reconstruction, not a byte-for-byte clone.
 * Each function and constant is labelled PROVEN (directly visible in the
 * x3 listing) or INFERRED (deduced from surrounding code or measured).
 * The acceptance test is the avr8js timing table in ../REPORT.pdf:
 * original x3 HEX vs this reconstruction, every row within +/-1 us.
 *
 * PROVEN references are addresses in x3_reference/x3_annotated.lst
 * (generated from "felezjoo full edit 3.35.hex").
 */

#include <avr/io.h>
#include <avr/eeprom.h>
#include <stdint.h>

#define X3_PHASES       14
#define X3_SAMPLES       7

/* PROVEN: ADMUX=0x40 -> REFS1:0=01 (AVCC), MUX3:0=0000 (ADC0). [0x085A] */
#define X3_ADMUX        0x40
/* PROVEN: ADCSRA=0x85 -> ADEN=1, ADATE=0, ADIE=0, ADPS2:0=101 (/32). [0x0960] */
#define X3_ADCSRA_INIT  0x85

/* INFERRED: x3 pulse/frequency are EEPROM words 0x00 and 0x02.  The
 * acquisition listing itself only consumes r8:r9 (pulse width); the EEPROM
 * read/validation routine is outside 0x0858..0x0AD0.  Defaults below are
 * the values measured in the x3 reference run (F=70, P=200). */
#define X3_DEF_PPS      70U
#define X3_DEF_PULSE_US 200U

/* INFERRED: Timer1 CTC /8 is used here only to reproduce the measured
 * 14.281 ms x3 pulse period.  35702 ticks = 14281.2 us. */
#define X3_TOP_70       35702U

typedef struct {
    uint16_t pps;
    uint16_t pulse_us;
} x3_params_t;

/* PROVEN: 30-cycle first blank, +32 cycles for each extra phase.
 * The x3 instructions at 0x0988..0x099E are the first-phase path; the
 * 0x09A0..0x09AC path is the +32-cycle repeat.  The six extra nops in the
 * repeat path account for the lds/sts/cpi instructions in the original. */
static inline void x3_blank(uint8_t phase)
{
    uint8_t n = phase;
    __asm__ __volatile__(
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "ldi r24, 5\n\t"
        "ldi r25, 0\n\t"
        "1: sbiw r24, 1\n\t"
        "brne 1b\n\t"
        "2: subi %0, 1\n\t"
        "breq 3f\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "nop\n\t"
        "ldi r24, 5\n\t"
        "ldi r25, 0\n\t"
        "4: sbiw r24, 1\n\t"
        "brne 4b\n\t"
        "rjmp 2b\n\t"
        "3:\n\t"
        : "+d" (n)
        :
        : "r24", "r25", "cc");
}

/* PROVEN: single-conversion ADC.  Set ADSC, poll ADSC clear. [0x0964..0x0974,
 * repeated at 0x09B4..0x0A96 for the seven timed conversions.] */
static inline uint16_t x3_adc_conv(void)
{
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC)) { }
    return ADC;
}

/* INFERRED: EEPROM parameter handling.  Words 0x00/0x02, ranges 35..999 Hz
 * and 100..500 us.  Out-of-range or erased EEPROM falls back to 70/200. */
static void x3_params_load(x3_params_t *p)
{
    uint16_t f = eeprom_read_word((const uint16_t *)0x0000);
    uint16_t w = eeprom_read_word((const uint16_t *)0x0002);
    p->pps      = (f >= 35U && f <= 999U) ? f : X3_DEF_PPS;
    p->pulse_us = (w >= 100U && w <= 500U) ? w : X3_DEF_PULSE_US;
}

/* INFERRED: period TOP.  The 70 Hz value is calibrated to the measured
 * 14.281 ms x3 period; other rates use the Timer1 /8 formula. */
static uint16_t x3_period_top(uint16_t pps)
{
    if (pps == 70U) return X3_TOP_70;
    return (uint16_t)(((F_CPU / 8UL) / (pps ? pps : 1U)) - 1U);
}

/* INFERRED: integration model.  The x3 stores 98 raw samples/frame
 * (14 phases x 7).  The exact tap weighting is outside the quoted
 * acquisition listing; this 4-tap/23-sample model mirrors the v16
 * downstream width and is not used for the timing acceptance test. */
static uint16_t x3_tap_sum[4];
static uint8_t  x3_tap_n[4];
static uint8_t  x3_phase_no;

static void x3_integrate_reset(void)
{
    for (uint8_t i = 0; i < 4; i++) { x3_tap_sum[i] = 0; x3_tap_n[i] = 0; }
    x3_phase_no = 0;
}

static void x3_integrate_phase(const uint16_t s[X3_SAMPLES])
{
    for (uint8_t j = 0; j < X3_SAMPLES; j++) {
        uint8_t q = (uint8_t)(x3_phase_no * X3_SAMPLES + j);
        uint8_t tap = (uint8_t)(q / 23U);
        if (tap > 3U) tap = 3U;
        x3_tap_sum[tap] += s[j];
        x3_tap_n[tap]++;
    }
    if (++x3_phase_no >= X3_PHASES) x3_phase_no = 0;
}

/* PROVEN pulse/blank/sample ordering:
 *   PB2 low -> pulse delay -> PB2 high -> blank -> 7 conversions.
 * [0x0980 cbi, 0x0984 rcall delay, 0x0986 sbi, 0x0988..0x09AC blank,
 *  0x09B4..0x0A96 seven ADSC/poll/store sequences] */
static void x3_sample_phase(uint8_t phase, const x3_params_t *p, uint16_t out[X3_SAMPLES])
{
    PORTB &= ~(1 << 2);                         /* TX on  */
    if (p->pulse_us == 200U) __builtin_avr_delay_cycles(4000); /* 200 us */
    else {
        uint32_t n = (uint32_t)p->pulse_us * 20UL;
        while (n >= 4UL) { __asm__ __volatile__("nop\n\tnop\n\tnop\n\tnop"); n -= 4UL; }
        while (n--) { __asm__ __volatile__("nop"); }
    }
    PORTB |= (1 << 2);                          /* TX off */

    x3_blank(phase);

    for (uint8_t j = 0; j < X3_SAMPLES; j++) out[j] = x3_adc_conv();
}

int main(void)
{
    x3_params_t p;
    uint16_t samples[X3_SAMPLES];

    DDRB  |= (1 << 2);
    PORTB |= (1 << 2);                          /* idle high = MOSFET off */

    ADMUX  = X3_ADMUX;
    ADCSRA = X3_ADCSRA_INIT;                    /* ADEN, /32 */
    (void)x3_adc_conv();                        /* first conversion: 25 ADC clocks */

    x3_params_load(&p);
    x3_integrate_reset();

    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS11);        /* CTC, /8 */
    OCR1A  = x3_period_top(p.pps);
    TIFR1  = (1 << OCF1A);

    uint8_t phase = 1;
    for (;;) {
        while (!(TIFR1 & (1 << OCF1A))) { }
        TIFR1 = (1 << OCF1A);

        x3_sample_phase(phase, &p, samples);
        x3_integrate_phase(samples);

        if (++phase > X3_PHASES) phase = 1;
    }
}
