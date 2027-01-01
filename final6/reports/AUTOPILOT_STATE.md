# AUTOPILOT STATE — final6 clone of x3 3.35 FULL

Updated after every step. Read this first if a session was cut off.

```
current step : 9.3a-9  DONE (committed)
next step    : 9.3a-10 (EEPROM marker write condition + operating counter)
```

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
| size | 16178 bytes (49.4 % of 32 KB) |
| sha256 | `2fbd34e3d039056572755c737fd89de2516c6c38422362614d56a503222c1167` |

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
