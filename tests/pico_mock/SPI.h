#ifndef PICO_MOCK_SPI_H
#define PICO_MOCK_SPI_H
#include <stdint.h>
struct MockSPI {
    void setSCK(uint8_t) {}
    void setTX(uint8_t) {}
};
static MockSPI SPI1;
#endif
