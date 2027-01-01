# x3 3.35 classifier - reimplementation spec

Derived from `x3_335_firmware_full.hex`, sha256
`f22364bcb6f7f451d64d36317189b986741b2fde609277f09da679d5beaccffc`, by
runtime instrumentation under `sim/felezsim.js`. Every address below was
observed at runtime; offsets were never computed by hand (three hand-computed
offsets in earlier sessions were all wrong).

Status tags: **[P]** proven with runtime evidence, **[E]** empirical rule with
measured evidence but no code path, **[U]** unknown.

## 1. Display map

| field | row | cols | print site | source |
|---|---|---|---|---|
| `ID:nn` | 1 | 3-4 | `call 0x4b68` at **0x31ac**, r24=4, fmt `"%u "` @0x03DE | byte at `0x03F8` |
| `FE:-nn` | 1 | 13-15 | `call 0x4b68` at **0x342c**, fmt `%c%u` @0x04A7 | see section 5 |
| magnitude | 2 | 4 | `call 0x4b68` at **0x39c4** | `0x053D`/`0x053E` |

`ID` and `FE` are on **line 1**. Any harness that parses line 2 for the class
reads nothing (this produced a false "class diffs 0" in an earlier session).

## 2. Sampling and accumulation **[P]**

20-phase loop at **0x2f52..0x2ffc** (`cpi r26,0x14`). Per phase, three 32-bit
accumulators are updated via `0x50c4` from per-phase tables:

```
acc1 @ Y+24..27   <- table @ Y+0x0EE   (channel 3)
acc2 @ Y+28..31   <- table @ Y+0x116   (channel 2)
acc3 @ Y+32..35   <- table @ Y+0x13E   (channel 1)
```

Table stride is 0x28 (20 x u16). The offsets are **positive**; an earlier
version of this document had them negative, which was wrong.

The tables hold **baseline-subtracted** samples, not raw ADC values. They are
written at 0x2ee6/0x2ee8 (ch1), 0x2f04/0x2f06 (ch2), 0x2f22/0x2f24 (ch3) as

```
table[phase] = raw_sample - baseline      gated to 0 < v < 1500
```

with baselines at `0x0541`/`0x0543`/`0x0545`. See section 9.

## 3. A, B, C **[P]**

```
A = isqrt(acc1)   store at Y-0x166  (== 0x03EF)   writer pc 0x3066
B = isqrt(acc2)   store at Y-0x168  (== 0x03F1)   writer pc 0x3046
C = isqrt(acc3)   store at Y-0x16A                (not used by the ID)
```

`isqrt` is **0x5170**: `ldi r19,0x20` then a 32-iteration shift-and-subtract
loop (`add r26,r26 / adc ... / sub r0,r30 / brcc`). Input 32-bit, output 16-bit.
A, B, C are therefore RMS values, in 0..65535.

## 4. ID **[P]**

At **0x30c8..0x311e**:

```
A -> 0x4e42 (int -> float)
B -> 0x4e42 (int -> float)
0x4ff2  float divide      A / B
0x4f56  float multiply by 0x42C80000 = 100.0f
0x4dd0  float -> int      (truncation)
0x311c/0x311e  store u16 byte-wise into 0x0543
```

So:

```
ID = trunc(100 * A / B)          (displayed as min(ID, 99))
```

The clamp is at **0x3120..0x313e**: if `0x0543 >= 100` then `r30 = 99`, stored
to `0x03F8`; the print loads `ld r30,Z` with `Z = 0x03F8` at **0x319e**.

Verified exact (no tolerance) at tau 20/35/60/90/300 and held-out 45/120/200.

**Float is present.** A reimplementation on an integer-only MCU must match
`__divsf3`/`__mulsf3`/`__fixsfsi` semantics, or use the integer identity
`ID = floor(100*A/B)`. For A, B <= 65535 the products fit exactly in a 24-bit
mantissa, so the two agree except within about 1e-7 of an exact boundary.

## 5. FE value **[U] - not closed**

Printed by `0x342c` from cell `0x062B`, but `0x062B` is **not** the printed
number: at print time the cell holds about 3400 (e.g. 3401 at tau 35) while
the display shows `-73`.

Writers of `0x062B`: **0x2cd0, 0x33ca, 0x387e**. `0x33ea` applies
`0x062B := 99 - 0x062B`. Observed writes:

```
tau 20   w33ca -> 81, w387e -> 4, w33ca -> 82      printed 82
tau 35   w33ca -> 73, w387e -> 5, w33ca -> 72      printed 73
tau 60   w33ca -> 68, w387e -> 6, w33ca -> 69      printed 69
tau 90   w33ca -> 65, w387e -> 6                   printed 65
tau 300  w33ca -> 60, w387e -> 6, w33ca -> 61      printed 61
```

The printed magnitude tracks the `0x33ca` writes within +/-1, but the exact
transformation (sign, scale, and the role of the `99 - x` step) is **not
established**. Do not reimplement FE from this spec.

## 6. Class rule **[E] - empirical only**

Measured over the shape sweep (amp 80.3, sign -1):

| tau | ID | class shown |
|---|---|---|
| 20 | 22 | NON-FE |
| 35 | 43 | FE |
| 60 | 62 | FE |
| 90 | 72 | FE |
| 150 | - | NON-FE |
| 300 | 90 | NON-FE |

The data is consistent with a band on ID: **FE iff 25 <= ID <= 75**, NON-FE
otherwise (matches the field report's "iron band 25..75, foil <25, big >75").
This is an **empirical fit to measured class strings**, not a code path. The
threshold cells have not been located.

Held-out verification (targets not used to choose the band):

```
tau   ID   shown     predicted   match
 45   53   FE        FE          yes
 50   56   FE        FE          yes
110   77   NON-FE    NON-FE      yes
120   78   NON-FE    NON-FE      yes
200   86   NON-FE    NON-FE      yes
```

Combining all measurements, the observed class boundary constraints are:

- FE is shown at ID 43, 53, 56, 62, 72  -> lower threshold in (22, 43]
- NON-FE is shown at ID 22, 77, 78, 86, 90 -> upper threshold in [72, 77)

The band 25..75 satisfies both. Note this is a *display* rule over the ID, and
the ID itself saturates at 99, so the upper threshold is unreachable once
A >= B.

FERRO was never reached by any stimulus tried (ferrous, non-ferrous, tau up to
1500), so the FERRO branch is **[U]** entirely.

## 7. Reimplementation risk list

1. **Same 32-bit accumulation and same integer `isqrt`.** A different sqrt
   (e.g. float sqrt) shifts A/B by a count at the boundaries.
2. **Truncate, do not round.** `ID = trunc(100*A/B)`. A rounding
   reimplementation differs near exact boundaries.
3. **`min(ID, 99)` collapses every target with `A >= B`.** The display cannot
   distinguish those; a reimplementation must clamp identically or it will
   look "better" than the original and fail equivalence.
4. **`B = 0`.** With no signal, the original runs the float divide. Match its
   result (and the surrounding guard) rather than special-casing 0.
5. **Q16.16 vs `__divsf3`.** A Q16.16 ratio gives
   `floor(100*A*65536/B)/65536`, which can differ by one count at exact
   boundaries. Prefer plain `floor(100*A/B)` in 32-bit integer maths.
6. **FE and the class rule are not reimplementable from this document.**

## 8. Known-unknowns

- **FE transformation** (G1): sign, scale, and the `99 - x` step at `0x33ea`.
  Missing evidence: the value pushed to `0x4b68` at `0x342c` traced back
  through `0x3412..0x3426` with before/after register capture.
- **Class decision** (G2): the inequality and the threshold cells. Only an
  empirical ID band is available.
- **FERRO**: never reachable with the stimulus model used.
- **ADC feed** (G3): which code fills the per-phase tables at `Y-0x0EE`,
  `Y-0x116`, `Y-0x13E` from ADC samples, and the window gating. Not traced.

## 9. Sample feed (G3) - partially traced

Two stages, both observed at runtime:

**Stage 1 - sampling (0x4050..0x414a).** A loop over the phase counter reads a
per-phase table at `Y+0x3A` (`call 0x51dc` at 0x40d6) and accumulates each entry
into the three 32-bit accumulators via `0x50c4` (0x40e6). When the loop ends:

```
4110  0x5170(Y+32..35) -> Y+50   raw sample, channel 1
412a  0x5170(Y+28..31) -> Y+48   raw sample, channel 2
4144  0x5170(Y+24..27) -> Y+46   raw sample, channel 3
414c  r21 < 29                   loop bound
```

**Stage 2 - baseline subtraction (0x2e80..0x2f24).**

```
2e80  r12:r13 = (Y+50:51) - 0x0541     ch1 sample - ch1 baseline
2e92  0x0537  = (Y+48:49) - 0x0543     ch2
2eaa  0x0539  = (Y+46:47) - 0x0545     ch3
2ec2  if value == 0            -> skip (0x306a)
2ec8  if value >= 1500 (0x05DC) -> skip
2ed4  Z = Y+0x13E + 2*phase ; store -> ch1 table
2efc  Z = Y+0x116 + 2*phase ; store -> ch2 table
2f1a  Z = Y+0x0EE + 2*phase ; store -> ch3 table
```

So the gating is: **a phase entry is stored only when `0 < sample - baseline <
1500`**, and the three baselines are the same cells (`0x0541`/`0x0543`/`0x0545`)
that the 13-phase accumulator at `0x2ddc`/`0x2e02`/`0x2e28` updates - which is
why `0x0543` is time-shared with the ID.

**Not traced:** the writer of the `Y+0x3A` table, i.e. the edge from the ADC
conversion result to that table. This is the remaining gap for a full
ADC-to-class model.

## 10. ADC read and sample table (G3, session 14)

**ADC conversion site: 0x44d8..0x451e.**

```
44d8  r30 = ADCSRA (0x007A) ; ori 0x40 (ADSC) ; sts   start conversion
44e2  poll ADCSRA bit 6 until clear                   wait for completion
44ea  r30:r31 = ADCL:ADCH (0x0078:0x0079)             raw result
44f6  call 0x4e42                                     int -> float
44fa  load float constants (r25:r24 = 0x3E,0x8E; r23:r22 = 0)
4502  call 0x4f56                                     float multiply
4506  load 0x40533333 = 3.3f
450e  call 0x4eb6                                     float divide
4512  X = Y-0x16C
4518  call 0x4dd0                                     float -> int
451c  st X+,r30 ; 451e st X,r31                       store u16
```

Immediately before it, `0x44d0` writes `0x0543` - this is the fourth of the eight
`0x0543` writers, and the one on the acquisition path.

**Sample table writer: 0x392c / 0x392e.**

```
38f0  0x053D = r30:r31                 magnitude accumulator
3900  if (0x053D >= 1000) 0x053D = 999 clamp
3914  Z = Y+0x34 + 2*r20               table base Y+0x34, index r20
392c  st Z,r26 ; 392e std Z+1,r27      store u16 entry
3930  0x053D = 0                       reset after store
393a  0x061F = 0                       reset phase counter
```

Note the reader at `0x40cc` uses `Y+0x3A` while the writer uses `Y+0x34`; with
Y=0x287 that is 0x2C1 vs 0x2BB, a 3-entry offset. The reason for the offset was
not established, so treat the base as measured per side rather than derived.

**Cadence (measured, 2 s window at tau 60):** exactly **one** table write, at
entry index 3, value 324. This table is written rarely - it is not a per-frame
buffer. A 20 ms watch sees nothing, which is why session 13 missed it.

**Still open:** the link from the ADC store at `Y-0x16C` to the `0x053D`
accumulator that feeds this table. `0x053D` has eight writer sites (0x0a4e,
0x2986, 0x2d1a, 0x38f0, 0x390c, 0x3932, 0x3970, 0x399a) and the path between
them was not traced. So the chain is proven from the sample table onward, and
proven from the ADC to `Y-0x16C`, with one gap in between.

## 11. Final state of the ninth edge - CLOSED-AS-IS

Address-watch on `0x053D` over 2 s at tau 35 and 60, logging pc, old, new,
delta and the concurrent `Y-0x16C` value at every change.

### Decisive negative result

**`0x44ea` fires zero times in 2 s at both taus.** The ADC read site named in
section 10 is therefore **not on the live acquisition path** - it is reached
only in some other mode (menu/calibration). Section 10's framing of it as "the
ADC conversion site" was too strong; the code is real but it is not the path
that feeds the classifier in normal operation.

`Y-0x16C` likewise holds a constant (15934) throughout, so the scaled sample
from that path is stale and unused in these runs.

### Measured writer table for 0x053D (tau 60, 2 s)

```
pc       fires  deltas seen        meaning
0x2986     171   +1, +172          low-byte accumulate (the live adder)
0x2d1a      29   -40               byte store
0x2d1e      29   +512              high byte
0x38f0      28   -137              byte store
0x38f4      28   -512              high byte
0x3932      28   -68               zeroing low byte (after table store)
0x3936      28   -256              zeroing high byte
0x3970      84   +68               low byte -> 68
0x3974      84   +256              high byte -> 324
0x399a      28   -136              byte store
0x399e      28   -512              high byte
```

The cycle is visible: `0x3970/0x3974` set `0x053D = 324`, `0x392c/0x392e`
store 324 into the table, `0x3932/0x3936` zero the cell, and `0x2986`
accumulates `+1` repeatedly (171 times) in between.

`0x2986` is the only site whose delta is a repeated `+1` accumulation, so it is
the live adder. But its **addend is 1, not the scaled ADC sample**, and the
ADC path that would supply that sample does not fire. So the ninth edge cannot
be closed from the evidence available: there is no observed link from any ADC
conversion to the `+1` accumulation.

### Conclusion

**The reverse-engineering line is closed as-is.** The pipeline is proven from
the sample table onward and the ID formula is proven and tested; the raw-signal
to sample-table link is not, and no further reverse sessions are authorised.

This does not affect the product path: the classifier can be built from the
proven pipeline (sample table -> accumulate -> isqrt -> baseline subtraction ->
phase tables -> A/B -> `trunc(100*A/B)`), and only bit-exact parity *from a raw
analogue signal* depends on the unclosed edge.
