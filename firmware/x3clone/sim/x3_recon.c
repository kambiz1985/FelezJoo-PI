/*
 * x3 timing-core reconstruction / harness calibration firmware.
 *
 * Target: ATmega328P, F_CPU=20 MHz, no Arduino core.
 * This is a behavioural reconstruction of the x3 3.35 acquisition timing,
 * not a byte-for-byte clone.  The cycle-critical blanking loop is inline
 * assembly copied from the x3 listing (0x0988..0x09AC).
 *
 * PROVEN from the x3 listing:
 *   - ADMUX=0x40 (REFS=AVCC, ADC0)                  [0x085A]
 *   - ADCSRA=0x85 (ADEN, /32, ADATE=0, ADIE=0)      [0x0960]
 *   - single conversion: set ADSC, poll ADSC clear  [0x0964..0x0974]
 *   - 7 conversions per phase                       [0x09B4..0x0A96]
 *   - 14 phases                                     [0x0926..0x0934]
 *   - 30-cycle first blank, +32 cycles per phase    [0x0988..0x09AC]
 *   - PB2 low pulse, PB2 high turn-off              [0x0980, 0x0986]
 *
 * INFERRED:
 *   - 70 Hz frame rate and 200 us pulse width are EEPROM parameters
 *     (words 0x00 and 0x02); Timer1 CTC is used here only to reproduce the
 *     measured 14.281 ms period.
 */
#include <avr/io.h>
#include <stdint.h>

#define X3_PHASES   14
#define X3_SAMPLES   7
#define X3_TOP    35702U   /* (35702+1)*8/20MHz = 14281.2 us */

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

static inline uint16_t adc_conv(void)
{
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC)) { }
    return ADC;
}

int main(void)
{
    DDRB  |= (1 << 2);
    PORTB |= (1 << 2);              /* PB2 idle high = MOSFET off */

    ADMUX  = (1 << REFS0);          /* AVCC, ADC0 */
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS0);  /* /32 */
    (void)adc_conv();               /* first conversion: 25 ADC clocks */

    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS11);   /* CTC, /8 */
    OCR1A  = X3_TOP;
    TIFR1  = (1 << OCF1A);

    uint8_t phase = 1;
    for (;;) {
        while (!(TIFR1 & (1 << OCF1A))) { }
        TIFR1 = (1 << OCF1A);

        PORTB &= ~(1 << 2);                 /* TX on  */
        __builtin_avr_delay_cycles(4000);   /* 200 us */
        PORTB |= (1 << 2);                  /* TX off */

        x3_blank(phase);                    /* 30 + 32*(phase-1) cycles */

        for (uint8_t j = 0; j < X3_SAMPLES; j++) {
            (void)adc_conv();
            /* x3 poll overhead already supplies the ~0.8 us inter-conversion gap */
        }

        if (++phase > X3_PHASES) phase = 1;
    }
}
