# ID/FE classifier: oracle data and what it does not yet tell us

Status: **not derived, not implemented.** This note records the measurements so
the next attempt starts from data instead of from scratch. No firmware change
came out of this session.

Oracle: `firmware/x3clone/classifier_oracle.json`, 120 rows, produced by
`sim/` against the ORIGINAL FULL image `x3_335_firmware_full.hex`
`f22364bcb6f7f451d64d36317189b986741b2fde609277f09da679d5beaccffc`, corrected
S/H harness, grid = sign {-1,+1} x amp {8.7,15.2,26.4,46.1,80.3} x tau
{5,8,12,16,20,25,30,35,45,60,75,90}.

## What the oracle establishes

### 1. ID is a function of decay shape, not amplitude

At fixed tau the ID is the same across amplitude, e.g.

| tau | amp 26.4 | amp 46.1 | amp 80.3 |
|---|---|---|---|
| 30 | - | 38 | 38 |
| 60 | 61 | 61 | 62 |
| 90 | 71 | 72 | 72 |

So ID is a shape/discrimination index, not a strength reading. That is why the
ratio to magnitude drifts (0.32 -> 0.17): magnitude grows with amplitude while
ID tracks tau.

### 2. The class is time-dependent, and my first sample was wrong

Polling every 150 ms with a ferrous target (sign -1, amp 80.3):

```
tau 35   ID:43 NON-FE:-72 | ID:43 FE:-72 | ID:43 FE:-73 | ... (settles FE)
tau 60   ID:62 NON-FE:-68 | ID:62 FE:-68 | ...             (settles FE)
tau 90   ID:72 NON-FE:-65 | ID:73 FE:-65 | ...             (settles FE)
```

The first displayed frame says NON-FE and the next frame says FE. The `cls`
column in `classifier_oracle.json` is the FIRST class seen, so it reads NON-FE
for every row; the steady state for every sign -1 row that displays anything is
FE. Treat `cls` in the JSON accordingly - it is a transient, not a verdict.

### 3. ID jitters by one count frame to frame

tau 90 alternates 72/73; tau 35 goes 43 then 44. Any "reproduce every ID to the
digit" test must therefore compare against a *specific frame*, or accept a
one-count band. Comparing a single sampled instant will produce spurious
mismatches.

### 4. The grid never reaches FERRO, and non-ferrous targets never respond

No row in 120 produced FERRO. Worse, every sign +1 (non-ferrous) row shows no
response at all - the display stays `S15 D20F200 P160`. Under this stimulus
model the original only reacts to a *reduction* in the summed window, i.e. the
iron/negative path. So this grid cannot characterise FERRO, and it cannot
characterise the non-ferrous accept path either.

That is the blocker: the iron-reject decision (defect 3) needs stimuli that
actually reach FERRO, and my parameterisation does not produce them. The
stimulus model's `sign`/`tau`/`amp` axes are not the same axes the firmware
classifies on.

## What is needed next

1. Widen the stimulus axes so FERRO is reachable - most likely the class depends
   on the ratio of early to late window energy, so the grid has to sweep decay
   *shape* independently of total energy (e.g. two-exponential or piecewise
   decay), not just amp x tau.
2. Fix the time base: sample the steady-state class, and compare ID against a
   fixed frame index.
3. Only then attempt the float routine near `0x0547`. The magnitude is already
   PROVEN (`0x3ADA`: `(sum - thr) / 3`, clamped 999). ID and the signed FE value
   are computed elsewhere and were not located.

## Harness defect found while doing this

`equiv.js`'s `decision()` looks for `FE` / `NON-FE` / `FERRO` on line 2 only,
but the original prints the ID/FE line on **line 1**. So the sweep's
"class diffs 0" never actually compared a class - it compared two NONE values.
That number should not be trusted, and the check needs fixing before it is used
as evidence again.

## Update: parser fixed, oracle rebuilt, structure found (still not derived)

### The old "class diffs 0" is retracted, with numbers

`equiv.js` `decision()` now scans both LCD lines. Re-running the 192-point
sweep against the original `f22364bc...accffc`:

| metric | reported before | TRUE value |
|---|---|---|
| class diffs | 0 | **154 / 192** |
| accept diffs | 64 | **22** |
| carryover diffs | 2 | **151** |
| audio diffs | 89 | 89 |
| coil diffs | 0 | 0 |

The class number was vacuous; the clone genuinely misclassifies most of the
grid. Accept and carryover also moved because `alert` depends on the class.

### The oracle, rebuilt correctly

`classifier_oracle.json` is now 36 rows: sign {-1,+1} x amp {26.4,46.1,80.3} x
tau {20,35,60,90,150,300}, sampled at a pinned frame (900 ms) with a second
sample 50 ms later to expose the +/-1 jitter band.

### What the structure actually is

**ID is a function of decay shape alone, saturating near 100.** Identical across
amplitude at each tau:

| tau | amp 26.4 | amp 46.1 | amp 80.3 |
|---|---|---|---|
| 20 | - | 22 | 22 |
| 35 | 43 | 43 | 43 |
| 60 | 61 | 61 | 62 |
| 90 | 71 | 72 | 73 |
| 150 | 81 | 82 | 82 |
| 300 | 90 | 90 | 90 |

Extending tau to 1500 drives ID to 97, so ID is bounded by ~100 - which matches
the "1..100" range in the field report. It is a shape index, not a strength.

**FE / NON-FE is a band in tau, not a monotone split.** At amp 80.3:

```
tau  20 -> NON-FE   tau  35 -> FE   tau  60 -> FE   tau  90 -> FE
tau 150 -> NON-FE   tau 300 -> NON-FE
```

Both a very fast decay and a very slow decay read NON-FE; only the middle reads
FE. That is phase-angle style discrimination, and it means any implementation
must reproduce the *band*, not a threshold.

**FERRO is still unreachable.** No row in 36 (or in the earlier 120, or at tau
up to 1500) produced FERRO.

**Non-ferrous targets produce no ID at all.** Every sign +1 row has `id: null`
and class NONE. So the clone's "all-metal" behaviour has no oracle to match on
this axis: the original simply does not report a non-ferrous target under this
stimulus model.

### Why no closed form was shipped

Fitting ID against tau, best achievable:

| form | max error | mean error |
|---|---|---|
| A - B*exp(-t/T) | 4.15 | 2.51 |
| 100*(1-exp(-(t/T)^p)) | 5.26 | 3.60 |
| 100*t/(t+K) | 6.63 | 3.70 |
| a*ln(t)+b | 36.87 | 21.81 |

Nothing reproduces the oracle within the one-count band, so ID is not a function
of tau alone - it is computed from the actual window samples, and the exact
expression lives in the float routine that has still not been located. Shipping
the best fit would fail the stated bar, so it was not shipped.

### Named blocker

The magnitude is PROVEN (`0x3ADA`, `(sum-thr)/3` clamped 999). ID, the signed FE
value and the FE/NON-FE/FERRO band are computed elsewhere and were not found in
this session. The next attempt should locate the routine that writes the ID
digits - the display path is known (`0x3B1C` prints `0x0547`; the ID/FE line is
built from `0x047E` + label at col 6 + value at col 13), so instrumenting that
print site to dump its input registers is the shortest route to the formula.

## Inside-out trace: the ID chain is PROVEN, the FE band is not

Instrumented the original under avr8js (`pcWatch` + `onLcdChar` hooks added to
`felezsim.js`) and read the disassembly. The ID is **not a float calculation** -
it is an integer accumulator. Proven chain:

### 1. What the screen shows is 0x0543

Hook: at every digit written to line 1, dump all of SRAM and look for a cell
equal to the displayed number. Across tau 35 / 60 / 300 the only stable match is
**`0x0543`** (u16):

```
tau 35   line1 "ID:43     FE:-73"   -> 0x0543 == 43
tau 60   line1 "ID:62     FE:-68"   -> 0x0543 == 62
tau 300  line1 "ID:90 NON-FE:-61"   -> 0x0543 == 90
```

### 2. ID = 511 - r9:r8   (PROVEN, 0x2878-0x2884)

```
2878: ldi r30,0xFF ; ldi r31,0x01     ; 0x01FF = 511
287c: sub r30,r8   ; sbc r31,r9       ; 511 - r9:r8
2880: sts 0x0543,r30
2884: sts 0x0544,r31
```

### 3. r9:r8 is an accumulator, clamped to [100,500]   (PROVEN, 0x14aa-0x14cc)

```
149a: cpi  r30,0x01                   ; mode 1 only
14a0: muls r17,r26   (r26 = 5)        ; r17 * 5, sign extended
14aa: add  r8,r30  ; adc r9,r31       ; r9:r8 += 5 * r17
14ae: cmp  r9:r8, 100  -> below: r30:r31 = 500
14be: cmp  500, r9:r8  -> above: r30:r31 = 100
14cc: movw r8,r30                     ; r9:r8 = clamp(r9:r8, 100, 500)
```

So ID ranges over 511-500 = 11 to 511-100 = 411, and the values actually
observed (22..97) sit inside that.

### 4. The only other writer of r8:r9 is 0x08ea

`0x08ea: movw r8,r30` sets it from the calibration call at `0x08da` (`call
0x50f0`): if the call returns 7660 (`0x1DEC`) the value is kept, otherwise
r9:r8 = 11. That is the boot-time seed; the per-frame accumulator above then
moves it.

## What is still missing

The accumulator steps by `5 * r17` per frame, so the settled ID is a function of
**r17**. `r17` is described in the clone as the iron/negative threshold
(`thrNeg`), but if it were a constant per sensitivity setting the ID could not
vary with target shape, and it clearly does (22 -> 90 across tau). So r17 is
itself signal-derived and I have not traced where it is computed.

That is the single remaining link. With it, ID is a two-line integer
computation - no float anywhere.

The FE/NON-FE/FERRO rule is a separate, still-untraced decision. Measured shape
of it (steady state, amp 80.3): tau 20 NON-FE, 35/60/90 **FE**, 150/300 NON-FE.
FERRO was never reached on any grid tried.

## Not shipped

No firmware change. The ID chain is proven but cannot be implemented faithfully
until r17's derivation is known, and the FE/FERRO rule is not derived at all.
Shipping the ID with a guessed r17 would reproduce the display only by
construction and would be a fit, not a derivation.

## CORRECTION: the 511 - r9:r8 chain above is WRONG

The "PROVEN ID chain" recorded earlier in this file does not survive checking.
Two facts kill it:

**1. `0x0543` is shared scratch, not an ID cell.** It has eight writers
(`0x094c`, `0x2880`, `0x2da8`, `0x2e0e`, `0x3c98`, `0x3d10`, `0x3d88`, `0x44d0`)
and is read in dozens of places. Finding `0x0543 == ID` at the instant the digit
is drawn only shows it held the value being printed - the display path uses it as
an argument, so the match is expected for any value printed that way. It does not
identify the source.

**2. `r17` is not signal-derived - it is a key.** At `0x1418`:

```
1418: sbic 0x06,5      ; 0x06 = PINC; skip if PINC5 clear
141a: rjmp 0x1420
141c: ldi  r30,0xFF    ; -1  (key pressed)
1420: ldi  r30,0x01    ; +1  (key released)
1422: mov  r17,r30
```

So the accumulator at `0x14aa` steps `+/-5` per frame **driven by a key**, and
is clamped `[100,500]`. That is a setting ramp, not a classifier. It cannot
explain an ID that varies 22..90 with target shape.

Conclusion: ID is computed somewhere else, and the previous session's claim that
"there is no float, it is an integer accumulator" is **not established**. It may
still turn out to be integer, but this chain does not show it.

## Harness bug that caused a silent no-op

`pcWatch` keys must be **word** addresses (`byteAddr >> 1`): `cpu.pc` in avr8js is
word-addressed. The first trace hooked byte addresses and silently fired zero
times, which read as "the code never executes". Verified by hooking a known-hot
site (`0x23ab >> 1`). Any future trace must use `addr >> 1`, and a trace that
fires zero times should be treated as a wiring error, not as evidence.

With the addressing fixed, the number-print routine `0x4b68` is reached from
`0x22de`, `0x1a17`, `0x1c17` and `0x180d` (word), and the string-print routine
`0x4814` from `0x1dce`, `0x22ce`, `0x18ce`, `0x1a00`, `0x1c08`, `0x1cce`,
`0x190d`. Those are the real call sites to work from - the earlier static reading
of `0x3402`/`0x342c` was one of several and not the ID line.

## Status of the requested items

Nothing from the nine-item spec was implemented. Tracing r17 and the print path
consumed the session, and the premise it rested on turned out to be false. No
firmware change, no hex change.

## Session 7: ID print site FOUND (0x31ac); source load unresolved - OPEN

Charter note first: the charter said "ID number printed on line 1 (value at col
13)". In `ID:62     FE:-68` the ID is at **col 3-4** and col 13 holds the FE
value. I traced both; the ID site is below.

### Harness gate (passed, after fixing the charter's address)

`pcWatch` keys are WORD addresses. The charter's gate `0x23ab>>1` fires **zero**
times. The observed pc at an LCD write is 0x23ab (word) = byte 0x4756, so the
correct key for that hot site is `0x23ab` - which fires 238 times in 500 ms.
Recorded: a zero-fire trace here is a wiring error, not evidence.

### Print sites, from static enumeration of all 24 `call 0x4b68`

Each site loads its value into r31:r30 immediately before the call, so the source
is visible statically. Hooked all 24 and captured column (r24) + value:

```
tau 35  "ID:43     FE:-73"
   0x31ac col=4 values=[43]        <- ID          (col 4)
   0x342c col=8 values=[72,73]     <- FE value
   0x39c4 col=4 values=[184]       <- magnitude (line 2)
tau 60  "ID:62     FE:-68"
   0x31ac col=4 values=[62]        <- ID
   0x342c col=8 values=[68,69]     <- FE value
   0x39c4 col=4 values=[324]       <- magnitude
```

So **the ID is printed by `0x31ac`**, and only that site prints the ID value. This
is the site to work from - not `0x3402`/`0x342c` (which is the FE value) and not
`0x0543`.

### The source load, and why it does not reconcile - OPEN

```
3188: push 0x0643            ; dest buffer
3190: push 0x03DE            ; format "%u "
3198: movw r30,r28
319a: subi r30,0x8D ; sbci r31,0xFE   ; Z = Y - 0x0173
319e: ld   r30,Z                      ; <-- the ID byte
31a0: eor  r31,r31
31a6: call 0x51ec                     ; push value
31aa: ldi  r24,4                      ; column 4
31ac: call 0x4b68
```

Runtime at `0x31ac` gives r30 = 43 / 62 / 90 (the displayed IDs) - so the value
does reach the call. But at `0x319e` the same pass shows Y=0x285, address
Y-0x173 = **0x0112**, and the byte there is **60 in all three runs**, not 43/62/90.

So either the effective Z differs from my reconstruction, or the byte is written
between the load and the print, or the `call 0x51ec` at 0x31a6 supplies the
printed value from the stack rather than r30. I did not resolve which, so I am
not naming a source cell. **No provenance claim is made for the ID.**

### Status

Table edges established: col-4 digits <- `0x31ac` (DYNAMIC, log
`trace/t2_all.js`) <- `ld r30,Z` at `0x319e` (STATIC). Missing: the
`0x319e`-to-call edge, which fails reconciliation above. No firmware change, no
hex change; oracle and sweep untouched.

### OPEN item resolved: the ID is a byte at a VARYING address

Hooking the instruction *after* the load (`0x31a0`) instead of the load itself
settles it:

```
tau 35   r30 = 43   r31 = 3   -> Z was 0x032B, value 43  = displayed ID
tau 60   r30 = 62   r31 = 3   -> Z was 0x033E, value 62  = displayed ID
```

So the `ld r30,Z` at `0x319e` does supply the printed ID, and my earlier
"Y - 0x0173 = 0x0112, byte 60" reconstruction was wrong: the effective Z is not
Y-0x173 in the path that actually prints. The address **varies with the target**
(0x032B at tau 35, 0x033E at tau 60 - 19 bytes apart), which is why every fixed
cell I tried (0x0543, 0x0112) failed and why a value-match search could never
have found it.

Provenance so far, tagged:

```
col-4 digits  <- 0x31ac (call 0x4b68, col 4)          DYNAMIC  trace/t2_all.js
              <- ld r30,Z at 0x319e                    STATIC   .lst
              <- Z = 0x032B / 0x033E (varies)          DYNAMIC  /tmp/id3.js
              <- ?  index computation                  MISSING
```

The remaining link is the index that selects 0x032B vs 0x033E. The addresses
differ by 19 for a tau difference of 25, so it is not a plain per-unit table
stride; the index expression needs tracing from the code that writes those
bytes. Not guessed, not implemented.

## Session 8: the ID chain is closed to the display; last edge OPEN

### Errata (as required by the charter)

1. **"col 13" was wrong.** In `ID:62     FE:-68` the ID digits are at **row 1,
   col 3-4**. Col 13 holds the FE value, which is printed by a different call
   (`0x342c`, format `%c%u` at `0x04A7`, value from `0x062B`).
2. **The harness gate key is WORD `0x23ab`, not `0x23ab>>1`.** `0x23ab>>1` fires
   0 times; `0x23ab` fires 238 times in 500 ms. `cpu.pc` is word-addressed, and
   the observed pc at an LCD data write is `0x23ab` (word) = byte `0x4756`.
3. **Retraction of my own session-7 claim that "Z varies" (0x032B/0x033E).** I
   read `r31:r30` *after* the `ld`, so the low byte was already the loaded value.
   Read before the load, **Z = 0x03F8 in every run**. The address does not vary.
   Session 6's observation that `0x0543` tracked the ID was also closer to the
   truth than my retraction of it.

### The chain (each edge tagged)

```
0x0543                       (u16, accumulated per phase)
  |  clamp to 99
  v
0x3120: lds r26,0x0543 ; lds r27,0x0544
0x3128: cpi r26,0x64 ; cpc r27,0    ; >= 100 ?
0x3130: ldi r30,0x63                ;   yes -> 99
0x3134: lds r30,0x0543              ;   no  -> low byte
0x313e: st X,r30                    ; frame slot == 0x03F8      STATIC
  |
  v
0x03F8                       (byte)                            DYNAMIC (t4_writer)
  |  0x3198: movw r30,r28 ; 0x319a: subi/sbci -> Z = 0x03F8
  |  0x319e: ld r30,Z
  v
r30 -> 0x31a6 call 0x51ec (push) -> 0x31aa ldi r24,4 -> 0x31ac call 0x4b68
  |  format "%u " at 0x03DE, column 4                            DYNAMIC (t2_all)
  v
row 1, col 3-4 digits
```

Verified end-to-end at three targets, at every ID print event:

```
tau 35   printed 43   0x0543 = 43   0x03F8 = 43
tau 60   printed 62   0x0543 = 62   0x03F8 = 62
tau 300  printed 90   0x0543 = 90   0x03F8 = 90
```

Covariance holds: the printed digits, `0x0543` and `0x03F8` agree at every event,
and all three change together when the target changes.

### OPEN: what fills 0x0543 (the last edge)

`0x0543` is accumulated in a 13-phase loop, and it is written 125 times inside a
single 600 ms window, so it is a live running sum rather than a settled value:

```
2db8: 0x061F = 0                        ; phase
2dc6: pointer = 0x046F + 2*phase ; call 0x51dc ; 0x0541 += value
2df0: pointer = 2*phase - 0x0493 ; call 0x51dc ; 0x0543 += value
2e16: pointer = 2*phase - 0x04B7 ; call 0x51dc ; 0x0545 += value
```

Captured at runtime (tau 60): the pointer passed to the `0x0543` accumulator is
**120, 190, 278, 384, 507, 648, 806** for phases 0..6 - deltas 70, 88, 106, 123,
141, 158, i.e. growing, not a 2-byte stride - and the addends are 355, 372, 389,
407, 424, 441, 458 (step 17). My static reading of the pointer arithmetic
(`2*phase - 0x0493`) is therefore wrong: it yields a negative address.

So the addend source is **not resolved**, and the printed value being 62 while the
accumulator later reaches 351+ means the print samples the sum mid-accumulation.
No claim is made about the formula that produces the ID, and nothing is
implemented.

### Status

Definition of done **not met**: one edge (0x0543's addend) lacks evidence. No
firmware change, no hex change; hex sha still
`158ee518280a1972abf8c3e77defcea2507bc65b56e2e7afb06ca67e2dc39542`.

## Session 9: accumulator resolved, but it is NOT the ID source - OPEN

### Established (all DYNAMIC, trace/t8_acc.js, t9_writes.js, t10_all8.js)

1. **The 13-phase read is `X = 0x0493 + 2*phase`.** `0x51dc` is
   `ld r30,X+ / ld r31,X / sbiw r26,1`, i.e. it reads a **u16 from X (r27:r26)**
   and restores X. My session-8 "pointer 120,190,278..." was `Z`, the wrong
   register pair. The `subi 0x6D / sbci 0xFB` at `0x2dfa` subtracts `0xFB6D`,
   which *adds* `0x0493` mod 65536 - so X = `0x0493 + 2*phase`, confirmed at
   runtime: 0x493, 0x495, 0x497, 0x499, 0x49B ...
2. **Addend == mem[X] in 60/60 calls at tau 35, 60 and 300.**
3. **The reset is `0x2da8` (0x0543 = 0)** followed by 12 accumulate writes at
   `0x2e0e`, building 0x0543 to 5236 (tau 60). Writes reconcile.
4. **`0x0543` is time-shared.** It holds the ID at print time and is then reused
   as this phase accumulator later in the same frame. That is why a mid-cycle
   sample and the printed value disagreed, and why the "125 writes" looked
   irreconcilable.

### The contradiction that stops me

At the ID print (`0x31ac`) the chain is `0x0543 -> clamp 99 -> 0x03F8 -> r30 ->
print`, and printed == 0x0543 == 0x03F8 (43/62/90). But **none of the eight
`sts 0x0543` writers produces that value**:

```
@0x2880  0x0543 := 511 - r9:r8 = 351     (constant at tau 35, 60 AND 300)
@0x2da8  0x0543 := 0
@0x2e0e  0x0543 := accumulate ... 5236
@PRINT   0x0543 == 43 / 62 / 90
```

So there is **at least one further writer of `0x0543` that is pointer-based**
(`st X/Y/Z`), which a `sts`-only enumeration cannot see. My "eight writers"
list is therefore incomplete, and the ID source is still unidentified.

Also measured: `0x20f6` (`movw r8,r30` from the EEPROM read at `0x521a`,
`r9:r8 := EEPROM[2:3]` when 100 <= value < 501) and the ramp at `0x14aa`
**never fire** in the observed window, and `r9:r8` sits at 160 at `0x2880` in
all three runs. So the session-6 formula `ID = 511 - r9:r8` is **not**
reinstated either: it would give a constant 351.

### Float verdict

No libgcc float call appears in `0x2df0..0x2e12`, in `0x51dc`, or at the single
`call` inside that range (`0x51dc` itself). That is a local result only - it says
nothing about the chain above `0x0543`, which is still unknown.

### Status

Definition of done **not met**: the addend source is identified, but the ID's own
writer is not. No firmware change, no hex change; hex sha still
`158ee518280a1972abf8c3e77defcea2507bc65b56e2e7afb06ca67e2dc39542`.

## Session 10: ID FORMULA FOUND AND VERIFIED - `ID = trunc(100 * A / B)`

Address watch (full-pc trap, never pc enumeration) on `0x0543` and `0x03F8` over
600 ms at tau 60 gave the frame timeline directly:

```
w543 pc=0x2e0e/0x2e12  ... 0 -> 5236     (13-phase accumulator, 0x0493+2p)
w543 pc=0x311c  5236 -> 5182             <-- low byte of the ID
w543 pc=0x311e  5182 -> 62               <-- high byte  => 0x0543 = 62
PRINT pc=0x31ac  printed=62
w543 pc=0x33ae  62 -> 68
w543 pc=0x2880  68 -> 95
w543 pc=0x2884  95 -> 351                (511 - r9:r8, unrelated to the ID)
w543 pc=0x2da8/0x2dac  351 -> 256 -> 0   (reset)
w543 pc=0x2e0e  0 -> 99 ...              (next frame's accumulator)
```

**The ID writer is `0x311c`/`0x311e`.** The 13-phase accumulator and the
`511 - r9:r8` write are *both* unrelated: they reuse the same cell later in the
frame. That is why every earlier attempt to attribute `0x0543` to them failed.

### The computation at 0x30c8..0x311e

```
30c8: Z = ...        ; 30ce/30d0: ld A  (u16)          A = u16 @ 0x03EF
30d8: call 0x4e42    ; int -> float        (A as float)
30e0: Z = ...        ; 30e6/30e8: ld B  (u16)          B = u16 @ 0x03F1
30f0: call 0x4e42    ; int -> float        (B as float)
30f4: call 0x4ff2    ; float divide        A / B
3108: r23:r22:r31:r30 = 0x42C80000         100.0f
3110: call 0x4f56    ; float multiply      (A/B) * 100.0f
3118: call 0x4dd0    ; float -> int        trunc
311c: st X+,r30 ; 311e: st X,r31           0x0543 = result
```

So **`ID = trunc(100 * A / B)`**, and the display shows `min(ID, 99)`.

### Verified at five targets (trace/t14_ab.js)

```
tau   ID   A(@0x3EF)  B(@0x3F1)   100*A/B   match
 20   22      22         96          22     yes
 35   43     113        257          43     yes
 60   62     274        440          62     yes
 90   72     416        570          72     yes
300   90     743        821          90     yes
```

Exact at every point - no tolerance needed.

### Float verdict: the chain CONTAINS float

`0x4e42` (int->float), `0x4ff2` (divide), `0x4f56` (multiply by `100.0f`),
`0x4dd0` (float->int). The constant `0x42C80000` at `0x310c`/`0x310e` is
`100.0f`. **My earlier "no float exists" conclusion was wrong**, and so was the
session-9 "local" verdict, which simply did not look at `0x30c8..0x311e`.

### Why the earlier empirical facts now make sense

- **ID is independent of amplitude**: A and B both scale with amplitude, so
  `A/B` cancels it. That is exactly the observation from the oracle (ID
  identical across amp 26.4/46.1/80.3 at fixed tau).
- **ID saturates near 100**: the ratio approaches 1, and the display clamps at 99.
- **ID rises with tau**: B grows faster than A as the decay lengthens.

### Provenance table (complete)

```
u16 @ 0x03EF (A)  --\
                      >-- 0x30d8/0x30f0 int->float -> 0x4ff2 divide
u16 @ 0x03F1 (B)  --/        -> 0x4f56 *100.0f (0x42C80000) -> 0x4dd0 fix
                             -> 0x311c/0x311e store 0x0543      DYNAMIC
  -> 0x3120 clamp min(.,99) -> 0x313e store 0x03F8              STATIC
  -> 0x3198..0x319e ld Z=0x03F8 -> r30                          DYNAMIC
  -> 0x31ac call 0x4b68, col 4, "%u " @0x03DE -> row1 col3-4    DYNAMIC
```

Each edge has both a static reading and a runtime observation except the
`0x30ce`/`0x30e6` pointer construction, which was observed dynamically (the
addresses 0x3EF/0x3F1 were read from Z at runtime, not computed by hand - two
earlier hand-computations of these offsets were wrong).

### Status

Definition of done (branch A) **met** for the ID: writer named, covariance
passing at five targets, timeline order logged, table appended. Hex sha
unchanged at `158ee518280a1972abf8c3e77defcea2507bc65b56e2e7afb06ca67e2dc39542`.

Still open (NOT claimed): what fills A and B, and the FE/NON-FE/FERRO rule.

## Session 11: A and B grounded - they are RMS of two channel accumulators

### Writers named by address watch (trace/t15_ab_watch.js)

```
A = u16 @ 0x03EF  <- pc 0x3066
B = u16 @ 0x03F1  <- pc 0x3046
```

Both fire at phase 5, immediately before the ID print.

### What writes them (0x3002..0x3068)

```
301c: call 0x5170  (Y+32..35)  -> store at Y-0x16A
303c: call 0x5170  (Y+28..31)  -> store at Y-0x168   == B
305c: call 0x5170  (Y+24..27)  -> store at Y-0x166   == A
```

**`0x5170` is an integer square root**: `ldi r19,0x20` (32 iterations) with the
classic shift-and-subtract loop (`add r26,r26 / adc ... / sub r0,r30 / brcc`).
It takes a 32-bit value and returns a 16-bit root.

So A and B are **sqrt of 32-bit accumulators**, i.e. RMS values:

```
A = isqrt(acc1)   acc1 = 32-bit sum at Y+24..27
B = isqrt(acc2)   acc2 = 32-bit sum at Y+28..31
C = isqrt(acc3)   acc3 = 32-bit sum at Y+32..35   (third channel, not used by ID)
```

The three accumulators are built in the 20-phase loop at `0x2f52..0x2ffc`
(`cpi r26,0x14` = 20 phases), each phase adding via `0x50c4` from per-phase
tables at `Y-0x0EE`, `Y-0x116`, `Y-0x13E`. That is the three-channel structure.

### Reconciliation note

A and B are **not** sums of the 13 addends at `0x0493` that I logged in session
10 - those belong to the unrelated accumulator. Summing them gives 5917 at tau
35 while A=113, B=257. The correct reconciliation is the one above: A and B are
`isqrt` of separate 20-phase 32-bit accumulators. Recorded so nobody re-tries
the 0x0493 subset-sum route.

### Out-of-sample verification (trace/t17_oos2.js) - PASSES

Held-out targets, not used to derive anything:

```
tau   A     B    pred   printed   match
 45  182   340    53      53       yes
120  512   649    78      78       yes
200  657   759    86      86       yes
 15  (no ID yet - below detection threshold)
```

### FE chain: writers named, semantics NOT claimed

Address watch on `0x062B` (the FE value printed by `0x342c`) names three writers:

```
0x062B <- pc 0x2cd0, 0x33ca, 0x387e
```

Values seen are u16 in the thousands (3334, 3396), and `0x33ea` applies
`0x062B := 99 - 0x062B` elsewhere, so the cell is transformed more than once per
frame and the printed `-68` is not its raw value. Per charter I stop at naming
the writers and do **not** claim FE semantics.

### Static audit / firmware risk list (no new claims)

1. `A`, `B` are `isqrt` of 32-bit sums, so each is 0..65535. A firmware
   reimplementation must use the same 32-bit accumulation and the same integer
   `isqrt`, or the ratio drifts by a count at the boundaries.
2. `ID = trunc(100*A/B)` is a **truncation**, not a rounding. Near an exact
   boundary (e.g. ratio 0.42999) a reimplementation using rounding will print a
   different number than the original. Use trunc.
3. `min(ID, 99)` binds whenever `A >= B` (ratio >= 1). At tau 300 A=744, B=822
   so it does not bind, but at very long decays it will: everything above 99
   collapses to 99 and the display cannot distinguish those targets.
4. Division by `B`: if B = 0 (no signal at all) the original's behaviour is
   determined by the float divide - a reimplementation must match it rather than
   special-case it, or it will diverge on the no-target screen.

### Status

Definition of done **met** for A/B: writers named, reconciliation exact (via
`isqrt`, not subset-sum), out-of-sample passing at three held-out targets, FE
writer named without semantic claims. Hex sha unchanged at
`158ee518280a1972abf8c3e77defcea2507bc65b56e2e7afb06ca67e2dc39542`.

## Session 12 (final): spec shipped; FE, class rule and ADC feed left open

Deliverables shipped: `CLASSIFIER_SPEC.md`, `sim/refmodel.js`,
`sim/refmodel.test.js` (25 assertions, all passing). No firmware or hex change.

### Final provenance table (coil -> class)

```
ADC samples
  -> per-phase tables @ Y-0x0EE / Y-0x116 / Y-0x13E      [U] not traced
  -> 20-phase loop 0x2f52..0x2ffc, 0x50c4                STATIC
  -> 32-bit acc1/acc2/acc3 @ Y+24..27 / Y+28..31 / Y+32..35
  -> isqrt 0x5170 (ldi r19,0x20, 32-iter)                STATIC
  -> A @0x03EF (pc 0x3066), B @0x03F1 (pc 0x3046)        DYNAMIC t15
  -> 0x4e42 x2 int->float, 0x4ff2 div, 0x4f56 *100.0f,
     0x4dd0 fix  => ID = trunc(100*A/B)                   DYNAMIC t17
  -> 0x311c/0x311e store 0x0543                          DYNAMIC t12
  -> clamp min(.,99) 0x3120..0x313e -> 0x03F8            STATIC
  -> 0x3198..0x319e ld r30,Z (Z=0x03F8)                  DYNAMIC t3
  -> 0x31ac call 0x4b68, col 4, "%u " @0x03DE            DYNAMIC t2
  => row1 col3-4 digits

FE value:
  0x062B writers 0x2cd0 / 0x33ca / 0x387e                DYNAMIC t18
  0x33ea: 0x062B := 99 - 0x062B                          STATIC
  -> 0x342c call 0x4b68, col 8, %c%u @0x04A7             DYNAMIC t2
  => row1 col13-15, transformation NOT established       [U]
```

### G1 FE transformation - UNKNOWN

Raw cell at print time holds about 3400 (3401 at tau 35) while the display
shows -73. The printed magnitude tracks the `0x33ca` writes within +/-1:

```
tau 20   0x33ca -> 81, 0x387e -> 4, 0x33ca -> 82   printed 82
tau 35   0x33ca -> 73, 0x387e -> 5, 0x33ca -> 72   printed 73
tau 60   0x33ca -> 68, 0x387e -> 6, 0x33ca -> 69   printed 69
tau 90   0x33ca -> 65, 0x387e -> 6                printed 65
tau300   0x33ca -> 60, 0x387e -> 6, 0x33ca -> 61   printed 61
```

but the sign, the scale, and the exact role of `99 - x` are not established.
Missing evidence: the value actually pushed to `0x4b68` at `0x342c`, traced
through `0x3412..0x3426` with before/after register capture. Earlier attempts
to read it from `Y+23` gave 122 ('z'), which is not the sign character, so the
sign source is also unidentified.

### G2 class rule - EMPIRICAL ONLY

`FE iff 25 <= ID <= 75` reproduces every measured class string, including five
held-out targets (tau 45, 50, 110, 120, 200). Boundary constraints from data:
lower threshold in (22,43], upper in [72,77). This is a fit to displayed
strings, NOT a code path; the threshold cells are not located. FERRO was never
reachable, so that branch is entirely unknown.

### G3 ADC feed - UNKNOWN

Which code fills the per-phase tables at `Y-0x0EE`, `Y-0x116`, `Y-0x13E` from
ADC samples, and how the sampling window is gated, was not traced.

### Errata recorded this session

- The charter's `col 13` for the ID is wrong; the ID is at col 3-4 and col 13
  holds the FE value. (Restated because it recurs.)
- `0x062B` is not the printed FE value: it holds thousands while the display
  shows a two-digit magnitude.

## Session 13: G3 partially closed - baseline subtraction proven, ADC edge open

### Corrected fact (erratum)

The per-phase tables are at **Y+0x0EE / Y+0x116 / Y+0x13E** (positive), not
Y-0x0EE etc. as session 12 recorded. Measured at runtime from X at 0x2f70 /
0x2faa / 0x2fda with Y=0x289: bases 0x3C7 (ch1), 0x39F (ch2), 0x377 (ch3),
i.e. Y+0x13E, Y+0x116, Y+0x0EE. Stride 0x28 (20 x u16). A is at 0x3EF, B at
0x3F1, immediately after ch1's table.

### Proven this session

1. **Table writers named** (address watch over the three tables, 48 writes in
   600 ms at tau 60):

```
ch1 table <- 0x2ee6 (low) / 0x2ee8 (high)
ch2 table <- 0x2f04 / 0x2f06
ch3 table <- 0x2f22 / 0x2f24
```

2. **The stored value is baseline-subtracted, not raw ADC** (0x2e80..0x2f24):

```
r12:r13 = (Y+50:51) - 0x0541     ch1
0x0537  = (Y+48:49) - 0x0543     ch2
0x0539  = (Y+46:47) - 0x0545     ch3
```

3. **Gating**: the store is skipped if the value is 0 (0x2ec2) or >= 1500
   (0x2ec8, 0x05DC). So a phase entry exists only for `0 < v < 1500`.

4. **The baselines are 0x0541 / 0x0543 / 0x0545** - the same cells the
   13-phase accumulator at 0x2ddc/0x2e02/0x2e28 updates. This closes the loop
   on why `0x0543` is time-shared with the ID: it is simultaneously the ch2
   baseline.

5. **Stage 1 named** (0x4050..0x414a): a phase loop reads a per-phase table at
   `Y+0x3A` (call 0x51dc at 0x40d6), accumulates into the three 32-bit sums via
   0x50c4, then isqrt (0x5170) into the raw samples at Y+50 (ch1), Y+48 (ch2),
   Y+46 (ch3). Loop bound `r21 < 29` (0x414c).

### Not proven - OPEN

The writer of the `Y+0x3A` table, i.e. the edge from the ADC conversion result
to that table. A watch on 0x40d6 did not fire within the 20 ms probe window and
the session timebox was reached, so this edge is not traced. Consequently
`sim/refmodel.js` still takes A/B rather than ADC samples: upgrading it
requires this edge.

### Status

G3 partially closed: two of the three edges (sample -> baseline subtraction ->
phase table -> accumulation -> isqrt -> A/B/C) are proven at runtime; the
ADC -> Y+0x3A edge is not. Hex sha unchanged at
`158ee518280a1972abf8c3e77defcea2507bc65b56e2e7afb06ca67e2dc39542`.

## Session 14: ADC read site named; table writer named; one gap remains

### Proven

1. **ADC conversion site: 0x44d8..0x451e.** ADCSRA bit 6 is set to start
   (0x44d8), polled until clear (0x44e2), then ADCL:ADCH is read (0x44ea),
   converted to float (0x4e42), scaled (0x4f56 with 0x3E8E..., then 0x4eb6
   with 0x40533333 = 3.3f) and converted back to int (0x4dd0), stored at
   Y-0x16C. `0x44d0` writes `0x0543` immediately before - the fourth of the
   eight writers, and the one on the acquisition path.

2. **Sample table writer: 0x392c/0x392e**, storing accumulator `0x053D`
   (clamped to 999 at 0x3900..0x3910) into the table at `Y+0x34 + 2*r20`,
   then resetting `0x053D` and the phase counter to 0.

3. **Cadence measured: one write per 2 s** (tau 60, entry 3, value 324).
   The 20 ms window used in session 13 could never have seen it; that was the
   measurement error, not a harness fault.

### Erratum

Session 13 recorded the sample-table base as `Y+0x3A` and the range as
0x2C3..0x2FC. Measured this session: Y=0x287, so the reader is at 0x2C1 and
the writer at 0x2BB (`Y+0x34`). The two sides differ by 3 entries; the reason
is not established.

### Still open

The link from the ADC store at `Y-0x16C` to accumulator `0x053D`. `0x053D`
has eight writer sites and the connecting path was not traced before the
timebox. `sim/refmodel.js` therefore still takes A/B; no ADC-in model was
shipped, because shipping one would mean inventing the missing link.

### Status

G3 is closed from the sample table onward (writer, clamp, reset, cadence all
proven) and closed from the ADC to `Y-0x16C` (read site, scaling, store all
proven). One edge between them remains open. Hex sha unchanged at
`158ee518280a1972abf8c3e77defcea2507bc65b56e2e7afb06ca67e2dc39542`.

## Session 15: ninth edge CLOSED-AS-IS - decisive negative result

### The measurement

Address-watch on `0x053D` over 2 s at tau 35 and 60 (pc, old, new, delta,
concurrent `Y-0x16C`).

### What it showed

1. **`0x44ea` fires ZERO times in 2 s at both taus.** Session 14 named it as
   the ADC conversion site; that was too strong. The code exists but is not
   the live acquisition path in normal operation. `Y-0x16C` stays at a
   constant 15934, i.e. stale.
2. **The live adder is `0x2986`** - 171 fires in 2 s, delta `+1` each time -
   but its addend is literally 1, not a scaled ADC sample.
3. The rest of the cycle is byte-wise: `0x3970/0x3974` set 0x053D = 324,
   `0x392c/0x392e` store it to the table, `0x3932/0x3936` zero the cell.

### Why this closes the line rather than extending it

There is no observed link from any ADC conversion to the `+1` accumulation at
0x2986. Every candidate edge measured this session is either absent (0x44ea
zero fires) or carries a constant (Y-0x16C = 15934). Guessing an edge here
would be inventing firmware behaviour, so the line is declared CLOSED-AS-IS.

### Erratum

Session 14's claim that `0x44d8..0x451e` is "the ADC conversion site" is
narrowed: it is *a* conversion site, reached in some other mode, and it does
not fire during normal classifier operation.

### Product impact

None for building a classifier from the proven pipeline. The unclosed edge
matters only for bit-exact clone parity starting from a raw analogue signal.

### Status

`sim/refmodel.js` shipped unchanged (A/B in, ID out), 25 assertions green.
Hex sha unchanged at
`158ee518280a1972abf8c3e77defcea2507bc65b56e2e7afb06ca67e2dc39542`.
