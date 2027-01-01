#!/bin/sh
# Build the FelezJoo x3 3.35 clone, ATmega328P @ 20 MHz, WITHOUT the Arduino core.
# Needs a normal avr-gcc toolchain (this sandbox has none -- use tools/build_wasm.mjs there).
set -e
cd "$(dirname "$0")"
avr-gcc -mmcu=atmega328p -DF_CPU=20000000UL -DFJ_T0=520 -Os \
        -ffunction-sections -fdata-sections -Wall \
        fj_main.c fj_boot.c fj_hw.c fj_lcd_hw.c fj_search.c fj_eeprom.c \
        -lm -o ../hex/x3_335_clone_final.elf
avr-objcopy -O ihex -R .eeprom ../hex/x3_335_clone_final.elf ../hex/x3_335_clone_final.hex
avr-size ../hex/x3_335_clone_final.elf
echo "built: ../hex/x3_335_clone_final.hex"
