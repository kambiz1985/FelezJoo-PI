#ifndef AVR_MOCK_IO_H
#define AVR_MOCK_IO_H

#include <stdint.h>
#include <stddef.h>

/* Simulated ATmega328P registers for host unit testing */
static volatile uint8_t  DDRB = 0, PORTB = 0, PINB = 0xFF;
static volatile uint8_t  DDRC = 0, PORTC = 0, PINC = 0xFF;
static volatile uint8_t  DDRD = 0, PORTD = 0, PIND = 0xFF;

static volatile uint8_t  TCCR0A = 0, TCCR0B = 0, OCR0A = 0, OCR0B = 0, TCNT0 = 0, TIMSK0 = 0, TIFR0 = 0;
static volatile uint8_t  TCCR1A = 0, TCCR1B = 0, TIMSK1 = 0, TIFR1 = 0;
static volatile uint16_t ICR1 = 0, OCR1A = 0, OCR1B = 0, TCNT1 = 0;
static volatile uint8_t  TCCR2A = 0, TCCR2B = 0, OCR2A = 0, OCR2B = 0, TCNT2 = 0, TIMSK2 = 0, TIFR2 = 0;

static volatile uint8_t  ADMUX = 0, ADCSRB = 0, DIDR0 = 0;
static volatile uint16_t ADC = 512;
static volatile uint8_t  MCUSR = 0;
static volatile uint8_t  SREG = 0x80;

/* ADCSRA mock: simulates instant ADC conversion completion (clears ADSC, sets ADIF) */
struct MockAdcsraReg {
    uint8_t val = 0;
    uint8_t operator=(uint8_t v) {
        if (v & (1 << 6)) { v = (uint8_t)((v & ~(1 << 6)) | (1 << 4)); } /* ADSC -> complete + ADIF */
        val = v;
        return val;
    }
    uint8_t operator|=(uint8_t v) { return (*this = (uint8_t)(val | v)); }
    uint8_t operator&=(uint8_t v) { val = (uint8_t)(val & v); return val; }
    operator uint8_t() const { return val; }
};
static MockAdcsraReg ADCSRA;

/* Port pin bits */
#define PB0 0
#define PB1 1
#define PB2 2
#define PB3 3
#define PB4 4
#define PB5 5
#define PC0 0
#define PC1 1
#define PC2 2
#define PC3 3
#define PC4 4
#define PC5 5
#define PD0 0
#define PD1 1
#define PD2 2
#define PD3 3
#define PD4 4
#define PD5 5
#define PD6 6
#define PD7 7

/* Timer0 bits */
#define WGM00  0
#define WGM01  1
#define COM0B0 4
#define COM0B1 5
#define COM0A0 6
#define COM0A1 7
#define CS00   0
#define CS01   1
#define CS02   2
#define TOIE0  0
#define OCIE0A 1
#define OCIE0B 2
#define OCF0A  1
#define OCF0B  2
#define TOV0   0

/* Timer1 bits */
#define WGM10  0
#define WGM11  1
#define COM1B0 4
#define COM1B1 5
#define COM1A0 6
#define COM1A1 7
#define CS10   0
#define CS11   1
#define CS12   2
#define WGM12  3
#define WGM13  4
#define OCIE1B 2
#define OCF1B  2

/* Timer2 bits */
#define WGM20  0
#define WGM21  1
#define COM2B0 4
#define COM2B1 5
#define COM2A0 6
#define COM2A1 7
#define CS20   0
#define CS21   1
#define CS22   2
#define FOC2A  7
#define OCIE2A 1
#define OCF2A  1

/* ADC bits */
#define REFS0  6
#define ADPS0  0
#define ADPS1  1
#define ADPS2  2
#define ADIF   4
#define ADATE  5
#define ADSC   6
#define ADEN   7
#define ADC0D  0
#define ADC1D  1

#define _SFR_IO_ADDR(x) (0)

/* --- additions used by main.c (v3.35 rewrite) --------------------------- */
#ifndef _BV
#define _BV(bit) (1u << (bit))
#endif

/* ADCW: the 10-bit result register pair, read as one word on real AVR */
#define ADCW ADC

/* Timer1 bits used by main.c */
#ifndef OCF1A
#define OCF1A 1
#endif
#ifndef OCIE1A
#define OCIE1A 1
#endif

/* On a host there is no cycle-counting delay primitive.  Provide one with the
   same spelling so that main.c compiles unchanged; the tests never depend on
   the actual duration. */
static inline void __builtin_avr_delay_cycles(unsigned long n) { (void)n; }
static inline void __builtin_avr_nops(unsigned long n) { (void)n; }

#endif
