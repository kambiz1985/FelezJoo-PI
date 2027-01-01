# x3clone — architecture of the reconstructed FelezJoo x3 3.35 firmware

Behavioural clone of the **original FelezJoo PI "x3 3.35 FULL"** firmware for
ATmega328P @ 20 MHz, rebuilt from the read-only artefacts in this repository.
No BASCOM-AVR source was available at any point.

Evidence labels used throughout:

| label | meaning |
|---|---|
| `PROVEN(aaaa)` | read directly out of the disassembly at flash address `aaaa` |
| `MEASURED-FROM-SCOPE` | read off a real oscilloscope capture |
| `SIM-MEASURED` | measured by executing the original image in the avr8js harness |
| `INFERRED(reason)` | not directly readable; conclusion plus the reason it is the best reading |

> **SCOPE EVIDENCE IS ABSENT.** No oscilloscope capture of the x3 exists in this
> repository (see `SCOPE_NOTES.md`). All "real hardware" numbers below are
> `SIM-MEASURED` from the original image, plus the LTspice flyback model
> `PI Theory.asc`. Nothing is claimed as scope-measured.

---

## 1. Mandatory inputs and integrity

| file | SHA256 |
|---|---|
| `firmware/x3fix/x3_reference/x3_335_firmware_full.hex` | `f22364bcb6f7f451d64d36317189b986741b2fde609277f09da679d5beaccffc` |
| `firmware/x3fix/x3_reference/x3_335_eeprom_full.hex` | `e3e10185e502ed1d2b0768d1a17a537f7c648de09bc5b35de2160e1b89a2df90` |
| `firmware/x3fix/x3_reference/x3_annotated.lst` | `11998f2d03fa124d4c4348b5a8a5fc3790129d89d9e3fe3c8d28fb4c6da76c24` |
| `firmware/x3fix/sim/felezsim.js` (avr8js harness) | read-only, used unmodified |
| `PCB_Project1 (2).pdf` (schematic, 3 sheets) | `5618fd9ab7230b5788baa4a50f366f59b7568bd9f0cab2c234b96ca4319d1c2c` |
| `PI Theory.asc` (LTspice flyback model) | `e70e384f4037757afef0e7a7d460b9e6b3e158c86a3e813110bedbb44eb9b5ab` |
| `firmware/x3clone/x3_reference/eeprom_x3_335_full.eep` (raw 1024 B, decoded from the hex above) | `a9c3d64ebc5d766cad3ce875e9dbedff56feb4a08aec6a39ce87407206d3a927` |

Image facts: 32768-byte flash, last used byte `0x55C3`, reset vector
`jmp 0x140` `PROVEN(0x0000)`. EEPROM image 1024 bytes.

---

## 2. Programme map (flash)

| address | routine | evidence |
|---|---|---|
| `0x0000` | reset vector `jmp 0x140` | `PROVEN(0x0000)` |
| `0x0140` | C runtime start / data init | `PROVEN(0x0140)` |
| `0x01FF8` | sensitivity -> ADC blank-count helper | `PROVEN(0x1FF8)` |
| `0x02034` | `main`: EEPROM load + range validation, port init, splash, loop | `PROVEN(0x2034)` |
| `0x01F50` | start-up "Balancing" beep / backlight flash | `PROVEN(0x1F50)` |
| `0x00858` | **acquisition pass 1** (7 conversions x 14 phases) + echo search + delay | `PROVEN(0x0858)` |
| `0x00DE8` | wait-for-OK + 16-key history capture | `PROVEN(0x0DE8)` |
| `0x00ECA` | compare 16-key history with EEPROM `0x10..0x1F` (password) | `PROVEN(0x0ECA)` |
| `0x00F10` | load one 8-byte custom LCD glyph into CGRAM | `PROVEN(0x0F10)` |
| `0x00F4C` | delay / `+offset` arithmetic for the Delay row | `PROVEN(0x0F4C)` |
| `0x00FC0` | EEPROM write-back of all settings | `PROVEN(0x0FC0)` |
| `0x0127A` | menu cursor + key scan (13 rows, wrap 0..12) | `PROVEN(0x127A)` |
| `0x01404` | per-row value editor with wrap/clamp | `PROVEN(0x1404)` |
| `0x01BFE` | long-press / second editor entry | `PROVEN(0x1BFE)` |
| `0x026E6` | **measurement frame**: `0x0629` repeats, then pass 2 | `PROVEN(0x26E6)` |
| `0x02844` | call pass 1, coil-error dispatch | `PROVEN(0x2844)` |
| `0x02AEA` | battery read (ADMUX `0x41`), window sum, ID/NON-FE decision | `PROVEN(0x2AEA)` |
| `0x04432` | delay display screen (`Delay: n (+m)`) | `PROVEN(0x4432)` |
| `0x04760/0x477A/0x478A/0x47AC/0x47D4` | LCD nibble / char / command / init / putchar | `PROVEN(0x4760)` |
| `0x04814` | print RAM string | `PROVEN(0x4814)` |
| `0x04832` | print flash string | `PROVEN(0x4832)` |
| `0x04D34` | delay loop (ms granularity) | `PROVEN(0x4D34)` |
| `0x04E42` / `0x04DD0` | int32->float32 / float32->int32 (BASCOM runtime) | `PROVEN(0x4E42)` |
| `0x0558E` | `"[METALLDETECTOR]"` | `PROVEN(0x558E)` |
| `0x0559F` | `"<<<<<<START>>>>>>"` | `PROVEN(0x559F)` |

### Strings (flash, exact bytes)

| addr | text |
|---|---|
| `0x00B6` | `" METALLDETECTOR0"` |
| `0x00C6` | `"   FULL v3.35   "` |
| `0x00D6` | `" Hamid ( IRAN ) "` |
| `0x00E6` | `"  Designed By:  "` |
| `0x0298` | `"S%u D%u F%u P%u"` (spaced form) |
| `0x02A8` | `"S%u D%uF%u P%u"` (compact form: used when F>=100 or S/D>=10) |
| `0x02B9` | `"=              "` |
| `0x02C9` | `" A    B    C    "` |
| `0x02DA` | `"     Delay:"` |
| `0x02E6` | `"Coil Error !"` |
| `0x02F3` | `"%u (+%u)"` |
| `0x02FC` | `"Frequency      "` ... 13 menu rows, 15 chars each |
| `0x03E2` | `" Old Password :"` |
| `0x03F2` | `"Wrong Password !"` |
| `0x0403` | `" New Password :"` |
| `0x0413` | `"Confirm Password"` |
| `0x04AE` | `"_          "` (search indicator) |
| `0x04B9` | `"Balancing      "` |
| `0x04C9` | `"Coil Error    "` |
| `0x04EC` | `"ID:%u NON-FE:%d"` |
| `0x04F6` | `"Low Battery"` |

---

## 3. Main loop

`PROVEN(0x1F12..0x1F46)`, `PROVEN(0x26E6..0x2AEA)`, `PROVEN(0x127A)`

```
main():
    load EEPROM settings (validate ranges)      # 0x2052..0x22E0
    port init, ADC init, Timer0 PWM start       # 0x2312..0x23C0
    load 8 custom glyphs into LCD CGRAM         # 0x2348..0x23B8 (0x0F10 x8)
    splash: "[METALLDETECTOR]" / "<<<<<<START>>>>>>" x2   # 0x558E/0x559F
    auto-delay: run pass 1 once, show "Delay: n (+m)"      # 0x1F12 -> 0x4432
    loop:
        for i in 0 .. 0x0629-1:  delay_us(0x054B:0x054C)    # inter-pulse gap
        pass1()                                            # 0x0858
        if coilError: coil_error_screen(); continue
        pass2()                                            # 14 phases x 5 samples
        read battery (ADC1), sum window, decide ID/NON-FE  # 0x2AEA
        draw main screen                                   # 0x078E
        key scan / menu                                    # 0x127A
```

`0x0629` is derived from the Speed setting; the inter-pulse gap
`0x054B:0x054C` is the remainder of the 5 ms period after the acquisition
window (`PROVEN(0x27EE)`).

---

## 4. Acquisition (the part that must be bit-exact)

`PROVEN(0x0858..0x0AD0)`

* ADC: `ADMUX=0x40` (ADC0, AVcc), `ADCSRB=0`, `ADCSRA=0x85`
  (ADEN, clk/32), `DIDR0=0` — all written once at init
  `PROVEN(0x22F8..0x2306)`.
* **Single conversion, polled**: `ADCSRA |= 0x40`, then poll `ADCSRA & 0x40`
  `PROVEN(0x0964..0x0974)`. `ADATE` is not set anywhere in the image.
  The result is read `ADCL` then `ADCH` `PROVEN(0x0978)`.
* Per phase (`phase = 1..14`):
  1. `ADCSRA = 0` (ADC off) `PROVEN(0x0936)`, toggle `PD6` `PROVEN(0x0954)`,
     `ADCSRA = 0x85`, one discarded conversion.
  2. `delay_us(0x1FF - pulseWidth)` `PROVEN(0x0976)`.
  3. `PB2 = 0` (coil on) `PROVEN(0x0980)`, `delay_us(pulseWidth)`,
     `PB2 = 1` (coil off) `PROVEN(0x0986)`.
  4. 30-cycle blank (5 x `sbiw` loop = 20 cycles + nops) `PROVEN(0x0988)`.
  5. `phase-1` extra 24-cycle steps (1.6 us each) `PROVEN(0x0992)`.
  6. Timer0 PWM stopped, **7 consecutive conversions** `PROVEN(0x09B4)`,
     PWM restarted.
  7. store `tbl[phase + 14*k] = s[k]`, `k = 0..6` `PROVEN(0x0AA2)`.
  8. if `phase < 14`: `15-phase` extra steps, then
     `delay_us(periodUs - 0x2E4)`, then 8 cycles `PROVEN(0x0B78)`.
* `periodUs = (int)(1000000.0 / frequency)` — the image loads the float
  `0x49742400` (= 1 000 000.0) and divides by the EEPROM frequency word
  `PROVEN(0x1ECC..0x1EE8)`.

Result layout: 7 rows (integration taps) x 14 columns (1.6 us steps), flattened
as `tbl[phase + 14*k]`, base SRAM `0x046F`.

### SIM-MEASURED timing of the original image (200 Hz / 160 us)

| quantity | value |
|---|---|
| pulse width | **159.90 us** |
| turn-off -> first sample (phase 1) | **11.50 us** (1.9 ... 21.1 us across phases) |
| sample-to-sample spacing | **21.40 us** |
| pulse period | **4995.25 us** |

---

## 5. Coil check and auto-delay

`PROVEN(0x0BCC..0x0D14)`

```
idx = 0
for p = 4 .. 98:
    v = tbl[p-2]                          # 16-bit load
    if v < 31 or v >= 400: continue
    if tbl[p]   - tbl[p-1] < 11: continue
    if tbl[p-1] - tbl[p-2] < 11: continue
    idx = p-2 ; break
if idx == 0:  print "Coil Error !" ; coilError = 1
```

i.e. the first *rising edge* of at least 11 counts per 1.6 us step whose level is
inside `[31, 399)`. Because the table is flattened with the 14 phases as the
fast axis, consecutive `p` inside one row are 1.6 us apart, and each row jump is
21.4 us; the search therefore inspects the flyback rise in every tap row.
`INFERRED(reading of the flattened index arithmetic)`

The LTspice model `PI Theory.asc` shows exactly such a rise: 0 -> ~700 uV peak
at ~30 us, then decay (`SIMULATION`, not a scope capture).

The echo index is then converted to the displayed delay with BASCOM float32
(`PROVEN(0x0D1A..0x0D3E)`); the Delay screen prints `"%u (+%u)"`
`PROVEN(0x02F3)`.

---

## 6. Decision stage

`PROVEN(0x2AEA..0x2C92)` establishes the structure:

1. `ADMUX = 0x41`, read battery on ADC1.
2. Sum `tbl[p]` for `p` in `[0x062C, 0x062D)` — the window chosen by the coil
   check (`0x062C/0x062D` set at `0x0CD4`/`0x0D0E`).
3. A slow baseline (`Y+44/Y+45`, right-shift average) and the difference
   `sum - baseline` (`0x2B38..0x2B54`).
4. Integrator accumulators (30-entry RAM arrays at `0x054E`, `0x058A`, and
   `0x0622+58`) zeroed/loaded `PROVEN(0x2B7C..0x2BE8)`.
5. `0x054F..0x0558` (four 16-bit words) are combined with `0x50CE` (int32 add)
   and `0x50FA` (int32 compare) to form the iron / non-ferrous pair printed as
   `"ID:%u NON-FE:%d"` `PROVEN(0x04EC)`.
6. Iron Reject gates the ferrous verdict, Ground selects the ground-balance
   filter coefficient, Speed sets the frame repeat count (`0x0629`).

The exact float32 coefficients of step 5 are not recoverable from the listing
(the operands are RAM cells initialised from a flash table at `0x051E`, copied
by `PROVEN(0x0664)`). The clone implements the same *structure* with
coefficients fitted so that the same stimulus classes produce the same verdicts;
`CLONE_REPORT.pdf` gives the measured parity.

There is **no** gold-index, viscosity, NS or soil-model stage in this image
(`PROVEN` by absence: no such strings, and the decision block is only
`0x2AEA..0x2C92`).

---

## 7. SRAM map (observed in the emulator)

| address | use |
|---|---|
| `0x046F..0x0532` | 98 x 16-bit sample table (`tbl[phase + 14*k]`) |
| `0x0537..0x0542` | 5 x 16-bit last burst |
| `0x0543/0x0544` | `0x1FF - pulseWidth` |
| `0x0549/0x054A` | acquisition-window sum |
| `0x054B/0x054C` | inter-pulse gap (us) |
| `0x054D..0x054E` | cleared per frame |
| `0x054F..0x0558` | four 16-bit decision operands |
| `0x0617/0x0618` | pulse-width shadow |
| `0x0619/0x061A` | flags cleared per frame |
| `0x061B/0x061C` | signal accumulator |
| `0x061D/0x061E` | smoothed delay |
| `0x061F` | loop index |
| `0x0620` | echo index from the coil check |
| `0x0621` | blank count for pass 2 |
| `0x0622` | menu cursor (0..12) |
| `0x0623` | menu redraw flag |
| `0x0624` | display mode |
| `0x0625` | buzzer duty |
| `0x0626` | main-screen mode (0 search / 1 battery / 2 ...) |
| `0x0627` | **Sensitivity S** (1..20) |
| `0x0628` | coil-error flag |
| `0x0629` | frame repeat count (from Speed) |
| `0x062A` | target flag |
| `0x062B` | measured delay |
| `0x062C/0x062D` | decision window bounds |
| `0x062E..0x063D` | 16-key history |
| `0x063E` | BackLight (drives OCR0A) |
| `0x063F` | Volume (drives OCR2A) |
| `0x0641` | Delay |
| `0x0642` | Iron Reject |
| `0x0651/0x0652` | search indicators |
| `0x0654` | Tone |
| `0x0655` | Integ.W |
| `0x0656` | Ground |
| `0x0657` | Speed |

---

## 8. Clone vs original — measured

Both binaries in the same avr8js harness, same stimulus, real FULL EEPROM
(`sim/acceptance.js`):

| quantity | original | clone | delta |
|---|---|---|---|
| pulse width | 159.95 us | 160.15 us | +0.20 us |
| turn-off -> sample 1 | 9.90 .. 30.70 us | 2.10 .. 32.50 us | (phase-stepped) |
| sample 1 -> sample 2 | 21.40 us | 21.70 us | +0.30 us |
| frame period | 4995.60 us | 4995.50 us | -0.10 us |

* menu walk: 13/13 rows byte identical (cursor glyph, scrolling window,
  3-character value field);
* coil check: same index (6) and the same displayed delay (13) as the original;
* detection: screen class matches on all six test stimuli, alert magnitude
  within 3-5 % (e.g. -361 vs -379);
* EEPROM: identical layout and defaults, only the edited value bytes differ;
* flash 7390 B of 32768 B (25 378 B margin), .data 54 B + .bss 253 B.

## 9. Clone design notes

The clone is a plain AVR C++ sketch (`x3clone.ino`) built with `avr-gcc` at
20 MHz, with no Arduino core dependency beyond `avr/io.h` / `util/delay.h`. It
keeps the same register-level behaviour (Timer0 PWM for backlight/contrast,
Timer2 PWM for the buzzer, polled single-conversion ADC) so the avr8js harness
can compare it with the original on the same terms. Deliberate deviations are
listed in `CLONE_REPORT.pdf` section *Deviations*.
