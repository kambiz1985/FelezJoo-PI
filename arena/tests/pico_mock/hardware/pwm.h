#ifndef PICO_MOCK_PWM_H
#define PICO_MOCK_PWM_H
#include <stdint.h>
static inline uint32_t pwm_gpio_to_slice_num(uint32_t) { return 0; }
static inline void pwm_set_enabled(uint32_t, bool) {}
static inline void pwm_set_clkdiv_int_frac(uint32_t, uint8_t, uint8_t) {}
static inline void pwm_set_wrap(uint32_t, uint16_t) {}
static inline void pwm_set_gpio_level(uint32_t, uint16_t) {}
#endif
