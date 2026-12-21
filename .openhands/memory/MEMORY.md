# Project memory

## x3clone (FelezJoo x3 3.35 FULL behavioural clone)
- Final deliverable lives in `firmware/x3clone/`: 948-line `x3clone.ino`,
  `artifacts/x3clone.hex`, `CLONE_REPORT.pdf`, `sim/acceptance.js`,
  `EEPROM_MAP.md`, `SCOPE_NOTES.md`.
- Acceptance (avr8js, v3.00 + FULL EEPROM): pulse +0.20 us, s1->s2 +0.30 us,
  period +116 us (clone delayUs() is linear, x3 0x0698 bit-walk is not).
  `echoIdx` 6, no coil error. Since 0380211: turn-off->sample1 9.9..30.7 us
  on both sides, 590 pulses/500 ms (was 440), accept diffs 75 (all
  clone-over-accepts), audio 93, class 0, coil 0.
- x3 detection readout strings: 0x4AE `'_'`, 0x4BA `'!      -%u'`,
  0x4C5 `'!          '`; the alert's persistence/shape test lives in
  0x2D5E/0x3AC4/0x3ADA and is still undecoded.
- No oscilloscope captures exist in the repo; all timing is vs the
  disassembly + avr8js, never MEASURED-FROM-SCOPE.
- The FULL image is password-gated in avr8js; use `FelezJoo_PI_v3_00.hex`
  + FULL EEPROM as the runnable reference.

## Environment quirks
- `.gitignore` ignores `*.eep`; any harness needing EEPROM must decode the
  committed `x3_335_eeprom_full.hex` (done in `sim/acceptance.js`).
- The stock `firmware/x3fix/sim/felezsim.js` timestamps the flyback only on
  Timer1 `OCF1B`. The x3 bit-bangs PB2, so `firmware/x3clone/sim/felezsim.js`
  patches `pulseOffCycle` on the PB2 rising edge.
- Parallel sessions can push to `main`; fetch/rebase before pushing.
  My independent clone is preserved on local branch `backup/x3clone-mine`.
