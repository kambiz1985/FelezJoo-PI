#!/bin/sh
# Build the x3 3.35 clone for ATmega328P @ 20 MHz.
set -e
cd "$(dirname "$0")"
MCU=atmega328p
FCPU=20000000UL
mkdir -p build
avr-gcc -mmcu=$MCU -DF_CPU=$FCPU -Os -std=gnu++11 \
        -fno-exceptions -fno-threadsafe-statics -fno-rtti \
        -ffunction-sections -fdata-sections \
        -Wall -Wextra -Wno-unused-parameter \
        -x c++ x3clone.ino -o build/x3clone.elf -Wl,--gc-sections
avr-size -A build/x3clone.elf
avr-objcopy -O ihex -R .eeprom build/x3clone.elf build/x3clone.hex
avr-objdump -d build/x3clone.elf > build/x3clone.lst
avr-nm -n build/x3clone.elf > build/x3clone.sym
avr-objcopy -O binary build/x3clone.elf build/x3clone.bin
echo "built: build/x3clone.hex"
