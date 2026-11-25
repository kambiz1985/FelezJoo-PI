#ifndef PICO_MOCK_ADC_H
#define PICO_MOCK_ADC_H
#include <stdint.h>
static inline void adc_init(void) {}
static inline void adc_gpio_init(uint32_t) {}
static inline void adc_set_clkdiv(float) {}
static inline void adc_fifo_setup(bool, bool, uint16_t, bool, bool) {}
static inline void adc_select_input(uint32_t) {}
static inline uint16_t adc_read(void) { return 2048; }
static inline void adc_fifo_drain(void) {}
static inline void adc_run(bool) {}
static inline bool adc_fifo_is_empty(void) { return false; }
static inline uint16_t adc_fifo_get(void) { return 2048; }
#endif
