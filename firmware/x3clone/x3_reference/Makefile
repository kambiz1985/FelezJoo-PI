# Build the x3 timing-core reconstruction for the avr8js harness.
MCU     := atmega328p
F_CPU   := 20000000UL
CC      := avr-gcc
OBJCOPY := avr-objcopy
SIZE    := avr-size

.PHONY: all clean

all: ../sim/x3_ref_recon.hex

../sim/x3_ref_recon.hex: x3_timing_core.c
	$(CC) -Os -mmcu=$(MCU) -DF_CPU=$(F_CPU) -ffunction-sections -fdata-sections \
	  -Wl,--gc-sections -o ../sim/x3_ref_recon.elf $<
	$(OBJCOPY) -j .text -j .data -O ihex ../sim/x3_ref_recon.elf $@
	$(SIZE) --format=avr --mcu=$(MCU) ../sim/x3_ref_recon.elf

clean:
	rm -f ../sim/x3_ref_recon.hex ../sim/x3_ref_recon.elf
