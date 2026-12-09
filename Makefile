MCU=atmega328p
F_CPU=20000000UL
CC=avr-gcc
OBJCOPY=avr-objcopy
CFLAGS=-std=c11 -Os -Wall -Wextra -mmcu=$(MCU) -DF_CPU=$(F_CPU) -ffunction-sections -fdata-sections
LDFLAGS=-Wl,--gc-sections
TARGET=felezjoo_rewrite

all: $(TARGET).hex

$(TARGET).elf: main.c
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $<

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -j .text -j .data -O ihex $< $@

size: $(TARGET).elf
	avr-size -C --mcu=$(MCU) $<

# Host-side verification of the acquisition timing and the discrimination
# maths.  No AVR toolchain needed: main.c is compiled against tests/avr_mock.
CXX_HOST=g++
HOSTFLAGS=-std=c++17 -Wall -Wextra -I tests/avr_mock
TEST_MAIN=tests/test_main_v3_35
TEST_TIMING=tools/verify_main_timing.py

test-main: $(TEST_MAIN)
	./$(TEST_MAIN)

$(TEST_MAIN): tests/test_main_v3_35.cpp main.c
	$(CXX_HOST) $(HOSTFLAGS) -o $@ $<

test-timing:
	python3 $(TEST_TIMING)

test-all: test-main test-timing

# Offline HEX build with the AVR-GCC WebAssembly toolchain (no avr-gcc needed).
# Produces firmware/v3.35/FelezJoo_v3.35_rewrite.{hex,eep}.
HEX_OUT=firmware/v3.35/FelezJoo_v3.35_rewrite.hex

hex-wasm:
	node tools/build_hex.mjs main.c $(HEX_OUT)

clean:
	rm -f $(TARGET).elf $(TARGET).hex $(TEST_MAIN)

clean-hex:
	rm -f $(HEX_OUT) $(HEX_OUT:.hex=.eep)

