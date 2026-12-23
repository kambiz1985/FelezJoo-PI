TARGET = x3clone
MCU = atmega328p
F_CPU = 20000000
CC = avr-gcc
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU)UL -Os -Wall -Wextra
OBJCOPY = avr-objcopy
SIZE = avr-size

hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $(TARGET).elf $(TARGET).hex
	$(SIZE) --format=avr --mcu=$(MCU) $(TARGET).elf

$(TARGET).elf: $(TARGET).c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f *.o *.elf *.hex *.map
