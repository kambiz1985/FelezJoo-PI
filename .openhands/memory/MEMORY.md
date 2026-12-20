# Project memory

## x3clone (FelezJoo x3 3.35 FULL behavioural clone)
- Final deliverable lives in `firmware/x3clone/`: 948-line `x3clone.ino`,
  `artifacts/x3clone.hex`, `CLONE_REPORT.pdf`, `sim/acceptance.js`,
  `EEPROM_MAP.md`, `SCOPE_NOTES.md`.
- Acceptance (avr8js, v3.00 + FULL EEPROM): pulse +0.20 us, s1->s2 +0.30 us,
  period -0.10 us; pass 1 staircase +0.20 us; pass 2 +1.8 us (disclosed).
  `echoIdx` matches the original `0x0620 = 6`. Flash 7390 B, RAM 307 B.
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
