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

clean:
	rm -f $(TARGET).elf $(TARGET).hex
