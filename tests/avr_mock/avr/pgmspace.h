#ifndef AVR_MOCK_PGMSPACE_H
#define AVR_MOCK_PGMSPACE_H

#include <stdint.h>
#include <string.h>

#define PROGMEM
#define PGM_P const char *
#define PSTR(s) (s)
#define memcpy_P memcpy

static inline uint8_t pgm_read_byte(const void *p) {
    return *(const uint8_t *)p;
}
static inline uint16_t pgm_read_word(const void *p) {
    return *(const uint16_t *)p;
}
static inline const void *pgm_read_ptr(const void *p) {
    return *(const void *const *)p;
}

#endif
