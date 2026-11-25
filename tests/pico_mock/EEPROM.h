#ifndef PICO_MOCK_EEPROM_H
#define PICO_MOCK_EEPROM_H
#include <stdint.h>
#include <string.h>

struct MockEEPROM {
    uint8_t data[2048];
    int commits = 0;
    void begin(size_t) {}
    uint8_t read(int a) const { return (a >= 0 && a < 2048) ? data[a] : 0xFF; }
    void write(int a, uint8_t v) { if (a >= 0 && a < 2048) data[a] = v; }
    bool commit() { commits++; return true; }
};
static MockEEPROM EEPROM;
#endif
