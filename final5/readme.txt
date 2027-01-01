final5 - FelezJoo PI x3 3.35 FULL - clone C (avr-gcc, without Arduino)
======================================================================

This folder is the final deliverable of the C rewrite that behaves like the
ORIGINAL x3 3.35 FULL firmware (ATmega328P @ 20 MHz).

Contents
--------
  src/                complete C source (avr-gcc, no Arduino)
  src/build.sh        build script  ->  fw.elf + fw.hex
  c/                  headers from items 1..8 used by the integration
  hex/x3_335_clone.hex    firmware, flash 0x0000..0x36FD
  hex/x3_335_eeprom.hex   EEPROM image (byte-identical to the repo file
                          "eeeev3.35 full.hex", md5 1244f26cdfb53f9630
                          0e1d6ed6c7dfb5)
  hex/FLASH_FA.md     avrdude command, fuses, EEPROM provenance (Persian)
  sim/                comparison scripts for firmware/x3clone/sim/felezsim.js
  reports/            one Persian report per work item (ITEM1..ITEM9)
  COMPARISON_FA.md    what is identical to the oracle and what is not

Build
-----
  sudo apt install gcc-avr binutils-avr avr-libc
  cd src && ./build.sh

Flash
-----
  avrdude -c usbasp -p m328p -B 0.5 \
      -U flash:w:x3_335_clone.hex:i \
      -U eeprom:w:x3_335_eeprom.hex:i

Verified in simulation (zero differences)
-----------------------------------------
  search frame, 14 pulses, TX/ADC timing      0 diffs
  ADC sample table with a target              0 diffs (sum 30445 = 30445)
  start-up balance                            14/14 pulses, 8/8 screens
  status line / idle line / UP views          0 diffs
  sensitivity screen and DOWN re-balance      0 diffs
  menu screen, DOWN navigation, RIGHT edit    0 diffs

Still open (see COMPARISON_FA.md section 5)
------------------------------------------
  signal line after a menu edit (Integ.W 46)
  ID / FE screens, About animation, menu beeps, run counter
  35 us frame-period difference (linear delayUs vs the original bit-walk)
  bench test on the real board

Note: the Password menu row is always OFF by the owner's request.
