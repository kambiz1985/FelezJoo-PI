#ifndef AVR_MOCK_WDT_H
#define AVR_MOCK_WDT_H

#define WDTO_2S 7

static inline void wdt_disable(void) {}
static inline void wdt_enable(int mode) { (void)mode; }
static inline void wdt_reset(void) {}

#endif
