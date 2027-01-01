/*
 * fj_eeprom.c -- the four avr-libc EEPROM helpers the firmware uses, written
 * out here because the WebAssembly toolchain shipped by
 * @horang-corp/avr-gcc-wasm carries a trimmed libc.a without them.
 *
 * The register sequences below are the ones from avr-libc's eeprom.S
 * (libc/misc/eewr_byte.S / eerd_byte.S): wait for EEPE to clear, then either
 * set EERE and read EEDR, or set EEAR/EEDR and pulse EEMPE+EEPE.  eeprom_write_*
 * does NOT wait for the write to finish, exactly like avr-libc; the wait
 * happens in the next read/write.
 */
#include <avr/io.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

uint8_t eeprom_read_byte(const uint8_t *p)
{
    while (EECR & (1 << EEPE)) { }
    EEAR = (uint16_t)p;
    EECR = (1 << EERE);
    return EEDR;
}

void eeprom_write_byte(uint8_t *p, uint8_t v)
{
    while (EECR & (1 << EEPE)) { }
    EEAR = (uint16_t)p;
    EEDR = v;
    EECR |= (1 << EEMPE);
    EECR |= (1 << EEPE);
}

void eeprom_update_byte(uint8_t *p, uint8_t v)
{
    if (eeprom_read_byte(p) != v) eeprom_write_byte(p, v);
}

uint16_t eeprom_read_word(const uint16_t *p)
{
    uint16_t w;
    ((uint8_t *)&w)[0] = eeprom_read_byte((const uint8_t *)p);
    ((uint8_t *)&w)[1] = eeprom_read_byte((const uint8_t *)p + 1);
    return w;
}

void eeprom_write_word(uint16_t *p, uint16_t v)
{
    eeprom_write_byte((uint8_t *)p, (uint8_t)v);
    eeprom_write_byte((uint8_t *)p + 1, (uint8_t)(v >> 8));
}

void eeprom_update_word(uint16_t *p, uint16_t v)
{
    if (eeprom_read_word(p) != v) eeprom_write_word(p, v);
}

#ifdef __cplusplus
}
#endif
