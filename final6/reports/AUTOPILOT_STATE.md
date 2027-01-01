# AUTOPILOT STATE — final6 clone of x3 3.35 FULL

Updated after every step. Read this first if a session was cut off.

```
current step : 9.3a-12 DONE (limit from Speed 0x0F4C, +150 at 0x2CF0, absolute frame phase -0.95ms; cmp_target 400 9.5 LCD1/audio4)
next step    : 9.3a-14 (bar block 0x37C0..0x3A16, ID/FE 0x3156..0x3464, About animation)
```

> **If the sandbox was re-created:** the local branch may be back at the base
> commit `23f0846` with all commits on the remote. Recover with
> `git fetch origin arena/cf3375ab-felezjoo-pi && git merge --ff-only FETCH_HEAD`
> (the pushed tip is `614ccd2`). The wasm toolchain also has to be reinstalled:
> `mkdir -p /tmp/avrw && (cd /tmp/avrw && npm install @horang-corp/avr-gcc-wasm)`.

**The self-contained work order / prompt for the remaining steps is
`final6/reports/PROMPT_AUTOPILOT_FA.txt` (v3 — supersedes `HANDOFF_NEXT_FA.md`, which stays
as the measurement ledger).**

## Naming warning (2027-01-01)

* The working folder is **`final6/`**. There is **no** `final16/` anywhere in the repo
  (`git ls-tree -r --name-only origin/main | grep final16` = 0 hits). An agent that
  reported `final16/sim/felezsim.js` was wrong; always confirm with `ls -d final*`.
* PR #50 is merged (`dc93e7f`); `main` now carries the scope repair, so any fresh
  branch already has `final6/sim/felezsim.js` and a pristine `firmware/` tree.

## Scope repair (2027-01-01) — everything stays inside `final6/`

* The branch used to modify two files **outside** `final6/`
  (`firmware/x3clone/sim/felezsim.js`, `firmware/x3clone/EEPROM_MAP.md`).
  Both are now **reverted to base `23f0846`**; `git diff 23f0846 -- firmware/` is empty.
* The harness fix (erased flash reads `0xFF`) lives in a local copy:
  **`final6/sim/felezsim.js`** = `firmware/x3clone/sim/felezsim.js`@`23f0846`
  + one-line `fill(0xFFFF)` patch + a one-level-shorter `avr8js` require path.
  All 82 scripts in `final6/sim/` require `./felezsim.js`.
* The EEPROM-marker text that had been appended to `EEPROM_MAP.md` moved to
  `final6/reports/EEPROM_MAP_ADDENDUM.md`.
* Re-verified after the move: boot 14/14 pulses + 8/8 screens (20 ms), search
  0/0/0 diffs + period 69644 = 69644 us, menu 0 diffs, keys identical,
  `cmp_target 400 9.5` LCD 8 / audio 60 / bar 69 = 69.
  Full report: `final6/reports/REPAIR_SCOPE_FA.md`.
* **New hard rule (also rule 7 in the work order):** no file outside `final6/`
  is ever changed. Each step ends with
  `git diff --stat 23f0846..HEAD -- . ':(exclude)final6'` printing nothing.

## Branch / PR reality check (2027-01-01)

* The session branch is **`arena/cf3375ab-felezjoo-pi`**; the handoff text named
  `arena/57a50d09-felezjoo-pi`. Both are branched from `23f0846`, so the final6
  tree of the old branch was fast-forwarded onto this one (no rewrite, no lost
  commit). Everything below is on `arena/cf3375ab-felezjoo-pi`.
* PR **#48** still points at `arena/57a50d09-felezjoo-pi`; it cannot receive
  commits from this branch. Either retarget it or open a new PR from
  `arena/cf3375ab-felezjoo-pi`.
* The "work in progress" described in the handoff (m_hp_refuse in `fj_search.c`
  plus `probe_highpower/hpfloat/hpmsg/menubeep/menuexit.js`) was **never
  committed** and did not exist in the repository. It was re-implemented and
  re-measured in step 9.3a-9.

## Position of the image

| quantity | value |
|---|---|
| file | `final6/hex/x3_335_clone_final.hex` |
| size | 16226 bytes (49.5 % of 32 KB) |
| sha256 | `798b1e654a20bde39edfda4bfdb7f016e137e0c3b68ed30abcb88e583264e2c4` |

## Exact next commands

```sh
cd /home/user/FelezJoo-PI
# toolchain (was missing from /tmp in this session):
mkdir -p /tmp/avrw && (cd /tmp/avrw && npm install @horang-corp/avr-gcc-wasm)
node final6/tools/build_wasm.mjs final6/src final6/hex/x3_335_clone_final \
     final6/src/fj_main.c final6/src/fj_boot.c final6/src/fj_hw.c \
     final6/src/fj_lcd_hw.c final6/src/fj_search.c final6/src/fj_eeprom.c
python3 final6/tools/gen_symbols.py
cd final6/sim && node cmp_boot.js && node cmp_menu.js && node cmp_search.js
node probe_eecmp.js && node probe_menuwalk.js && node probe_menuedit2.js
node probe_idlerate.js && node probe_repeat.js 0 1000 && node probe_hold.js 1000 DOWN
node probe_highpower.js            # 21 points, expect 0 mismatches
node probe_menubeep.js 200         # expect no tone-register writes on either image
node probe_menuexit.js 2 1 2600    # exit timeline, expect the same event shape
node cmp_target.js 400 9.5         # open: LCD 58 / audio 60 / bar 69-vs-70
```

## Step 9.3a-9 result (committed)

* Guard `0x1C76..0x1CE6` implemented (`m_hp_refuse`), 21 differential points,
  0 mismatches between oracle and clone.
* Menu key loop rebuilt from `0x1BFE..0x1C76`: wait first, then sample OK and
  `r18` (r18 is sampled at `0x1C6E`, i.e. AFTER the wait).
* Exit screens: `m_delay_screen()` = `0x858` (title `"     Delay:"`, acquisition,
  `0x02F3` value line, 650 ms, clear, window reset, status line); unchanged path
  = 200 units + clear + 70 ms + status line (`0x1F18..0x1F3E`).
* **Menu key beeps do NOT exist** in the original (measured: no write to
  `0xB0/0xB1/0xB3` on any of the 11 rows, both images).
* `rebalance()` no longer stores the measured delay into the edited cell
  `0x0641`; it goes to `s_delay_meas` (`0x062B`), so the status line keeps the
  edited D value like the oracle.

## Step 9.3a-10 result (committed)

* Boot marker is a single BYTE write `[4]: 8->9` at 4759 ms (the clone used a
  word write and produced 4 EEPROM writes instead of 3). Now 3 vs 3, identical
  addresses/values/times (`probe_eew.js`).
* `0x1EC0` / `0x1EFE` are the frequency / pulse WORD writes of the menu exit
  path, NOT the marker. The marker site is below 0x1000 (`0x2486` per timing).
* Operating counter `0x4686..0x470A` decoded: 32-bit `Y+0x14` +1 per frame,
  limit = Frequency (200), real 32-bit divide at `0x46B6`. Measured with the new
  `probe_cnt.js` (pc hook at `0x46C6`).
* The increment block `0x46D6` is entered **0 times in 60 s** even when the
  quotient reaches 3 ⇒ the gate is not `quotient >= 3`; no EEPROM write from
  that block is implemented (UNVERIFIED).
* Big side effect: `ADMUX = 0x40` at the end of the frame. `cmp_target 400 9.5`
  went from LCD 58 / audio 60 / bar 69-vs-70 to **LCD 2 / audio 4 / bar 69 = 69**.
  Frame period is now +15 us (was -16 us): 69659 vs 69644.

## Step 9.3a-11 result (committed)

* Frame period: **69644 vs 69644 us (difference 0)** — was -22 us at step 9.
  Method: the counter block of 0x4686..0x470A was measured at 779.8 cycles
  (pcWatch between 0x4686 and 0x470A, probe_cnt.js); the clone runs the
  equivalent test `cnt >= 3*limit` (no division) plus `_delay_loop_1(100)`
  (300 cycles) so the block costs the same.
* FJ_TAILPAD/FJ_TAILNOPS were NOT needed and are not used.
* Still open: 10 post-pulse-tail diffs, and cmp_target now shows LCD 8 /
  audio 6 (bar 69 = 69). The cmp_target count depends on the frame phase: with
  the (wrong) 69659 us period it read LCD 2 / audio 4. Compare only together
  with the period.

## UNVERIFIED items carried forward

1. `0xF10(0, 0x44)` costs 10 ms / 70 ms but produces no visible event; its job
   is unknown (flash below `0x1000` is not in the listing).
2. `0x061B`/`0x061C` (`s_iron`/`s_iron_hi`) are zeroed at `0x1F18`; not done in
   the clone (cell map not confirmed).
3. `OCR2A` ramp 0..6 at `0x2AB8` (exit) missing — belongs to 9.3a-13.
4. Volume→`0x0625 = (volume-1)*5` side effect at `0x1D3A..0x1D42` not done.
5. Ground-change ring wipe `0x054D+2*i`, i = 6..100 (`0x1DD0..0x1E0C`) not done:
   part of it lands outside `s_ring[91]`.
6. Row-0 repeat count 74 vs 72 (one 10 ms probe sample).
7. `probe_hpfloat.js`/`probe_hpmsg.js` were never recovered; the guard was
   verified differentially instead (stronger: both images, 21 points).
8. Real gate of the counter increment (`0x46D6`) unknown; `0x0628` and `0x0617`
   roles unknown; effect of `0x007C = 0x40` assumed to be `ADMUX`.
9. The 10 post-pulse-tail diffs are still open (second half of 9.3a-11).
10. The 300-cycle calibration in the counter block is a COST match, not a copy
    of oracle code; it must go away once the real 22 us difference is found.
