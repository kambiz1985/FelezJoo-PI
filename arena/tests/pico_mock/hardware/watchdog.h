#ifndef PICO_MOCK_WATCHDOG_H
#define PICO_MOCK_WATCHDOG_H
#include <stdint.h>
static inline void watchdog_enable(uint32_t, bool) {}
static inline void watchdog_update(void) {}
#endif
