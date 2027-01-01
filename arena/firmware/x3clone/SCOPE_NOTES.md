# x3clone — hardware waveform notes

## Status of scope evidence

**No oscilloscope capture of the x3 exists in this repository.** A full sweep of
`docs/`, `scope/`, `pcb/`, `hardware/`, `firmware/` and the repository root found
no CSV, no VCD, no `.isf`/`.wfm`/`.trc`/`.bin` scope export, and no photograph of
a scope screen. What does exist:

| artefact | what it is | usable as |
|---|---|---|
| `PI Theory.asc` / `.plt` / `PI Theory.png` | LTspice transient simulation of the PI flyback (E1/E2 exponential sources, `.step param t1 10u 100u 10u`) | `SIMULATION` — shape only, not amplitude |
| `14-25-34-fetch.jpg`, `۲۱-۵۲-۳۴-fetch.jpg`, `Screenshot_*.jpg` | PCB render, target test table, phone screenshots | not waveforms |
| `hardware/sim/FelezJoo_v17_2_AFE_TX.cir` | v17 AFE/TX simulation | not x3 |
| `firmware/x3clone/sim/*.js` | avr8js harness executing the original image | `SIM-MEASURED` |

Consequently **no item in this project carries the label
`MEASURED-FROM-SCOPE`**. Everything quantitative below is either
`SIM-MEASURED` from the original image or read from the listing.

## What the listing proves about the waveform windows

`PROVEN(0x0858..0x0AD0)`, 20 MHz -> 50 ns per cycle.

| event | cycles | time |
|---|---|---|
| ADC off / PD6 toggle / ADC on / dummy conversion | 13 ADC clocks | 20.8 us |
| `delay_us(0x1FF - pulse)` before the pulse | `(511-160)` loop counts | ~351 us |
| coil on -> coil off (pulse width) | `delay_us(pulse)` | 160 us |
| blank after turn-off | 30 cycles | **1.50 us** |
| each extra phase step | 32 cycles | **1.60 us** |
| first sample (phase 1) after turn-off | 30 + ADC start latency | **11.5 us measured** |
| sample spacing inside a burst | 1 conv + loop overhead | **21.4 us measured** |
| frame period | `1e6/f` | **4995.25 us measured** @200 Hz |

## SIM-MEASURED timing of the original image

Measured by `firmware/x3clone/sim/timing.js` (avr8js, 20 MHz, real FULL EEPROM,
13 valid pulses, 7 samples/pulse):

```
pulse width        = 159.900 us  (sd 0.000)
turn-off -> sample1= 11.500 us   (sd 6.231, min 1.900, max 21.100)
sample1 -> sample2 = 21.400 us   (sd 0.000)
pulse period       = 4995.250 us (sd 0.000, median 4995.250)
```

The turn-off -> sample1 spread (1.9 … 21.1 us) is the 1.6 us phase stepping:
phase 1 blanks 30 cycles, phase 14 blanks 30 + 13*32 cycles.

## Flyback shape (simulation, not measurement)

`PI Theory.asc` models the coil response as
`V = exp(-t/t1) - exp(-t/time)` with `sample = 9 us`, `time = 30 us`,
`t1` stepped 10..100 us. The plotted result rises from 0 to a peak of about
700 uV at ~30 us and then decays with the `t1` time constant. This is the shape
the coil check looks for: a **rising edge** of at least 11 ADC counts per 1.6 us
step inside the 31..399 window (`PROVEN(0x0BCC..0x0D14)`).

For the emulator a matching analytic stimulus is used
(`fbSatUs=10, fbAmp=400, fbDecay=10 counts/us, fbSign=-1`), which reproduces the
rise and lets the original image pass its own coil check.

## Audio

`PROVEN(0x1F74..0x1F7C)`: `TCCR2A=0x83`, `TCCR2B=0x06` (fast PWM, clk/256,
OC2A = PB3), duty written to `OCR2A` from RAM `0x0625`. `PROVEN(0x1F8A)`:
`TCCR2A=0`, `TCCR2B=0` silences it. Volume (`0x063F`) gates the start-up beep
(`0x1F56`). The tone frequency therefore follows `f = 20e6 / (256 * (1 + OCR2A))`.

## Honest gaps

* No real-device waveform exists, so absolute flyback amplitude, peak time and
  decay constant are unknown; only the *shape* is modelled.
* The ADC sample-and-hold aperture on the real board is not characterised.
* The clone is therefore validated against the **original image executed in
  avr8js** (timing to +/-1 us) and against the LTspice *shape*, never against a
  scope trace.

### Staircase window: pass 1 vs pass 2

The `2.10 .. 32.50 us` range in `sim/acceptance.json` is two staircases,
not one. The clone alternates pass 1 (coil check, phase 1 = 2.10 us) and
pass 2 (detection, shifted by `echoIdx = 6`, phase 1 = 11.7 us). The
original's steady-state window shows only pass 2 (`9.90 .. 30.70 us`).
Pass 1 matches at +0.20 us; pass 2 is +1.8 us late. Both use the same
1.6 us step, the same 14-phase index and the same `echoIdx = 6`
(original `0x0620 = 6`). The residual +1.8 us is disclosed, not hidden.

## No-field equivalence (`EQUIV_REPORT.pdf`)

A 192-point sweep (tau x depth x noise x soil-drift) in the same avr8js
runtime shows: acquisition timing, coil index/pass/error, EEPROM layout and
the 13-row LCD key-walk are equivalent; detection accept/reject is not
(63 diffs, 0 class diffs; 39/48 clean points, 90/144 noisy/drift points).
The clone lacks the original's ground/noise rejection and fast-decay gate,
and its fixed threshold of 18 counts is too high for weak slow targets.
The report lists the exact diff rows and the sim-cannot-prove items.
