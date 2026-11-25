#ifndef PICO_MOCK_SYNC_H
#define PICO_MOCK_SYNC_H
#include <stdint.h>
static inline void __dmb(void) {}
static inline uint32_t save_and_disable_interrupts(void) { return 0; }
static inline void restore_interrupts(uint32_t) {}
#endif
