# Original-hardware oscilloscope evidence

## Capture search result

No original x3 oscilloscope captures (PNG/JPG/CSV waveform exports) were
found in the repository. The only scope-named files found are firmware/test
artifacts:

- `firmware/v16.4/FelezJoo_v16.4_FLEZJOO5_16x2_ScopeTest.hex`
  - SHA-256: `ddfd0e2311c43b61cc14774aa8e25f261220fbb7c8775ccf21eaebfbe145d552`
- `firmware/v16.4/README_ScopeTest_FA.txt`
  - SHA-256: `729d36fee2f7d6d26bd62a7f751f80887f2efcd67ee8d6066aeb789d0097ee06`

These are not acquired traces and are not used as physical measurements.
Screenshots/images elsewhere in the repository are not identified as x3
scope captures. No timing or waveform shape is labelled
**MEASURED-FROM-SCOPE**.

## Requested measurements: unavailable

| Requested value/shape | Result | Status |
|---|---|---|
| PB2 pulse width and period | Not measurable without an original-device capture | **UNKNOWN** |
| PB2 turn-off to first ADC sample-and-hold | Not measurable from the files present | **UNKNOWN** |
| ADC conversion spacing on original hardware | Not measurable from the files present | **UNKNOWN** |
| Flyback/decay waveform | No captured trace | **UNKNOWN** |
| Audio waveform | No captured trace | **UNKNOWN** |

## Simulator evidence (not scope evidence)

The tracked simulator's `final_timing.txt` reports an x3 3.00 run using a
synthetic 70 Hz / 200 us fixture: pulse width 199.900 us, turn-off to first
sample mean 11.500 us (min 1.900 us), first-to-second sample 21.600 us, and
period 14,281.050 us. These are **SIMULATED**, not measured from scope and not
the x3 3.35 FULL EEPROM configuration.

The x3 3.35 FULL EEPROM contains 200 Hz / 160 us. The reference notes say the
FULL firmware remains at its password/lock screen in simulation and does not
reach the TX acquisition loop. Therefore there is currently no simulator
comparison for the actual FULL image's operating acquisition sequence.

The harness models analog sample-and-hold at the simulated ADC conversion
start and includes configurable synthetic flyback/decay stimulus. Its
synthetic model is not a substitute for the missing hardware captures.
