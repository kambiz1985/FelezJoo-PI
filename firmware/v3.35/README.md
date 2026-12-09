# FelezJoo PI — v3.35 rewrite (bare-metal ATmega328P)

Binaries for the `main.c` rewrite that rebuilds the **Acquisition** and
**Math** sections from the released v3.35 image (`felezjoo full edit 3.35.hex`).

| File | Purpose |
|---|---|
| `FelezJoo_v3.35_rewrite.hex` | flash image, Intel HEX, 10528 B of 32768 (32.1 %) |
| `FelezJoo_v3.35_rewrite.eep` | placeholder; the firmware writes its own defaults on first boot (see below) |

The image contains the cycle-exact acquisition from v3.35 **and** the complete
v16.20 menu (23 items).  Flash it, and the detector boots with the v16.20
default settings because a blank EEPROM fails the magic/CRC check and is
programmed from `settings_defaults()`.  No separate `.eeprom` file is needed.

## How the HEX was produced

This environment has **no avr-gcc** (no apt package, and the xpack/zakkemble
tarballs are not reachable from the sandbox).  The image is therefore built with
[`@horang-corp/avr-gcc-wasm`](https://www.npmjs.com/package/@horang-corp/avr-gcc-wasm),
which ships `cc1plus`, `avr-as`, `avr-ld` and `avr-objcopy` as WebAssembly plus a
complete avr-libc (`libc.a`, `libm.a`, `libgcc.a`, `crtatmega328p.o`) and the AVR
headers — the same toolchain avr-gcc would use, just compiled to WASM.

```bash
npm install @horang-corp/avr-gcc-wasm
make hex-wasm          # -> firmware/v3.35/FelezJoo_v3.35_rewrite.{hex,eep}
```

Flags: `-mmcu=avr5 -DF_CPU=20000000UL -Os -std=gnu11 -ffunction-sections
-fdata-sections`, linked with `-Tdata=0x800100` (SRAM starts at 0x100 on the
ATmega328P, not 0x60) and `--gc-sections`.

`main.c` implements the EEPROM helpers (`ee_read_byte` / `ee_write_byte`) itself
because this libc is trimmed and does not export `eeprom_read_block` /
`eeprom_update_block` / `eeprom_update_word`.  The behaviour is the datasheet
sequence, not a simulation.

## Verification of the generated machine code

The image's own assembly listing (produced by the same `cc1plus` that writes the
HEX) was checked for the timing-critical sequence.  The acquisition lives in
`acquire_frame()` with `measure_step()` inlined, and the invariants are all
present:

```
cli                          interrupts off for the whole frame
sts  0x007A, r1              ADCSRA = 0            (0x936, ADC off)
in   r24, PORTD  / out       PWM_PORT ^= _BV(PD6) (0x954)
sts  0x007A, r5              ADCSRA = 0xA5 (0x95E)
call adc_convert_raw         discarded conversion
call burn_cycles(pre_c)      (0x976)
cbi  0x5, 2                  *** COIL ON ***      (0x980)
call burn_cycles(pulse_c)    (0x982)
sbi  0x5, 2                  *** COIL OFF ***     (0x986)
ldi  r30, 33                 101-cycle settle gap (0x988) -- constant
brne .L144                   (n-1) windows
ldi  r24, 105 / call         settle_window() = 105 cycles
out  0x24, __zero_reg__      *** Timer0 STOP ***  (0x9AE) TCCR0A
out  0x25, __zero_reg__                           TCCR0B
call adc_convert_raw         7 x ADC conversion   (0x9B4)
out  0x24, r4 / out 0x25,r3  *** Timer0 RESTART *** (0xA9A) 0xA3 / 0x02
adiw r30, 28                 +14 cells (matrix[n + 14*k])
rjmp .L150                   14 pulses per frame
```

and the cycle-counted delay primitive is a genuine 3-cycle loop:

```
ldi  r30, lo8(33)            33 = 32 + 1 for the ldi
1:   dec  r30                1 cycle
     brne 1b                 2 taken / 1 not taken  -> 3 cycles per iteration
```

which is what `burn_cycles()` requires.

Flash and RAM budget after the menu was added:

| | used | available |
|---|---|---|
| flash | 10528 B (32.1 %) | 32768 B |
| static RAM | 357 B | 2048 B |

## Host-side tests

```bash
make test-all     # 4228 assertions + the independent cycle model
```

* `tests/test_main_v3_35.cpp` — host checks of the delay model, the matrix scan,
  the ferrous gate, the battery scaling, the cell layout, the whole v16.20 menu
  (item list, defaults, clamping, value formatting, edit ranges, row rendering)
  and the detection decision layer (ground filter, speed window, Not-Sense,
  gold-model exemption, Integral floor).
* `tools/verify_main_timing.py` — a cycle model built from the v3.35 listing;
  it agrees with `main.c` exactly (pulse width 4115 cycles, tap spacing 426).

## Flashing

```bash
avrdude -c usbasp -p m328p -U flash:w:FelezJoo_v3.35_rewrite.hex:i \
                         -U eeprom:w:FelezJoo_v3.35_rewrite.eep:i
```

The image is a bare-metal program with its own reset vector, `main()` and
interrupt vectors.  It does **not** use an Arduino bootloader; either program it
with an ISP programmer as above, or check the fuse bits (the original firmware
also runs without a bootloader).

## The menu

`main.c` reproduces the v16.20 menu exactly: the same 23 items in the same
order, the same 2-row window, the same `>` cursor, the same right-aligned value
column and the same value formats (including the `A` prefix for the rows that
Auto mode is currently driving, `+n` / `Auto` for Delay, `n/3~` for the
calibration counters, `ncm` for the coil and `~` for the push-button rows).

| # | Item | Range / action |
|---|---|---|
| 0 | Auto | `RIGHT` runs the coil check and picks frequency + pulse width; `LEFT` turns Auto off |
| 1 | Frequency | 35..999 pps, step 1 (held: 10) |
| 2 | Pulse Width | 100..500 us, step 5 (held: 25), capped at 10 % duty for the rate |
| 3 | Delay | 0..250 us, step 1 (held: 5), 0 shows `Auto` |
| 4 | Ground | 0..10, 0 shows `OFF` |
| 5 | Integ.W | 10..200 us, step 2 (held: 10) |
| 6 | Speed | 1..10 |
| 7 | Soil Type | Wet / Norm / Rock |
| 8 | Hot Soil | ON / OFF |
| 9 | Iron Gate | 0..30 |
| 10 | Gold Sense | OFF / ON / ALL |
| 11 | Gold Cal | `RIGHT` learns the next of the 3 models |
| 12 | Clear Gold | `RIGHT` asks, then clears the models |
| 13 | Not Sense | `RIGHT` learns a silent target |
| 14 | NS List | `RIGHT` shows the learned entries one by one |
| 15 | Clear NS | `RIGHT` asks, then clears the list |
| 16 | Tone | 1..12, beeps the new pitch |
| 17 | Volume | 0..10, 0 shows `OFF` |
| 18 | Depth Cal | `RIGHT` measures the reference target |
| 19 | Coil Dia | 0..99 cm, step 5 (held: 10), 0 shows `Auto` |
| 20 | BackLight | 0..10, 0 shows `OFF`, PWM on OC0A |
| 21 | Contrast | 0..50, PWM on OC0B |
| 22 | Factory Rst | `RIGHT` asks, then restores the defaults |

**Every row is functional.**  The calibration rows drive real measurements
(`cal_run`, `ns_learn`, `ns_list_run`, `depth_cal_run`, `auto_cal_run`), not
placeholders: each one averages several real acquisition frames, learns the
target's index and amplitude, stores them with the settings CRC and shows the
result.  The detection path then uses those numbers — Not-Sense windows mute a
learned ID, Gold Sense exempts a calibrated model from the iron gate, Integral
sets the strength floor and widens the accept window, Ground runs a drift
tracker, Speed sets how many stable frames are needed and Hot Soil adds its 8 us
to the effective delay.

## What is still approximate

The iron / non-iron split of `0x0CDA…0x0CF6` goes through helpers `0x4F56` /
`0x4EB6` and the float pair `1.6` / `3.7`.  Those argument conventions could not
be recovered from the image, so that single predicate is marked `RECONSTRUCTED`
in `main.c` and driven by the **Iron Reject** setting:

```c
static bool is_ferrous(int16_t id)
{
    return (id >= 0) && ((int32_t)id <= iron_gate_eff());
}
```

v16.20 compares its gate against the FE value in the 0..990 domain; this
rewrite's `find_index()` publishes an index in 0..97, so the same setting is
mapped linearly onto that domain.  The direction — a larger Iron Gate rejects
more — is preserved and covered by tests.

Everything else — the 14 × 7 matrix, the Timer0 gating, the settled windows, the
delay helper, the peak finder and the `i - 2` index — is traceable to an address
in `felezjoo-3.35-avr(1).txt`.
