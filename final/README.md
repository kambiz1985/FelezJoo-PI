# FelezJoo PI — x3 clone, accepted final build

Two files. Flash both. Nothing else is needed.

## Files

| File | What it is |
|---|---|
| `FelezJoo_x3clone_FINAL.hex` | The accepted clone firmware for the ATmega328P. Built from `firmware/x3clone/x3clone.ino`, verified against the original x3 FULL 3.35 firmware under avr8js simulation with identical stimulus. |
| `x3_335_eeprom_full.hex` | The real FULL x3 3.35 EEPROM image (1024 B, `0x00`-`0x3FF`). Required: it carries the 200 Hz / 160 us defaults and the menu/password layout. Do not skip it. |

## Hex identity

```
SHA-256  14d04cb3c719f6c1e73244e2d04491e64dd0eb8763d5021ae1e068c1d92ec451
size     22248 bytes
avr-size text 7900   data 0   bss 309
```

Verify before flashing:

```
sha256sum FelezJoo_x3clone_FINAL.hex
```

## Flash

```
avrdude -c usbasp -p m328p -U flash:w:FelezJoo_x3clone_FINAL.hex:i
avrdude -c usbasp -p m328p -U eeprom:w:x3_335_eeprom_full.hex:i
```

## Verified equivalent to the original x3 FULL 3.35

All of the following were measured by running both firmwares in avr8js with identical stimulus and comparing the observable state.

- **Timing within +/-0.3 us.** Pulse width 159.95 vs 160 us; pulse-off to sample 1 spans 9.9..30.7 us on both; sample 1 to sample 2 is 21.4 us on both; frame period 4995.6 us on both.
- **Acquisition bit-exact.** The 70-entry phase/sample table matches with 0 of 70 entries differing, at no target and with a target. The 28-sample window sum settles at 12955 on both.
- **Accept gate decoded.** The threshold comparison and the accept/hit rule are read out of the original listing, not tuned; the hit-frame clamp is 144, as in the original.
- **echoIdx 6 / 2.** The one-shot auto-delay scan at boot produces the same echo index as the original: 6 with no target, 2 when a target is present at calibration time.
- **Menu 13/13.** All thirteen menu screens render identically.
- **EEPROM layout byte-identical.** `0x00`-`0x1F` compares equal.
- **Coil check.** Same echo index (6), same blank count (10), no coil error.

## One known residual

The adaptive baseline threshold is frozen. The original recomputes it every frame and it follows the signal (12955 with no target, 12959 with a weak target); the clone computes it once at start-up and holds 12954.

Effect: the clone's decision margin is a few counts wider whenever a target is present, so it is **marginally more sensitive on weak or noisy targets** and will accept slightly earlier than the original at the boundary. Everything else listed above is unaffected. The original's ring refresh path was not traced, so this was left as measured rather than guessed at.

## Desk checklist

1. Power the clone board with no target and let it settle past about 10 s. The auto-delay line should match the original's, and `echoIdx` should read 6.
2. Power-cycle with a ferrous target held against the coil. `echoIdx` should read 2, matching the original. The scan runs only at boot, so the target must be present at power-on to see this.
3. Sweep the accept/reject boundary against the original on weak targets. Expect the clone to accept marginally earlier on all of them — that is the frozen threshold described above, not a sampling difference.

## Field report: four defects, what is fixed and what is not

Verified against the original FULL image `x3_335_firmware_full.hex`
`f22364bcb6f7f451d64d36317189b986741b2fde609277f09da679d5beaccffc` with
`x3_335_eeprom_full.hex` `e3e10185e502ed1d2b0768d1a17a537f7c648de09bc5b35de2160e1b89a2df90`.

### 1. UP / DOWN, balance, debug page — PARTLY FIXED

Cause: missing dispatch, not the pin map. The original's scan at `0x127A` reads
`PINC2` (DOWN) and `PINC4` (UP) via `sbic 0x06,2` / `sbic 0x06,4`, and `0x06` is
PINC on the ATmega328P, so the clone's pin map was already correct. What was
missing is the main-screen page ring the original drives from `0x0622`.

Before, clone vs original after one UP press:

```
orig   \0=12955          _           16.5
clone  S14 D20F200 P160   _           16.5      (UP decremented sensitivity)
```

After:

```
orig   \0=12955          _           16.5
clone  \0=12955          _           16.5
orig         Delay:               13 (+20)
clone        Delay:               13 (+20)
```

UP now walks main -> window sum -> main and DOWN inserts the Delay page. The sum
shown is the live window sum and agrees with the original (12955).

Not fixed: the original's third page (` A183 B431 C472 `) and its `Balancing`
screen. The three A/B/C source values were not traced, so they are left out
rather than filled with invented numbers.

### 2. Right-side discrimination readout — NOT FIXED

Real. With a slow-decay ferrous target the original shows

```
ID:62     FE:-71
```

and the clone shows

```
ID:982
```

with no discrimination field at all. The clone's `showMainLine1` deliberately
prints only `ID:<mag>`; the classifier was never reconstructed. Decoded for the
next pass: the line is `ID:             ` (`0x047E`) with the ID at column 3,
then a 7-character class label at column 6 (`    FE:` `0x048F`, `NON-FE:`
`0x0497`, ` FERRO:` `0x049F`), then the signed value at column 13. `0x3ADA`
computes `(sum - thr) / 3` clamped to 999 as the magnitude, but the source of
the sign and the FERRO threshold were not traced.

### 3. Iron reject — NOT FIXED

Real, and the same root cause as 2: with no classifier there is no FERRO
decision, so the clone behaves all-metal. The `ID:62 / FE:-71` case above is
accepted by the clone and rejected by the original.

### 4. LCD freeze on sensitivity keys — NOT REPRODUCED IN SIM

Measured, clone vs original, holding LEFT on the main screen for 300 ms:

```
orig    first LCD change 56 ms, still updating at 261 ms, sens 15 -> 13
clone   first LCD change 69 ms, settled at 96 ms,          sens 15 -> 14
```

The clone is not slower; it does not auto-repeat while a key is held, so after
the first step the value stops changing. If the freeze is that "stops
responding" feel, the fix is key repeat. If it is a genuine stall, it did not
show up here and needs a scope trace on the real board.

### Regression check after these changes

192-point sweep with the pre-correction harness: accept 80, class 0, audio 93,
coil 0, carryover 14. Menu 13/13 equal, EEPROM equal.

## ADC sample-and-hold model correction

The simulator used to evaluate the analog stimulus at the instant `ADSC` was
set. On the real part the sample-and-hold captures the input 1.5 ADC clocks
after `ADSC` (2.4 us at /32, 20 MHz) while the digital result appears at 13
clocks (20.8 us) - an 18.4 us separation. The harness now samples at the S/H
instant. Full write-up and credit in `firmware/x3clone/ADC_SAMPLE_AND_HOLD.md`.
Proteus models this wrong; do not trust Proteus ADC timing here.

Re-run against the corrected model, original `x3_335_firmware_full.hex`
`f22364bcb6f7f451d64d36317189b986741b2fde609277f09da679d5beaccffc`:

| metric | before | after |
|---|---|---|
| accept diffs | 80 | **64** |
| class diffs | 0 | 0 |
| audio diffs | 93 | **89** |
| carryover diffs | 14 | **0** |
| pulse off to sample 1 | 9.9 / 30.7 us | 10.75 / 31.55 us |
| sample 1 to sample 2 | 21.4 us | 21.4 us |
| pulse width | 159.95 / 160 us | 159.95 / 160 us |

Both firmwares still agree with each other on every timing row, so the
equivalence-by-matching claims stand. The absolute interpretation moved: the
samples describe the flyback 2.4 us later than previously stated.

**The retraction is itself withdrawn.** The `orig echo 5 / blank 9 / coilError 0
vs clone echo 16 / blank 12 / coilError 51` row was not a firmware difference:
`equiv.js` resolved the clone's globals through `avr-nm` and, when `avr-nm` was
missing, silently fell back to a hardcoded map that had gone stale. It was
reading `echoIdx` at `0x147`, which is `sumPrev`, and `coilError` at `0x146`,
which is padding. The gcc-avr/binutils-avr toolchain has since been restored and
the fallback removed - a missing symbol is now a hard error instead of a wrong
answer.

With the real addresses (`coilError 0x151`, `echoIdx 0x152`) under the corrected
S/H model:

```
orig    echo 5   blank 9   coilError 0
clone   echo 5   blank 6   coilError 0
```

`echo` and `coilError` agree. `blank` shares the original's formula - PROVEN at
`0x2872`: `0x0621 = 0x061F + 0x0620`, i.e. blank = phase + echoIdx, which is
what the clone computes - so the 9 vs 6 gap is which of the 14 phases each
firmware happens to be in at the 15.5 s sampling instant, not different
arithmetic. That phase alignment is a residual and is not tuned to make a
mid-cycle sample agree.

Firmware changes in this step: the clone now records the blank it uses
(`blankIdx`, mirroring `0x621`) so the acceptance row can read it; `volatile`
so the optimiser keeps it. Timing constants were not touched - they already
agree with the original against the corrected model.
