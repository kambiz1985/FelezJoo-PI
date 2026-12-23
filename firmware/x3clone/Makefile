TARGET = x3clone
MCU = atmega328p
F_CPU = 20000000
CC = avr-gcc
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU)UL -Os -std=gnu++11 -fno-exceptions -fno-threadsafe-statics -fno-rtti -ffunction-sections -fdata-sections -Wall -Wextra -Wno-unused-parameter
OBJCOPY = avr-objcopy
SIZE = avr-size

hex: build/$(TARGET).hex

build/$(TARGET).hex: x3clone.ino
	mkdir -p build
	$(CC) $(CFLAGS) -x c++ x3clone.ino -o build/$(TARGET).elf -Wl,--gc-sections
	$(OBJCOPY) -O ihex -R .eeprom build/$(TARGET).elf build/$(TARGET).hex
	$(SIZE) --format=avr --mcu=$(MCU) build/$(TARGET).elf

clean:
	rm -f build/*.elf build/*.hex build/*.lst build/*.sym build/*.bin
