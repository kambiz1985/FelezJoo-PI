#ifndef AVR_MOCK_EEPROM_H
#define AVR_MOCK_EEPROM_H

#include <stdint.h>
#include <stddef.h>
#include <string.h>

#ifndef EEMEM
#define EEMEM   /* EEPROM variable attribute; meaningless on the host */
#endif

/* EEPROM control registers: main.c drives them directly so that the firmware
   does not depend on avr-libc's eeprom_read_block/eeprom_update_* (which are
   absent from trimmed libc builds).  On the host they are plain variables. */
static volatile uint8_t EECR = 0;
static volatile uint8_t EEDR = 0;
static volatile uint16_t EEAR = 0;

#ifndef EERE
#define EERE  0
#endif
#ifndef EEPE
#define EEPE  1
#endif
#ifndef EEMPE
#define EEMPE 2
#endif
#ifndef EERIE
#define EERIE 3
#endif
#ifndef EEPM0
#define EEPM0 4
#endif
#ifndef EEPM1
#define EEPM1 5
#endif

static uint8_t g_mock_eeprom[1024];

static inline uint8_t eeprom_read_byte(const uint8_t *addr) {
    size_t p = (size_t)(uintptr_t)addr;
    return (p < sizeof(g_mock_eeprom)) ? g_mock_eeprom[p] : 0xFF;
}
static inline uint16_t eeprom_read_word(const uint16_t *addr) {
    size_t p = (size_t)(uintptr_t)addr;
    if (p + 1 >= sizeof(g_mock_eeprom)) return 0xFFFF;
    return (uint16_t)(g_mock_eeprom[p] | ((uint16_t)g_mock_eeprom[p + 1] << 8));
}
static inline void eeprom_read_block(void *dst, const void *src, size_t n) {
    size_t p = (size_t)(uintptr_t)src;
    if (p + n <= sizeof(g_mock_eeprom)) memcpy(dst, g_mock_eeprom + p, n);
}
static inline void eeprom_update_byte(uint8_t *addr, uint8_t v) {
    size_t p = (size_t)(uintptr_t)addr;
    if (p < sizeof(g_mock_eeprom)) g_mock_eeprom[p] = v;
}
static inline void eeprom_write_byte(uint8_t *addr, uint8_t v) {
    eeprom_update_byte(addr, v);
}
static inline void eeprom_update_word(uint16_t *addr, uint16_t v) {
    size_t p = (size_t)(uintptr_t)addr;
    if (p + 1 < sizeof(g_mock_eeprom)) {
        g_mock_eeprom[p] = (uint8_t)(v & 0xFF);
        g_mock_eeprom[p + 1] = (uint8_t)(v >> 8);
    }
}
static inline void eeprom_update_block(const void *src, void *dst, size_t n) {
    size_t p = (size_t)(uintptr_t)dst;
    if (p + n <= sizeof(g_mock_eeprom)) memcpy(g_mock_eeprom + p, src, n);
}

#endif
