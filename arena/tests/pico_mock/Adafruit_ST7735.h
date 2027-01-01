#ifndef PICO_MOCK_ST7735_H
#define PICO_MOCK_ST7735_H
#include <stdint.h>
#include "SPI.h"
#define ST77XX_BLACK 0x0000
#define ST77XX_WHITE 0xFFFF
#define ST77XX_YELLOW 0xFFE0
#define INITR_MINI160x80_PLUGIN 0
struct Adafruit_ST7735 {
    Adafruit_ST7735(MockSPI *, int, int, int) {}
    void initR(uint8_t) {}
    void setRotation(uint8_t) {}
    void setSPISpeed(uint32_t) {}
    void fillScreen(uint16_t) {}
    void drawRGBBitmap(int, int, const uint16_t *, int, int) {}
};
#endif
