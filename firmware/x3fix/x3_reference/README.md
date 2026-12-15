# x3 reference reconstruction

This directory is the trustworthy x3 timing reference.  It contains:

- `x3_annotated.lst` — the complete `avr-objdump -D -z -b ihex -m avr:5`
  listing of the original `felezjoo full edit 3.35.hex`, with the acquisition
  path annotated in place.
- `x3_timing_core.c` — a reconstructed C source of the timing-critical core:
  pulse, blanking, ADC sampling loop, integration model, and EEPROM parameter
  handling.  Every function and constant is labelled `PROVEN` or `INFERRED`.
- `constants.md` — the extracted constants table with status and evidence.
- `Makefile` — builds the reconstruction to `../sim/x3_ref_recon.hex`.
- `acceptance.sh` / `acceptance.py` — compiles the reconstruction, runs it in
  the same avr8js harness as the original x3, and checks every timing row
  against ±1 µs.

## Why a reconstruction instead of a clone

The x3 3.35 “full edit” image is password/demo-locked in simulation: it stops
at a password/lockout screen and never reaches the TX loop.  The runnable x3
reference used for measurement is `FelezJoo_PI_v3_00.hex`, whose acquisition
path is structurally identical.  The reconstruction is therefore a
**behavioural** model of the PROVEN timing path, not a byte-for-byte clone.

## Function/constant status and reasoning

### `x3_blank()` — PROVEN

The x3 listing at `0x0988..0x099E` is the first-phase path:

```
988: nop
98a: ldi r24,5
98c: ldi r25,0
98e: sbiw r24,1
990: brne 98e
992: lds r30,0x0621
996: subi r30,1
998: sts 0x0621,r30
99c: cpi r30,0
99e: breq 9ae
```

The cycle count is 1 + 1 + 1 + 19 + 2 + 1 + 2 + 1 + 2 = **30 cycles = 1.5 µs**.
The repeat path at `0x09A0..0x09AC` adds **32 cycles = 1.6 µs** per phase.
The inline assembly in `x3_timing_core.c` reproduces these two paths; the six
extra `nop`s in the repeat path replace the `lds/sts/cpi` instructions that
the C/asm version does not need.

### `x3_adc_conv()` — PROVEN

The x3 uses single-conversion mode, not free-running:

```
964: lds  r30,0x007A
968: ori  r30,0x40
96a: sts  0x007A,r30     ; ADSC=1
96e: lds  r30,0x007A
972: andi r30,0x40
974: brne 96e            ; wait for ADSC to clear
```

ADCSRA is `0x85` (ADEN=1, ADATE=0, ADIE=0, ADPS=101).  ADPS=101 gives /32,
625 kHz, and 13 ADC clocks per conversion = **20.8 µs**.  The dummy conversion
before the pulse is the 25-clock first conversion (40 µs); the seven timed
conversions are 13 clocks each.

### `x3_params_load()` — INFERRED

The acquisition listing only consumes `r8:r9` as the pulse-width delay.  The
EEPROM read and validation are outside `0x0858..0x0AD0`.  The reconstruction
uses the observed x3 EEPROM map: word `0x0000` = frequency, word `0x0002` =
pulse width, defaults 200 Hz / 160 µs from the FULL EEPROM, ranges 35..999 Hz and 100..500 µs.
These are **INFERRED**, not proven by the quoted listing.

### `x3_period_top()` — INFERRED

The x3 period is measured as 14,281.0 µs.  The reconstruction uses Timer1 CTC
at /8 with `OCR1A=35702` for 70 Hz, which gives 14,281.2 µs.  Other rates use
the Timer1 /8 formula.  The exact x3 timer source is outside the quoted
acquisition listing, so this is **INFERRED**.

### `x3_integrate_phase()` — INFERRED

The x3 stores 98 raw samples per frame (14 phases × 7).  The exact tap
weighting is not in the quoted acquisition listing.  The reconstruction uses
a 4-tap / 23-sample model that mirrors the v16 downstream width.  It is
**INFERRED** and is not part of the timing acceptance test.

### `x3_sample_phase()` — PROVEN ordering

The order is proven by the listing:

```
980: cbi 0x05,2          ; PB2 low, TX on
982: movw r26,r8
984: rcall 0x698         ; pulse width
986: sbi 0x05,2          ; PB2 high, TX off
988..9AC                 ; blank
9B4..A96                 ; seven ADSC/poll/read sequences
```

## Acceptance

```
cd firmware/x3fix/x3_reference
./acceptance.sh
```

The script rebuilds `../sim/x3_ref_recon.hex`, runs the original x3 and the
reconstruction in `../sim/timing.js`, and prints the comparison.  Every row
must be within ±1 µs; samples/pulse must be 7.  Current result: all rows pass.

## Rebuild

```
make -C firmware/x3fix/x3_reference
```

This writes `../sim/x3_ref_recon.hex` (the harness firmware).

## Supplied x3 3.35 images

The four files below were supplied by the user as untracked files in the
repository root.  They are copied here verbatim; the root copies were left
untouched.

| Imported file | Original root name | Size | SHA256 |
|---|---|---:|---|
| `x3_335_eeprom_demo.hex` | `eeeev3.35 demo.hex` | 2,893 B | `774f1a01b9d7c3ab192958f440016883352bb874ce75fd60cfcc45c080156727` |
| `x3_335_eeprom_full.hex` | `eeeev3.35 full.hex` | 2,893 B | `e3e10185e502ed1d2b0768d1a17a537f7c648de09bc5b35de2160e1b89a2df90` |
| `x3_335_firmware_demo.hex` | `hex v3.35 demo.hex` | 92,173 B | `f7aca5e4e5a033f2e5c8316d02d3483d2bc35ed96489be2e5bdaa2be64c5cab7` |
| `x3_335_firmware_full.hex` | `hex v3.35 full.hex` | 92,173 B | `f22364bcb6f7f451d64d36317189b986741b2fde609277f09da679d5beaccffc` |

The EEPROM Intel-HEX images decode to the 1,024-byte
`eeprom_x3_335_demo.eep` and `eeprom_x3_335_full.eep` files in this directory.
The FULL image is the current timing reference: 200 Hz and 160 us.
