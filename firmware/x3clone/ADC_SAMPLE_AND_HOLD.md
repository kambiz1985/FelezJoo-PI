# ADC sample-and-hold instant

The timing model in this note is based on the original designer's forum
explanation by Engineer Hamid and the ATmega328P ADC timing model. The
source discussion is the FelezJoo forum topic ["فلزجو ورژن جدید هوش
مصنوعی"](https://www.felezjoo.com/viewtopic.php?f=8&t=5142&p=203665).
The avr8js observations below are `SIM-MEASURED`; they are not oscilloscope
measurements. No oscilloscope capture is claimed as evidence here.

## The behaviour

The ATmega328P ADC in single-conversion mode does not sample the input for the
whole conversion. When `ADSC` is written:

- at about **1.5 ADC clocks** the internal sample-and-hold switch opens and the
  analog value is frozen on the hold capacitor;
- the remaining clocks convert **that stored value**.

So the digital result, valid after 13 ADC clocks, describes the analog input as
it was at **ADSC + 1.5 ADC clocks**, not at ADSC + 13 clocks.

With `/32` at 20 MHz: one ADC clock is 1.6 us, so

| event | ADC clocks | time after ADSC |
|---|---|---|
| sample-and-hold captures the input | 1.5 | **2.4 us** |
| digital result / `ADIF` / `ADSC` clear | 13 | 20.8 us |

The gap is **18.4 us**. Any timing analysis that treats the result as describing
the input at 20.8 us is wrong by that amount.

Proteus models the ADC as returning the value at the *end* of the 13 clocks.
That is the 20.8 us interpretation, so **Proteus ADC timing must not be trusted
for waveform work on this board**. Earlier sim results in this repository that
were reasoned about as "the value at conversion completion" carry the same
18.4 us error and have been recomputed.

## What the harness did before

`firmware/x3clone/sim/felezsim.js` installs `adc.onADCRead`. The vendored
avr8js calls that hook **synchronously from the ADCSRA write hook**, so it runs
at the cycle `ADSC` is set. The old code evaluated `stimSignal()` inline there
and then scheduled `completeADCRead(raw)` 13 ADC clocks later.

Net effect: the stimulus was sampled at **ADSC + 0 clocks** while the conversion
completed at ADSC + 13. Both endpoints were wrong in the same direction, so the
recorded sample described the waveform 2.4 us earlier than the hardware does.

## What the harness does now

`onADCRead` now schedules the stimulus evaluation one sample-and-hold delay
after `ADSC`, and schedules completion so the total stays at 13 ADC clocks:

```js
const shDelay = 1.5 * adc.prescaler;          // 48 CPU cycles at /32
cpu.addClockEvent(() => {                      // fires at ADSC + shDelay
  ... raw = this.stimSignal() ...              // evaluated at the S/H instant
  cpu.addClockEvent(() => adc.completeADCRead(raw), adc.sampleCycles - shDelay);
}, shDelay);
```

`adcStarts[]` now records the **S/H cycle** and also keeps `adscCycle` and
`shDelay`, so timing analysis can express either convention. The regression
test `firmware/x3clone/sim/adc_sample_hold.test.js` executes the original x3
image and asserts the 48-cycle S/H aperture and the 416-cycle conversion
window. Its current result is 112 ADC0 starts and 98 ADC0 reads, with zero
failures.

avr8js lands clock events on instruction boundaries, so the realised delay is
`shDelay` plus or minus one CPU cycle (0.05 us at 20 MHz). That quantisation is
smaller than the 0.3 us acceptance band and is not corrected.

Run the regression directly with:

```bash
node firmware/x3clone/sim/adc_sample_hold.test.js
```

Expected output includes:

```text
ADC S/H regression: PASS (112 ADC0 starts, 98 reads)
  ADSC -> S/H: 48 cycles = 2.4 us
  ADSC -> result: 416 cycles = 20.8 us
  S/H -> result: 18.4 us
```

## Consequences for the acceptance numbers

Measured against `x3_335_firmware_full.hex`
`f22364bcb6f7f451d64d36317189b986741b2fde609277f09da679d5beaccffc`, both
firmwares on the same corrected harness.

Timing rows (orig / clone), wrong model -> corrected model:

| row | before | after |
|---|---|---|
| pulse width | 159.95 / 160 us | 159.95 / 160 us |
| pulse off to sample 1 (min) | 9.9 us | 10.75 us |
| pulse off to sample 1 (max) | 30.7 us | 31.55 us |
| sample 1 to sample 2 | 21.4 us | 21.4 us |
| frame period | 4995.6 us | 4995.6 us |

The two firmwares still agree with each other on every row, so the equivalence
claims that rest on *matching* are unchanged. What changes is the absolute
interpretation: the samples describe the flyback 2.4 us later in the decay than
the old model claimed.

192-point sweep, wrong model -> corrected model:

| metric | before | after |
|---|---|---|
| accept diffs | 80 | **64** |
| class diffs | 0 | 0 |
| audio diffs | 93 | **89** |
| coil diffs | 0 | 0 |
| carryover diffs | 14 | **0** |

So the corrected model did not just move numbers, it *reduced* the divergence:
the clone now over-accepts on 16 fewer points and the carryover discrepancy
disappears.

## The one conclusion that got worse

The start-up auto-delay / coil check no longer agrees:

```
orig    echo 5   blank 9    coilError 0
clone   echo 16  blank 12   coilError 51
```

With the wrong sample instant both sides reported echo 6 and blank 10. That
agreement was an artifact of sampling the flyback 2.4 us early; with the correct
instant the clone's calibration pass diverges from the original's. This is a
real behavioural difference in the clone's auto-delay path, newly visible, and it
is not fixed here. Every "coil check equal" claim made before this note should be
treated as retracted.
