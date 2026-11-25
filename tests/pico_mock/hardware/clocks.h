#ifndef PICO_MOCK_CLOCKS_H
#define PICO_MOCK_CLOCKS_H
#include <stdint.h>
enum clock_index { clk_sys = 0 };
static inline uint32_t clock_get_hz(enum clock_index) { return 125000000UL; }
#endif
