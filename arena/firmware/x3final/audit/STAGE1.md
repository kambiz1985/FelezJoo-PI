# Stage 1 — inventory and provenance

Date: 2026-12-19. Auditor is independent of the x3fix author. All statements below
are from the current checkout unless explicitly marked as a historical claim.

## 1.1 Git state

`git log --oneline -25` contains exactly one (grafted) commit:

```
a1309af (HEAD -> arena/dda3aca9-felezjoo-pi, origin/main, main)
x3fix: record real timing evidence for candidate build
```

`git status --short` is empty; there is no stash. Thus there are no surviving
uncommitted root edits to preserve. The old historical commit names quoted in
`sim/avr_size.txt` (`e0adbae`, `ff06c01`) are not in this checkout and cannot be
inspected.

### Root fix claims (report only, not changed)

* `main.c:889` is still
  `uint32_t adc_mv = ((uint32_t)avg * VREF_MV + 511UL) / 1023UL;`
  There is no `/1024` form and no `/1023` → `/1024` edit in the working tree.
  The claimed old uncommitted root fix is therefore **not present / lost**.
* The tracked root `Makefile` already contains `test-main`, `test-timing`,
  `test-all` and `hex-wasm` targets (and `main.c` host-test plumbing). There is
  no literal `test:` target. Since the tree is clean and history has one grafted
  commit, the claimed former uncommitted Makefile delta cannot be recovered or
  proven lost; the current tracked test targets are present.

## 1.2 ELF size evidence

The x3fix tree contains `.hex` files but no `.elf` files, so the old
`avr-size --format=avr --mcu=...` figures could not be audited from an ELF that
exists in the tree. Each x3fix source was therefore rebuilt read-only with the
Arduino AVR GCC 7.3.0 WebAssembly toolchain (`@silinx/avr-gcc`, avr-libc,
ATmega328P). Section sizes were read from the resulting ELF with `readelf -SW`
(equivalent accounting to `avr-size`: flash = `.text + .data`, static RAM =
`.data + .bss`). The WASM package cannot link with GCC LTO (no linker plugin),
so these are **no-LTO rebuilds**; the historical x3fix Makefile used `-flto`.

| x3fix variant | rebuilt ELF flash | ELF .text | ELF .data | ELF .bss | ELF static RAM | RAM free | native x3fix hex bytes in tree | native hex SHA-256 (first 12) |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| v16.18 | 32,052 | 32,018 | 34 | 1,211 | 1,245 | 803 | 31,432 | `da551e6b71f0` |
| v16.19 | 32,752 | 32,716 | 36 | 1,160 | 1,196 | 852 | 32,310 | see tree |
| v16.19-Opt | 33,534 | 33,496 | 38 | 1,149 | 1,187 | 861 | 32,530 | see tree |
| v16.20 | 31,830 | 31,792 | 38 | 1,150 | 1,188 | 860 | 30,928 | see tree |
| v16.21 | 31,390 | 31,352 | 38 | 1,199 | 1,237 | 811 | 30,506 | `e43b63bf71c3` |

Important consequences:

* The no-LTO rebuild reproduces the candidate RAM figures exactly
  (v16.18 = 1,245; v16.21 = 1,237), which corroborates REPORT_v2's RAM table.
* v16.19 no-LTO has only 16 B flash margin and v16.19-Opt no-LTO exceeds
  32,768 B. They remain **FROZEN/UNTOUCHED** as instructed; this is a
  no-LTO toolchain artifact, not a new source defect, and no v16.19/Opt output
  is part of the x3final deliverable.
* The two deliverable sources have safe no-LTO margins:
  v16.18 32,768 − 32,052 = 716 B; v16.21 32,768 − 31,390 = 1,378 B.
  Both exceed the required >=200 B margin.

## 1.3 Report-number reconciliation

| Claim / artifact | Claimed value | Current tree evidence | Verdict |
|---|---:|---|---|
| REPORT.pdf v16.18 flash/free | 32,246 / 522 | Historical (pre-`e0adbae` per avr_size.txt); no matching ELF in tree | Not a current-tree measurement |
| `sim/avr_size.txt` "tree baseline" v16.18 | 32,522 / 246 | Shipped `firmware/v16.18/FelezJoo_v16.18_16x2_Full.hex` is 32,152 B; current x3fix candidate hex is 31,432 B | Label refers to an unshipped source build, not the shipped hex or current candidate |
| `sim/avr_size.txt` "current" v16.18 | 31,610 / 1,158 | Current candidate hex is 31,432 B; REPORT_v2 also says 31,432 B | **Stale** relative to final candidate |
| REPORT_v2 v16.18 candidate | 31,432 B, RAM 1,245 | Hex bytes = 31,432; no-LTO ELF RAM = 1,245 | **Corroborated** |
| REPORT_v2 v16.21 candidate | 30,506 B, RAM 1,237 | Hex bytes = 30,506; no-LTO ELF RAM = 1,237 | **Corroborated** |
| `sim/avr_size.txt` "current" v16.21 | 30,772 / 1,996 | Current candidate hex is 30,506 B | **Stale** relative to final candidate |
| x3fix final_timing.txt v16.18/v16.21 flash | 32,522 / 30,928 | Those were pre-candidate numbers; current hex = 31,432 / 30,506 | **Stale**; timing numbers need not describe the final candidate |

The two REPORT_v2 candidate hashes match the actual tree files:

```
da551e6b71f0e1d0b835d4cb41efb5dbdeeaf33e265189978d990556f964f685  v16.18
e43b63bf71c38795088e05fef8c0a4fc775557994ac22e32cbd439842e9f2425  v16.21
```

## 1.4 Independent timing sanity of rebuilt toolchain

`firmware/x3final/sim/timing_audit.js` is a copy of the x3fix timing runner
with explicitly selected builds. Running it on the original x3 with the real
FULL EEPROM reproduces the supplied reference facts (20 MHz):

```
pulse width = 159.900 us
turn-off -> sample1 = 11.500 us (min 1.900)
sample1 -> sample2 = 21.600 us
pulse period = 4995.050 us
samples/pulse = 7.0
```

So the harness and the local rebuild pipeline are usable for the later
acceptance rows. Detailed timing verdict is Stage 2.
