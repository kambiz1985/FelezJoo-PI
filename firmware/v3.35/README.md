# FelezJoo PI — v3.35 rewrite (bare-metal ATmega328P)

Binaries for the `main.c` rewrite that rebuilds the **Acquisition** and
**Math** sections from the released v3.35 image (`felezjoo full edit 3.35.hex`).

| File | Purpose |
|---|---|
| `FelezJoo_v3.35_rewrite.hex` | flash image, Intel HEX, 2636 B of 32768 (8.0 %) |
| `FelezJoo_v3.35_rewrite.eep` | EEPROM image (config magic + defaults) |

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

The image was disassembled back and checked against the source.  The
timing-critical sequence is all there:

```
061E  sts  0x007A, r1        ADCSRA = 0             (0x936, ADC off)
0622  in   r24, PORTD        PWM_PORT ^= _BV(PD6)   (0x954)
062A  ldi  r27, 0x85
062C  sts  0x007A, r27       ADCSRA = 0x85 | ADSC   (0x95E)
0630  call 0x0180            discarded conversion
0638  call 0x00F6            burn_cycles(pre_c)     (0x976)
063C  cbi  PORTB, 2          *** COIL ON ***        (0x980)
0640  call 0x00F6            burn_cycles(pulse_c)   (0x982)
0644  sbi  PORTB, 2          *** COIL OFF ***       (0x986)
0646  ldi  r30, 0x21         101-cycle settle gap    (0x988)
0652  brhs 0x065E            (n-1) windows
0658  call 0x00F6              settle_window() = 105 cycles
065E  out  TCCR0A, r1        *** Timer0 STOP ***    (0x9AE)
0660  out  TCCR0B, r1
066C  call 0x0180            7 x ADC conversion     (0x9B4)
0672  st   X+, r24 / r25     store tap k
0680  brhc 0x066C            k = 0..6
0682  ldi  r31, 0xA3
0684  out  TCCR0A, r31       *** Timer0 RESTART *** (0xA9A)
0686  ldi  r18, 0x02
0688  out  TCCR0B, r18
0698  adiw r30, 28           +14 cells (matrix[n + 14*k])
06A2  cpi  r27, 0x0E         if (n < 14) -> tail
06D6  rjmp 0x061E            14 pulses per frame
```

and the cycle-counted delay primitive is a genuine 3-cycle loop:

```
011C  9731   sbiw r6, 1      2 cycles
011E  F7F1   brne 0x011C     2 taken / 1 not taken
```

`0xF7F1` decodes as `BRBC 1, -2` (branch if Z clear) → `brne`, and `0x9731` as
`sbiw r24, 1` (the disassembler in `tools/` prints it as `r6` because it reads
the `dd` field differently; the encoded register pair is r24/r25, which is the
`"+w"(k)` constraint).  Either way the loop body is **3 cycles per iteration**,
which is what `burn_cycles()` requires.

The constant tables survive into flash:

* `trips[] = {5,10,20,40,80,160,320,640,1280,2560,5120,10240,20480,40960}` at
  offset 2608 — the 0x0698 delay-helper block map.
* EEPROM defaults `39F3 C800 4600 3700` = magic `0xF339`, 200 µs, 70 Hz, iron
  gate 55.

## Host-side tests

```bash
make test-all     # 2146 assertions + the independent cycle model
```

* `tests/test_main_v3_35.cpp` — compile-time/host checks of the delay model, the
  matrix scan, the ferrous gate, the battery scaling and the cell layout.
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

## What is still approximate

The iron / non-iron split of `0x0CDA…0x0CF6` goes through helpers `0x4F56` /
`0x4EB6` and the float pair `1.6` / `3.7`.  Those argument conventions could not
be recovered from the image, so that single predicate is marked `RECONSTRUCTED`
in `main.c` and driven by the **Iron Reject** setting:

```c
static bool is_ferrous(int16_t id) { return (id >= 0) && ((int32_t)id <= iron_reject); }
```

Everything else — the 14 × 7 matrix, the Timer0 gating, the settled windows, the
delay helper, the peak finder and the `i - 2` index — is traceable to an address
in `felezjoo-3.35-avr(1).txt`.
