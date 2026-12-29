/* Test program: only the acquisition frame, to compare its timing. */
#include <avr/io.h>
#include <util/delay.h>
#include "fj_hw.h"
int main(void)
{
    PORTB |= 1 << PB2;  DDRB |= 1 << PB2;
    DDRD |= 1 << PD6;
    OCR0A = 184; TCCR0A = 0xA3; TCCR0B = 0x02;
    ADMUX = 0x40; ADCSRB = 0; ADCSRA = 0x85;
#ifdef PW
    fj_pulse_us = PW; fj_period_us = PER; fj_echo_idx = ECHO;
#endif
    for (;;) { fj_frame(); _delay_ms(2); }
}
