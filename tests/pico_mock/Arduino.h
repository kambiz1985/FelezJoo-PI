#ifndef PICO_MOCK_ARDUINO_H
#define PICO_MOCK_ARDUINO_H

#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define OUTPUT 1
#define INPUT 0
#define INPUT_PULLUP 2
#define HIGH 1
#define LOW 0
#define PROGMEM
#define PGM_P const char *
#define PSTR(s) (s)
#define memcpy_P memcpy
#define __not_in_flash_func(x) x

static inline uint8_t pgm_read_byte(const void *p) { return *(const uint8_t *)p; }
static inline uint16_t pgm_read_word(const void *p) { return *(const uint16_t *)p; }
static inline void pinMode(uint8_t, uint8_t) {}
static inline void digitalWrite(uint8_t, uint8_t) {}
static inline int digitalRead(uint8_t) { return HIGH; }
static inline void analogWrite(uint8_t, int) {}
static inline void delay(uint32_t) {}
static inline uint32_t micros(void) { return 0; }
static inline uint32_t millis(void) { return 0; }

/* GPIO helpers */
#define GPIO_FUNC_SIO 5
#define GPIO_FUNC_PWM 4
static inline void gpio_init(uint32_t) {}
static inline void gpio_set_function(uint32_t, uint32_t) {}
static inline void gpio_set_dir(uint32_t, bool) {}
static inline void gpio_put(uint32_t, bool) {}
static inline void gpio_pull_up(uint32_t) {}
static inline bool gpio_get(uint32_t) { return true; }

static void (*g_pico_delay_hook)(void) = 0;
static inline void busy_wait_us_32(uint32_t) { if (g_pico_delay_hook) g_pico_delay_hook(); }
static inline void busy_wait_at_least_cycles(uint32_t) {}
static inline uint32_t time_us_32(void) { return 0; }

#endif
