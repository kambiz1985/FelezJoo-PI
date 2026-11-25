#ifndef AVR_MOCK_DELAY_H
#define AVR_MOCK_DELAY_H

#include <stdint.h>

static void (*g_mock_delay_hook)(void) = 0;

static inline void _delay_us(double us) {
    (void)us;
    if (g_mock_delay_hook) g_mock_delay_hook();
}
static inline void _delay_ms(double ms) {
    (void)ms;
    if (g_mock_delay_hook) g_mock_delay_hook();
}

#endif
