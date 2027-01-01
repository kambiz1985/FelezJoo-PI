#ifndef AVR_MOCK_INTERRUPT_H
#define AVR_MOCK_INTERRUPT_H

#define ISR(vec, ...) static void isr_##vec(void)
#define ISR_NAKED

static inline void cli(void) {}
static inline void sei(void) {}

#endif
