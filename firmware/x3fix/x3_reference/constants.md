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
| Pulse width | 200 µs synthetic reference; real x3 3.35 images: demo 170 µs, full 160 µs | PROVEN | `r8:r9` at `0x0982`; EEPROM word `0x0002`; x3 loader `0x105C..0x106D` validates 100..500 and copies to `r8:r9` |
| Pulse period | 14.281 ms (70.0 Hz) | INFERRED | measured; timer/EEPROM setup is outside `0x0858..0x0AD0` |
| Timer0 PWM stop/restore | `0x00/0x00` then `0xA3/0x02` | PROVEN | `0x09B0/0x09B2`, `0x0A9A/0x0A9E` |
| EEPROM frequency word | `0x0000`, 200 Hz in both real images | PROVEN | x3 loader `0x104A..0x1056`: word must be 35..999; real demo/full both `0x00C8` |
| EEPROM pulse-width word | `0x0002`, demo 170 µs / full 160 µs | PROVEN | x3 loader `0x105C..0x106D`: word must be 100..500; real demo `0x00AA`, full `0x00A0` |
| EEPROM marker word | `0x0004`; real demo `0x07E2`, full `0x0909`; fallback `0x07DF` | PROVEN address, INFERRED meaning | `0x1022..0x1040` reads word 4 and writes `0x07DF` if invalid; real units carry different values |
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


## Real x3 3.35 EEPROM images (demo + full)

The two attached Intel-HEX EEPROM dumps were converted to 1024-byte binaries:

- `eeprom_x3_335_demo.eep`
- `eeprom_x3_335_full.eep`

All words are little-endian. The x3 loader proves the first two words:

```text
104A: ldi XL,0x00 / ldi XH,0x00 / call read_word
104E: movw XL,ZL
104F: sbiw ZL,0x23
1050: brlo invalid          ; frequency >= 35
1052: cpi ZL,0xE8
1053: ldi XL,0x03
1054: cpc ZH,XL
1055: brlo valid            ; frequency < 1000
...
105C: ldi XL,0x02 / ldi XH,0x00 / call read_word
1060: cpi ZL,0x64
1063: brlo invalid          ; pulse width >= 100
1064: cpi ZL,0xF5
1065: ldi XL,0x01
1066: cpc ZH,XL
1067: brlo valid            ; pulse width < 501
106D: movw r8,ZL            ; r8:r9 = pulse-width delay
```

| Byte address | Demo | Full | Decoded meaning | Unit | Valid range | Status |
|---:|---:|---:|---|---:|---:|---|
| `0x0000` | 200 | 200 | Frequency | Hz | 35..999 | PROVEN |
| `0x0002` | 170 | 160 | Pulse width | µs | 100..500 | PROVEN |
| `0x0004` | `0x07E2` | `0x0909` | Settings marker / checksum; fallback `0x07DF` | 16-bit | 0x0001..0xFFFE | PROVEN address, INFERRED meaning |
| `0x0006` | 5 | 9 | Ground balance | index | 0..10 | PROVEN address/range, INFERRED role |
| `0x0007` | 2 | 2 | Speed / response | index | 0..10 | PROVEN address/range, INFERRED role |
| `0x0008` | 17 | 8 | Audio tone divisor (`0x063E` -> `OCR1BL`) | divisor | not proven | PROVEN function, INFERRED range |
| `0x0009` | 0 | 20 | Iron reject / discrimination | index | 0..99 | PROVEN address/range, INFERRED role |
| `0x000A` | 10 | 10 | Soil / ground filter | index | 1..11 | PROVEN address/range, INFERRED role |
| `0x000B` | 44 | 44 | Ground/notch companion | index | bounded by `0x70 - byte9` | INFERRED |
| `0x000C` | 5 | 5 | Unresolved setting | — | not proven | UNKNOWN |
| `0x000D` | 8 | 7 | Backlight candidate | index | 0..10 candidate | INFERRED |
| `0x000E` | 13 | 14 | Contrast candidate | index | 0..50 candidate | INFERRED |
| `0x000F` | 11 | 15 | Sensitivity candidate | index | 1..20 | PROVEN address/range, INFERRED role |
| `0x0010..0x0087` | `FF` | sparse | Calibration/settings block, 120 bytes | — | — | INFERRED / UNKNOWN |
| `0x03E8` | `FF` | `01` | FULL/demo feature or lock marker | flag | — | INFERRED |

### Demo vs full differences

| Address | Demo | Full | Classification |
|---:|---:|---:|---|
| `0x0002` | 170 µs | 160 µs | calibration/timing |
| `0x0004` | `0x07E2` | `0x0909` | feature/settings marker |
| `0x0008` | 17 | 8 | calibration/user setting |
| `0x0009` | 0 | 20 | calibration/user setting |
| `0x000D` | 8 | 7 | calibration/user setting |
| `0x000E` | 13 | 14 | calibration/user setting |
| `0x000F` | 11 | 15 | calibration/user setting |
| `0x0010..0x0087` | all `FF` | sparse block | calibration (present only in FULL) |
| `0x03E8` | `FF` | `01` | feature/lock |

Identical values: `0x0000`=200, `0x0006`=5, `0x0007`=2, `0x000A`=10,
`0x000B`=44, `0x000C`=5.

### Calibration block status

The FULL image has a 120-byte block at `0x0010..0x0087`; the DEMO image has
`0xFF` there. Read as little-endian 16-bit words, the nonzero entries are:

```text
0x0010 = 0x0008      0x0012 = 0x0201
0x0078 = 0x0A00      0x0082 = 0x0100
0x0084 = 0x2D00      0x0086 = 0xFFC1 (-63)
```

This is not a consistent index/amplitude pair stream: there is no proven
stride, count field, or sign convention. No calibration constant from this
block is promoted to PROVEN. It is recorded as a FULL-only calibration/settings
block (INFERRED) and is not applied to v16.18/v16.21.

The `0x03E8 = 0x01` byte is the only unambiguous FULL-only marker. It is
classified as feature/lock related (INFERRED); no proven firmware consumer was
found in the quoted listing.

### Note on the synthetic timing reference

The existing `timing.js` x3 row uses a synthetic 70 Hz / 200 µs EEPROM image
(`x3Eeprom()`), not these real units. The real x3 3.35 images are 200 Hz with
160/170 µs pulse width. Phase 3 therefore adds real-EEPROM rows; the old
synthetic row remains for continuity.
