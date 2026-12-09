# Rebuild every x3fix HEX from scratch.
# Target: ATmega328P @ 20 MHz, Arduino-free .ino sources.
#
# Usage: make clean all
#        ./build.sh          (same, plus symbol maps for the avr8js harness)

MCU      := atmega328p
F_CPU    := 20000000UL
CXX      := avr-g++
CC       := avr-gcc
OBJCOPY  := avr-objcopy
SIZE     := avr-size
PYTHON   := python3
GEN      := ../../tools/gen_symbols.py

CXXFLAGS := -x c++ -std=gnu++17 -Os -flto -mcall-prologues -mrelax \
            -fno-exceptions -fno-rtti -fno-threadsafe-statics \
            -fno-inline-functions-called-once -ffunction-sections -fdata-sections

V1618    := v16.18/FelezJoo_v16.18
V1619    := v16.19/FelezJoo_v16.19
V1619OPT := v16.19-Opt/FelezJoo_v16.19_Opt
V1620    := v16.20/FelezJoo_v16.20
V1621    := v16.21/FelezJoo_v16.21

HEXES := $(V1618)_x3fix.hex $(V1619)_x3fix.hex $(V1619OPT)_x3fix.hex \
         $(V1620)_x3fix.hex $(V1621)_x3fix.hex

.PHONY: all hex symbols clean

all: hex symbols

hex: $(HEXES) sim/x3_recon.hex

$(V1618)_x3fix.hex: $(V1618).ino
	$(CXX) $(CXXFLAGS) -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Wl,--gc-sections \
	  -o $(V1618)_x3fix.elf $<
	$(OBJCOPY) -j .text -j .data -O ihex $(V1618)_x3fix.elf $@
	$(SIZE) --format=avr --mcu=$(MCU) $(V1618)_x3fix.elf

$(V1619)_x3fix.hex: $(V1619).ino
	$(CXX) $(CXXFLAGS) -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Wl,--gc-sections \
	  -o $(V1619)_x3fix.elf $<
	$(OBJCOPY) -j .text -j .data -O ihex $(V1619)_x3fix.elf $@
	$(SIZE) --format=avr --mcu=$(MCU) $(V1619)_x3fix.elf

$(V1619OPT)_x3fix.hex: $(V1619OPT).ino
	$(CXX) $(CXXFLAGS) -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Wl,--gc-sections \
	  -o $(V1619OPT)_x3fix.elf $<
	$(OBJCOPY) -j .text -j .data -O ihex $(V1619OPT)_x3fix.elf $@
	$(SIZE) --format=avr --mcu=$(MCU) $(V1619OPT)_x3fix.elf

$(V1620)_x3fix.hex: $(V1620).ino
	$(CXX) $(CXXFLAGS) -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Wl,--gc-sections \
	  -o $(V1620)_x3fix.elf $<
	$(OBJCOPY) -j .text -j .data -O ihex $(V1620)_x3fix.elf $@
	$(SIZE) --format=avr --mcu=$(MCU) $(V1620)_x3fix.elf

$(V1621)_x3fix.hex: $(V1621).ino
	$(CXX) $(CXXFLAGS) -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Wl,--gc-sections \
	  -o $(V1621)_x3fix.elf $<
	$(OBJCOPY) -j .text -j .data -O ihex $(V1621)_x3fix.elf $@
	$(SIZE) --format=avr --mcu=$(MCU) $(V1621)_x3fix.elf

sim/x3_recon.hex: sim/x3_recon.c
	$(CC) -Os -mmcu=$(MCU) -DF_CPU=$(F_CPU) -ffunction-sections -fdata-sections \
	  -Wl,--gc-sections -o sim/x3_recon.elf $<
	$(OBJCOPY) -j .text -j .data -O ihex sim/x3_recon.elf $@
	$(SIZE) --format=avr --mcu=$(MCU) sim/x3_recon.elf

symbols: hex
	$(PYTHON) $(GEN) $(V1618)_x3fix.elf opt sim/symbols_v16.18.json
	$(PYTHON) $(GEN) $(V1619)_x3fix.elf opt sim/symbols_v16.19.json
	$(PYTHON) $(GEN) $(V1619OPT)_x3fix.elf opt sim/symbols_v16.19-Opt.json
	$(PYTHON) $(GEN) $(V1620)_x3fix.elf opt sim/symbols_v16.20.json
	$(PYTHON) $(GEN) $(V1621)_x3fix.elf opt sim/symbols_v16.21.json

clean:
	rm -f $(HEXES) $(HEXES:.hex=.elf) sim/x3_recon.hex sim/x3_recon.elf
