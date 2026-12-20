# x3clone — UI specification (captured from the original image)

Every frame below was produced by executing the **original**
`x3_335_firmware_full.hex` in avr8js (`sim/ui_probe.js`, `sim/menu_walk.js`) and
is reproduced byte-for-byte by the clone. Character `\u0000` is LCD custom glyph
0, `\u0001`..`\u0005` are glyphs 1..5.

## 1. Boot sequence (timings `SIM-MEASURED`)

| t (ms) | line 1 | line 2 |
|---|---|---|
| 0 | (blank) | (blank) |
| 575 | `[METALLDETECTOR]` | |
| 1575 | `[METALLDETECTOR]` | `<` (growing) |
| 1600 | `[METALLDETECTOR]` | `<<<<<<START>>>>>` |
| 2600 | `[METALLDETECTOR]` | (cleared) |
| 3600 | `[METALLDETECTOR]` | `<<<<<<START>>>>>` |
| 4600 | `[METALLDETECTOR]` | (cleared) |
| 4625 | (blank) | (blank) |
| 9875 | `     Delay:` | |
| 9950 | `     Delay:` | `    13 (+20)` |
| 10600 | `S15 D20F200 P160` | |
| 10675 | `S15 D20F200 P160` | `Balancing   16.5` |
| 11025 | `S15 D20F200 P160` | `_           16.5` |

So: two `[METALLDETECTOR]` / `<<<<<<START>>>>>>` cycles of 2 s each, then the
start-up auto-delay measurement (`Delay: n (+m)`), then the main search screen.
The startup banner uses the strings at flash `0x558E` / `0x559F` (`PROVEN`), the
auto-delay uses `0x02DA` / `0x02F3` (`PROVEN`), `Balancing` is `0x04B9` and the
search indicator `_` is `0x04AE` (`PROVEN`).

## 2. Main search screen

Line 1, `PROVEN(0x078E)`:

* spaced form `"S%u D%u F%u P%u"` (`0x0298`) when `S < 10`, `D < 10`, `F < 100`;
* compact form `"S%u D%uF%u P%u"` (`0x02A8`) otherwise.

Example with the real FULL EEPROM: `S15 D20F200 P160` (S=Sensitivity, D=Delay,
F=Frequency Hz, P=Pulse width us).

Line 2: a 16-character status field — `_` / `!` / custom glyphs, then the signal
magnitude, then the battery voltage in units of 0.1 V (`16.5` = 16.5 V).

`PROVEN(0x0818..0x0834)`: if `0x0651 == 0` the string at RAM `0x0400` is
printed; if `0x0652 == 0` the string at RAM `0x0402`. These are the two status
words (`Coil Error`, `Low Battery`, …) built in RAM.

## 3. Menu (13 rows, cursor wraps 0..12)

`PROVEN(0x127A)`: DOWN increments the cursor with wrap at 12, UP decrements with
wrap to 12. Two rows are visible at a time; the selected row carries custom
glyph 0 (a `>` marker) in column 0, the other row carries a space. The value is
right-aligned to column 15.

Captured frames (`\u0000` = cursor glyph):

| # | row 1 (selected) | row 2 |
|---|---|---|
| 0 | `\u0000Frequency   200` | ` Pulse Width 160` |
| 1 | ` Frequency   200` | `\u0000Pulse Width 160` |
| 2 | ` Pulse Width 160` | `\u0000Delay       +20` |
| 3 | ` Delay       +20` | `\u0000Integ.W     44` |
| 4 | ` Integ.W     44` | `\u0000Ground      5` |
| 5 | ` Ground      5` | `\u0000Speed       7` |
| 6 | ` Speed       7` | `\u0000Iron Reject 14` |
| 7 | ` Iron Reject 14` | `\u0000BackLight   5` |
| 8 | ` BackLight   5` | `\u0000Contrast    17` |
| 9 | ` Contrast    17` | `\u0000Volume      2` |
| 10 | ` Volume      2` | `\u0000Tone        10` |
| 11 | ` Tone        10` | `\u0000Password    OFF` |
| 12 | ` Password    OFF` | `\u0000About       <!>` |

Row names are the 15-character flash strings at `0x02FC` onward (`PROVEN`).

## 4. Value editing

`PROVEN(0x1404..0x1BFE)`. LEFT subtracts, RIGHT adds; the step and the
wrap/clamp rule are per row and were read out of the listing:

| row | variable | step | rule | evidence |
|---|---|---|---|---|
| Frequency | word EEPROM 0x00 | ±1 | wrap 35..999 | PROVEN(0x142C..0x1456) |
| Pulse Width | word EEPROM 0x02 | ±5 | wrap 100..500 | PROVEN(0x149E..0x14CC) |
| Delay | `0x0641` | ±2 | 0..98, limited by `110 - Integ.W` | PROVEN(0x1502..0x1538) |
| Integ.W | `0x0655` | ±2 | 10..98, limited by `110 - Delay` | PROVEN(0x1588..0x15C0) |
| Ground | `0x0656` | ±1 | wrap 0..10 | PROVEN(0x1600..0x1628) |
| Speed | `0x0657` | ±1 | 1..10, revert if outside | PROVEN(0x1686..0x16A8) |
| Iron Reject | `0x0642` | ±1 | 0..30 | PROVEN(0x16F8..0x171C) |
| BackLight | `0x063E` | ±1 | 0..10 | PROVEN(0x1A.. ) |
| Contrast | EEPROM 0x08 | ±1 | 0..30 | PROVEN(0x1A.. ) |
| Volume | `0x063F` | ±1 | 0..10 | PROVEN(0x1A.. ) |
| Tone | `0x0654` | ±2 | 1..12 | PROVEN(0x1A.. ) |

Measured single-step effects on the real FULL image (from `menu_walk.js`):
`200→201`, `160→165`, `+20→+22`, `44→46`, `5→6`, `7→8`, `14→15`, `5→6`,
`17→18`, `2→3`, `10→12` — consistent with the table above.

## 5. Password and About

* Row 11 `Password    OFF`: OK opens the password flow
  `" Old Password :"` / `" New Password :"` / `"Confirm Password"`
  (`0x03E2`, `0x0403`, `0x0413`) with `"Wrong Password !"` (`0x03F2`) on
  mismatch. The 16-key history is compared against EEPROM `0x10..0x1F`
  (`PROVEN(0x0DE8, 0x0ECA)`). With the real FULL EEPROM the row shows `OFF`
  because the stored 16 bytes are not a valid key sequence.
* Row 12 `About       <!>`: OK leaves the menu (there is no separate About
  screen; the `<!>` is the row value).

## 6. Main-screen keys

Captured from the original:

| key | effect |
|---|---|
| OK | enter menu (cursor keeps its last position) |
| LEFT / RIGHT | open `  Sensitivity:` screen and step the value; UP/DOWN then leave it |
| UP | Sensitivity −1 (main line 1 `S` follows immediately) |
| DOWN | restart the "Balancing" cycle |

`  Sensitivity:` is followed on line 2 by the value right-aligned
(`       13`). The exact displayed number is `S` as stored; the clone reproduces
the same frames.

## 7. Coil error and low battery

* `"Coil Error !"` (`0x02E6`) is printed on the delay screen when the coil check
  finds no rising edge; the main screen then shows `Coil Error` in the status
  field (`0x04C9`).
* `"Low Battery"` (`0x04F6`) is the low-battery status word.

## 8. Battery display

Battery is read on ADC1 (`ADMUX=0x41`) and displayed as `NN.N` in units of
0.1 V. With the emulator's 16.5 V stimulus the display reads `16.5`
(`PROVEN(0x2AEA)`, scaling `INFERRED` from the 4.7/26.7 divider).
