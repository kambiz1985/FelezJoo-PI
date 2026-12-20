# FelezJoo x3 3.35 FULL reconstruction evidence map

## Scope and evidence

Target identified by the image/listing: ATmega328P at 20 MHz. This directory
is a reconstruction workspace; none of the files outside `firmware/x3clone/`
were modified.

Evidence labels:

- **PROVEN(address)**: instruction or data directly present in the original
  image/listing, or a hardware net shown in the referenced schematic.
- **MEASURED-FROM-SCOPE**: measured from an original-device capture. No such
  capture is present in this repository; no item currently has this status.
- **INFERRED(reason)**: reasoned from the image, EEPROM, or simulator, but not
  directly established by an original-device observation.
- **UNKNOWN**: available evidence does not establish the behavior.

## Inputs and provenance

| Input | Path | SHA-256 |
|---|---|---|
| FULL firmware image | `firmware/x3fix/x3_reference/x3_335_firmware_full.hex` | `f22364bcb6f7f451d64d36317189b986741b2fde609277f09da679d5beaccffc` |
| FULL EEPROM image | `firmware/x3fix/x3_reference/x3_335_eeprom_full.hex` | `e3e10185e502ed1d2b0768d1a17a537f7c648de09bc5b35de2160e1b89a2df90` |
| Annotated disassembly | `firmware/x3fix/x3_reference/x3_annotated.lst` | `11998f2d03fa124d4c4348b5a8a5fc3790129d89d9e3fe3c8d28fb4c6da76c24` |
| avr8js harness | `firmware/x3fix/sim/` | See the inventoried path/hash list in the task execution record; the directory contains `timing.js`, `felezsim.js`, x3 timing JSON, and reconstructions. |
| Schematic reference | `PCB_Project1 (2).pdf`; duplicate at `docs/PCB_Project1_schematic.pdf` | Both SHA-256 `5618fd9ab7230b5788baa4a50f366f59b7568bd9f0cab2c234b96ca4319d1c2c` |
| Related schematic document | `George FelezJoo-PI - Schematic.pdf` | `04ccee48f5781f2b1a32f2b00c2e1611ac6f8a98886dab46c3e637a9979acba9` |
| Existing schematic-derived pin evidence (read-only) | `felezjoo_v3_35_schematic_exact.ino` | `10da4467e5cd1502e1425c9869136a9ae55be76d43cdae3447899e83cc345e18` |

No x3-specific native KiCad board, netlist, or Gerber set was found. The
repository's native PCB files are for v17 and must not be used as x3 board
evidence. The PDFs exist; the pin-level cross-reference recorded in
`PINMAP.md` is cross-checked against the annotated x3 port instructions and
the tracked schematic-derived reference above.

## Acquisition and ADC

- **PROVEN(0x0858..0x085A)**: acquisition selects `ADMUX=0x40` (AVCC reference,
  ADC0).
- **PROVEN(0x0938, 0x095E..0x0974, 0x09B4..0x0A96)**: ADC is disabled before a
  phase, then configured `ADCSRA=0x85`; each conversion is started by setting
  ADSC and waiting for ADSC to clear. ADATE, ADIE, and ADIF polling are not
  used in this sequence.
- **PROVEN(0x0926..0x0932)**: phase counter covers 1 through 14.
- **PROVEN(0x09B4..0x0A96)**: seven timed single conversions per phase.
- **PROVEN(0x0980..0x0986)**: PB2 is driven low for the transmit pulse and
  returned high at pulse end.
- **PROVEN(0x0988..0x09AC)**: 30 CPU cycles for the first blank and 32 more
  cycles for each stepped phase. At 20 MHz these are 1.5 us and 1.6 us.
- **PROVEN(0x0AA2..0x0B76)**: the seven values from each phase are written in
  a 14-stride arrangement in SRAM.
- **PROVEN(EEPROM 0x0000, 0x0002; loader 0x104A..0x106D)**: FULL image stores
  frequency 200 Hz and pulse width 160 us; allowed ranges are 35..999 Hz and
  100..500 us.
- **INFERRED(period)**: a 200 Hz setting nominally means a 5 ms period, but
  the exact timer scheduling and the acquired waveform timing for the FULL
  image have not been compared against an original-device scope capture.
- **UNKNOWN(first-sample and inter-sample timing on physical hardware)**:
  the avr8js harness records instruction/conversion timing, not physical
  analog sample-and-hold or flyback behavior.

## Firmware organization visible in the listing

- **PROVEN(0x0000, 0x0140)**: reset vector jumps into the startup code.
- **PROVEN(0x0858..0x0BCA)**: acquisition setup, one dummy conversion,
  phase loop, pulse/blank/sample order, and per-phase storage.
- **PROVEN(0x2312..0x2330)**: output/input directions and pull-up setup for
  display, controls, and buzzer-related pins (details in `PINMAP.md`).
- **PROVEN(0x4716..0x47A8, 0x4858..0x486C)**: LCD data/enable/RS bit-banging
  and display port direction setup.
- **PROVEN(0x09AE..0x0AA0)**: Timer0 PWM outputs used by the LCD are stopped
  during the timed sample burst and restored afterward.
- **PROVEN(0x231A..0x231C; 0x23B0 onward)**: PB3 is configured as an output;
  Timer2 control paths configure buzzer waveform modes.
- **PROVEN(0x0BCC onward)**: acquisition post-processing and subsequent
  application work are present in the listing. **UNKNOWN**: their complete
  data flow and all resulting user-visible decisions have not been
  independently reconstructed in this phase.
- **INFERRED(main-loop scheduling)**: this phase has not established a
  complete high-level BASCOM task/state diagram. Do not assume the timer
  strategy in `firmware/x3fix/x3_reference/x3_timing_core.c` is the original
  application scheduler; that file explicitly marks its scheduler as inferred.

## Detection and audio evidence

- **PROVEN(0x0AA2..0x0BCA)**: sample storage, iteration, and early processing
  instructions are present after the seven conversions.
- **UNKNOWN**: exact baseline update, target integration weights, ground
  filter, iron-reject decision, calibration interpretation, and accept/reject
  output have not been extracted into a tested C model.
- **PROVEN(0x231A..0x231C)**: PB3 output initialization.
- **INFERRED(PB3/Timer2)**: the schematic-derived reference identifies PB3 /
  OC2A as buzzer output; Timer2 setup instructions exist, but the complete
  frequency/amplitude-to-audio mapping is not reconstructed.
- No v16-only gold-index, viscosity, noise-suppression, or soil-model behavior
  is part of this x3 map.

## Simulator limits and compatibility

`firmware/x3fix/sim/timing.js` exercises x3 3.00 and reconstructed timing
images. Its primary synthetic EEPROM fixture is 70 Hz / 200 us. The same
harness has real FULL/DEMO EEPROM inputs, but the accompanying reference notes
state that the x3 3.35 FULL image remains at its password/lock screen and
does not reach acquisition. Thus existing timing rows are **simulator
evidence**, not evidence that the full original's menus, detection decisions,
or physical waveforms match a clone.

The original BASCOM source is unavailable. Behavioral equivalence cannot be
claimed from the current evidence alone.
