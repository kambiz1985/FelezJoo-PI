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
- `avr-gcc` is removed between turns: reinstall with
  `sudo apt-get update && sudo apt-get install -y gcc-avr binutils-avr avr-libc`
  before every build, and never pipe build.sh into grep (it hides rc=127,
  which silently made me test a stale hex).
- `.gitignore` ignores `*.eep`; any harness needing EEPROM must decode the
  committed `x3_335_eeprom_full.hex` (done in `sim/acceptance.js`).
- The stock `firmware/x3fix/sim/felezsim.js` timestamps the flyback only on
  Timer1 `OCF1B`. The x3 bit-bangs PB2, so `firmware/x3clone/sim/felezsim.js`
  patches `pulseOffCycle` on the PB2 rising edge.
- Parallel sessions can push to `main`; fetch/rebase before pushing.
  My independent clone is preserved on local branch `backup/x3clone-mine`.

## agent2 rewrite (readable C, no Arduino) - step 9.3a done
- Build: `agent2/fw/build.sh` (avr-gcc -Os) -> fw.hex + `agent2/sim/symbols_fw.json`
  (symbol addresses, masked to data space). Test: `agent2/sim/cmp_search.js`
  [freq pulse frames delay integ sens]. Report: `agent2/ITEM9_3A_FA.md`.
- Decoded constants: window 0x062C=trunc(0.625*Delay+0.5),
  0x062D=start+trunc(0.625*Integ.W+0.5) (flash 0x0FC0, float);
  0x061D=freq*(10-tone)/70 for tone 6..10 else freq*(6-tone)/14 (0x0F4C);
  frame pacing 0x43C0: pace=0x0CFE+31*IntegMode, delay(period-pace+6).
- Battery lives at Y+0x16C (=0x3F5), NOT Y-0x16C: `subi 0x94/sbci 0xFE` adds.
- The old "5 cycle" open issue is ADC-prescaler phase, the ORIGINAL itself
  jitters -392.55..-392.80 us on the first pulse of alternating frames.
- Original LCD char = 82 us (0x4716 three 33-iteration loops + 0x4770 250-loop).
  Matching it made cmp_boot 14/14 balance pulses identical (was 13/14).
- Frame period still -300 us (-0.2..0.4%): from reference block 0x3F38 (260 us,
  9.3b) and run counter 0x4686 (39 us, 9.4); rest of the loop matches.

## x3 oracle: decoded map (2026-12-30, item 9.3b)
- Sample table = RAM 0x046F..0x04FB (70 words); three windows 0x046F/0x0493/0x04B7,
  12 words each (fj_tbl[18*j+i]).
- Reference path 0x3F38..0x415A: 3x30 rings Y-0xB2/Y-0x76/Y+0x3A, index r21,
  means -> Y+50/Y+48/Y+46; skipped when iron||wait, replaced by 0x415C
  (2125 x sbiw/brne = 425 us).
- Signal path 0x2D8A..0x306A: drop only if sum0<ref0 && sum1<ref1 && sum2>=ref2
  (third window inverted!), 3x20 rings Y-0x3E/Y-0x16/Y-0xEE, index r18,
  means -> Y-0x6A/-0x68/-0x66, count -> Y-0x74.
- ID/FE: ID=100*mean2/mean1 -> 0x0543, min 99 -> Y-0x6F; FE =
  log((m1*Y50)/(m0*Y48)) + 0.65 - log(ratio)*0.769 - Ground(0x0642)*0.03;
  0x062B holds the FE value then the bar block overwrites it with the bar
  length trunc(log((mag-r17)/2+3)), max 8 segments.
- Float lib: 0x4E42 int->float, 0x4BE0 log, 0x4F56 mul, 0x4FF2 div,
  0x4EB6 add, 0x5200 sub, 0x4D6A neg, 0x4DD0 float->int16, 0x5104 u8->float,
  0x51DC = read word from RAM via X, 0x50C4 = 32-bit add, 0x5170 = 32/8 div.
- RAM strings: 0x0404 "ID:", 0x0417 "    FE:", 0x041F "NON-FE:",
  0x0427 " FERRO:", 0x043B "_", 0x0457 "!", 0x0643 battery text.
- Target screen (Ground!=0, measured): bar chars 0x01.. + 4 spaces +
  2 digits (cols 8-9) + space + battery at col 12. No "ID:" text on that row.
- Oracle boot is slow: first search frame only at ~11 s sim time.

## x3 frame-offset convention (learned 2026-12-30)
- `subi r26,lo; sbci r27,0xFE` yields a POSITIVE offset: 0xFE94 -> Y+0x16C
  (battery), 0xFE8C -> Y+0x174, 0xFE96 -> Y+0x16A (mean0), 0xFEC2 -> Y+0x13E
  (hist0), 0xFEEA -> Y+0x116 (hist1). Only `sbci ...,0xFF` (e.g. 0xFF4E)
  gives a negative offset (ref rings Y-0xB2 / Y-0x76).
- avr8js `cpu.pc` is a WORD address; `FelezSim.pcWatch` keys must be byte>>1.
  `s.pcWatch = new Map()` before use.
- Signal-path drop needs sum0<ref0 AND sum1<ref1 AND sum2<ref2 (0x2E54/0x2E66/
  0x2E78). Window 2 saturates at 512 in the sim, so ref2=6144=sum2 and the
  ID/FE history never fills -> the ID/FE display 0x3156..0x3436 is unreachable.
- Audio glide, decoded and implemented 2026-12-30: per pulse (frame block
  0x2A6E..0x2ABC) OCR2A = Y+0x16E + (int16)(Y+0 * (0x061F+1)) / 14; 0x5136 is
  a 16x16 MULTIPLY (0x511A), 0x5166 a signed 16/16 divide (0x5140). Entry
  needs sig!=0, Sound in {9,10}, Volume!=0, r19==0. Adding 5 nop to the
  no-glide path keeps the ADC event aligned (else pulse diffs 6).
- Flash strings: 0x02A5="%u", 0x03DE="%u ", 0x0472="Balancing  ".

## Delivery branch (PR #47)
- Work now lives on branch `final5-delivery` (PR #47), not just `agent2/`.
  `final5/src` is the canonical source; `final5/hex/x3_335_clone.hex` must be
  rebuilt from it (md5 must match `final5/src/fw.hex`).
- ID/FE row strings live at flash 0x047E "ID:", 0x0493 "FE:", 0x0497
  "NON-FE:", 0x04A0 "FERRO:", 0x04A9 "%u". Row layout: "ID:"+id at col 3,
  label at col 6, sign at col 13, value at 14..15.
- Target sweep (`final5/sim/cmp_idfe.js <amp> <tau> <sign>`) is the honest
  equivalence test; all 6 points still differ. Root cause measured with
  `final5/sim/probe_win.js`: window sums differ ~0.1% (oracle 1902,5254,5821
  vs clone 1907,5247,5829) and the frame period is 69582 vs 69621 us.
- The 0x0698 bit-walk delay IS already transcribed bit-exactly in
  `agent2/fw/fj_hw.c` (asm, 5 us quanta), so the 39 us/frame deficit is in the
  frame tail, not in the delay routine.

## agent2 / final5 C clone (avr-gcc, ATmega328P @20 MHz)
- Deliverable: `final5/hex/x3_335_clone.hex` (md5 6bff11a3… (verified build)), sources in
  `final5/src/`, branch `final5-delivery`. Build: `agent2/fw/build.sh`.
- Oracle RAM decoded by diffing RAM with/without a target:
  refv 0x02BB/0x02B9/0x02B7, mean 0x03F3/0x03F1/0x03EF, s_sig 0x053F,
  d2-ring 0x0377, sample buffer 0x046F. Y=0x0289 in the oracle main loop.
- Residual (unresolved): on ~15% of frames ONE sample in the 70-word table
  differs by ±1..3 counts; it sits exactly on the flyback saturation knee
  (fbSatUs=10us). tUs (off->sample) measured identical, so the cause is
  probably the pulseOffCycle reference for that single sample. noise=0 =>
  0/30 LCD diffs in all three target configs.
- The container loses apt-installed avr-gcc between turns; reinstall with
  `sudo apt-get update && sudo apt-get install -y gcc-avr binutils-avr avr-libc`.
- Menu exit (0x1fec) and DOWN (0x447e) only clear the baseline state
  (0x0619/0x061A, Y-0x172, Y-0x175, Y+40/41); 0x858 does NOT touch Delay.
  Clone now zeroes s_thr/s_ring[1] on menu exit and keeps s_delay on DOWN;
  post-menu "Balancing" sequence matches frame by frame.
- 3.35 FULL has NO About sub-screen and NO menu beeps (measured): OK on the
  About row just closes the menu; PB3 audio edges stay 122 through the menu.
  Run-time counter 0x4686 only bumps 0x0549/0x0617 every 3*period frames and
  is never displayed.
- Residuals: idle frame period 100002 (oracle) vs 100000 (clone, exact by
  pacing at fj_search.c:855); search period 69644/69602; TX phase +7 cycles;
  one 50 ms boot beep at t=4.709 s (TCCR2A=0x83, TCCR2B=4, OCR2A=5) missing.
  Adding nops to the frame does NOT change the period (pacing absorbs it).
- Push to this repo may fail with a credential prompt: set the remote to
  https://${GITHUB_TOKEN}@github.com/... and use GIT_TERMINAL_PROMPT=0,
  then `git fetch origin <branch>` + `git rebase FETCH_HEAD`.
