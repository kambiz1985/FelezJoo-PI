# x3 3.35 extracted constants

Status meanings:

- **PROVEN**: directly visible in the x3 listing (`x3_annotated.lst`).
- **INFERRED**: deduced from surrounding code, EEPROM layout, or a measured
  value; not a direct instruction.
- **UNKNOWN**: not established by the available listing.

| Constant / behaviour | Value | Status | Evidence / reasoning |
|---|---:|---|---|
| ADC input | ADC0, AVCC reference | PROVEN | `0x085A`: `ldi r30,0x40` / `sts 0x007C,r30` |
| ADCSRA after enable | `0x85` | PROVEN | `0x0960`: `ldi r30,0x85` / `sts 0x007A,r30` |
| ADPS2:0 | `101` = /32 | PROVEN | `0x85 & 0x07 = 0x05` |
| ADC clock | 625 kHz | PROVEN (derived) | 20 MHz / 32 |
| ADC conversion | 13 ADC clocks = 20.8 µs | PROVEN (derived) | ATmega328P conversion timing; ADSC poll |
| First conversion after enable | 25 ADC clocks = 40 µs | PROVEN (derived) | Dummy conversion at `0x0964..0x0974` before the pulse |
| Conversion mode | single conversion, ADATE=0 | PROVEN | `0x85` has ADATE=0; ADSC set per conversion |
| Flag polling | ADSC, not ADIF | PROVEN | `0x096E..0x0974`, repeated at `0x09BE..0x09C4` etc. |
| ADC interrupt | disabled, ADIE=0 | PROVEN | `0x85` has ADIE=0 |
| ADCSRB in acquisition | not written | PROVEN | no `sts 0x007B` in `0x0858..0x0AD0` |
| Phases per frame | 14 | PROVEN | `0x0926` phase=1; `0x092C` compare 15 / `brcs` |
| Conversions per phase | 7 | PROVEN | ADSC/poll sequences at `0x09B4, 0x09CE, 0x09F0, 0x0A12, 0x0A34, 0x0A56, 0x0A78` |
| Samples per frame | 98 | PROVEN (derived) | 14 × 7 |
| Pulses per frame | 14 | PROVEN | one PB2 pulse per phase |
| First blank after turn-off | 30 CPU cycles = 1.5 µs | PROVEN | `0x0988..0x099E` cycle count |
| Phase-to-phase blank step | 32 CPU cycles = 1.6 µs | PROVEN | `0x09A0..0x09AC` cycle count |
| PB2 gate pin | PB2 | PROVEN | `0x0980` `cbi 0x05,2`; `0x0986` `sbi 0x05,2` |
| Pulse width | 200 µs (measured 199.9) | INFERRED | `r8:r9` at `0x0982`; value comes from EEPROM word `0x02` (outside this listing) |
| Pulse period | 14.281 ms (70.0 Hz) | INFERRED | measured; timer/EEPROM setup is outside `0x0858..0x0AD0` |
| Timer0 PWM stop/restore | `0x00/0x00` then `0xA3/0x02` | PROVEN | `0x09B0/0x09B2`, `0x0A9A/0x0A9E` |
| EEPROM frequency word | `0x0000` | INFERRED | x3 settings routine outside acquisition listing |
| EEPROM pulse-width word | `0x0002` | INFERRED | same |
| EEPROM magic | `0x07DF` at word `0x0004` | INFERRED | used by the reference EEPROM image; not in acquisition listing |
| Integration taps | 4 × 23-sample model | INFERRED | exact x3 tap weighting not in the quoted acquisition listing |
| ADCSRB write at `0x2306` | unknown purpose | UNKNOWN | outside acquisition path |

## Measured reference values (avr8js, 20 MHz)

| Row | Original x3 3.00 | x3_reference reconstruction | Delta |
|---|---:|---:|---:|
| Pulse width | 199.90 µs | 200.25 µs | +0.35 µs |
| Turn-off → first sample (mean) | 11.50 µs | 12.33 µs | +0.83 µs |
| Turn-off → first sample (min) | 1.90 µs | 2.25 µs | +0.35 µs |
| First → second sample | 21.60 µs | 22.34 µs | +0.74 µs |
| Pulse period | 14,281.0 µs | 14,281.2 µs | +0.2 µs |
| Samples per pulse | 7 | 7 | 0 |

All acceptance rows are within ±1 µs.
