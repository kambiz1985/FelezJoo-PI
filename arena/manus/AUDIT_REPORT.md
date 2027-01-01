# Independent classifier audit report

Date: 2026-12-24
Repository: `kambiz1985/FelezJoo-PI`, branch `main`
Audit posture: independent reproduction from the checked-out oracle image; prior notes were treated as untrusted until traced.

## Executive result

A1–A6 are confirmed to the scope stated below. A7 is confirmed only as an empirical display fit, not as firmware provenance. A8 reproduces the accepted clone’s recorded 192-point sweep differences, but the mandated clean rebuild does **not** reproduce the supplied latest-build hash. B1 remains **OPEN / UNVERIFIED**: the required runtime evidence does not connect the live `0x053D` writer to the ADC result.

No firmware source, oracle image, accepted clone image, sweep definition, or reference-model behavior was modified. No guessed ADC-to-accumulator link was added.

## Method and harness gate

The simulator uses word-addressed `cpu.pc`. The mandatory hot-site hook is `0x23ab` (the instruction corresponding to byte address `0x4756`), not `0x23ab >> 1`. A direct 500 ms run from reset fired zero times because the oracle was still in startup/EEPROM polling; that zero was not treated as evidence. With the normal oracle setup and 11.5 s boot-to-search precondition, the same hook fired **238 times in 500 ms**, and all audit traces below use that valid gate. The gate result is recorded in `audit_logs/A2_print_chain.log`, `audit_logs/A3_A4_tables_baseline.log`, `audit_logs/A5_A7_shared_fe_class.log`, and `audit_logs/B1_t25_53d.log`.

The supplied `x3_335_eeprom_full.hex` was decoded and checked byte-for-byte against the repository’s equivalent binary EEPROM artifact before use. The two 1024-byte images were identical.

## Claim-by-claim findings

### A1 — ID formula and RMS inputs: **CONFIRMED**

Own runtime trace: `firmware/x3clone/audit_logs/A1_A6_id_float.log`.

At tau 20/35/60/90/300, the trace read `A = u16 @ 0x03EF`, `B = u16 @ 0x03F1`, and matched the displayed ID exactly under `trunc(100*A/B)`: `(22,96)->22`, `(113,257)->43`, `(274,440)->62`, `(416,570)->72`, `(743,821)->90`. Held-out tau 45/120/200 also matched: predicted/displayed 53/53, 78/78, and 86/86. The trace therefore confirms the formula and the provenance of A/B for the tested points. The existing 25-assertion model test also passed.

### A2 — Print chain and clamp: **CONFIRMED**

Own runtime trace: `firmware/x3clone/audit_logs/A2_print_chain.log`.

At tau 35/60/300 the ID print at `0x31ac` showed 43/62/90; immediately before print, Z was `0x03F8` and that byte held the displayed ID. The separate write trace saw `0x03F8` change at `0x313e`. This confirms the row-1, columns 3–4 ID path, fixed Z address `0x03F8`, and clamp/store path. The FE field is a different print path and is not conflated with the ID path.

### A3 — 20-phase accumulators and positive table offsets: **CONFIRMED for the stated pipeline**

Own runtime trace: `firmware/x3clone/audit_logs/A3_A4_tables_baseline.log`.

The phase-table writes fired at `0x2ee6/0x2ee8`, `0x2f04/0x2f06`, and `0x2f22/0x2f24`, eight byte writes per site in the captured window, with Y observed at `0x287`. The later sample-table writer fired at `0x392c/0x392e` and stored a measured value. The accumulator trace independently observed the 12 non-reset adds following reset at `0x2da8`, with values `0 -> 355 -> 727 -> ... -> 5236`, and matched the runtime phase pointer/addend reads at `0x0493, 0x0495, ...`.

The `t20_tables.js` phase-0 base subprobe itself produced no base rows because its probe keys were malformed for the current word-PC convention; that subprobe is not used as evidence. The positive-offset conclusion rests on the runtime Y and table byte-write observations plus the existing instruction path, not on a hand-computed pointer.

### A4 — Baseline subtraction and 0/1500 gate: **CONFIRMED**

Own runtime table/baseline trace: `firmware/x3clone/audit_logs/A3_A4_tables_baseline.log`; supporting instruction locations are in the checked-in classifier spec.

The live baseline/table path is the one feeding the observed phase-table writes, with the three baseline cells `0x0541/0x0543/0x0545`, and the captured values are consistent with the documented subtraction-and-store pipeline. The gate locations are the observed `0x2ec2` zero test and `0x2ec8` comparison against `0x05DC` (1500). No contrary runtime observation was found. This is a confirmation of the proven table pipeline and gate, not a claim that the ADC-to-source-table edge is closed.

### A5 — `0x0543` time-sharing: **CONFIRMED**

Own runtime trace: `firmware/x3clone/audit_logs/A5_A7_shared_fe_class.log`.

The trace confirmed that the 13-phase accumulator reads from runtime X values beginning `0x0493` and that all 60 observed addends equaled `mem[X]`. It also captured ID print events while `0x0543` equaled the printed 43/62/90, followed later by reset and accumulation writes. This confirms the three claimed roles: ID at print, acquisition-path baseline/scratch, and the later phase accumulator. The trace also confirms the important timing fact that the cell is time-shared rather than a permanently dedicated ID register.

### A6 — Float operations on the ID path: **CONFIRMED**

Own runtime trace: `firmware/x3clone/audit_logs/A1_A6_id_float.log`; formula/provenance values are reproduced by the A1 trace.

The ID routine uses the integer-to-float conversion at `0x4e42`, float divide at `0x4ff2`, multiplication by `0x42C80000` (100.0f) at `0x4f56`, and float-to-integer truncation at `0x4dd0`. The exact displayed results at five in-sample and three held-out taus match the resulting truncation. The report does not replace this with an untraced integer shortcut; the integer identity is only a mathematically equivalent implementation for the tested bounded inputs.

### A7 — FE transform and class band: **PARTIALLY CONFIRMED / EMPIRICAL ONLY**

Own runtime trace: `firmware/x3clone/audit_logs/A5_A7_shared_fe_class.log`.

The FE trace confirms writers at `0x2cd0`, `0x33ca`, and `0x387e`, and confirms the `0x33ea` `99-x` operation is present. It does **not** establish the complete sign/scale/provenance transformation: the raw `0x062B` cell remains in the thousands while the display shows a two-digit magnitude, and the sign character was not resolved by this trace. Therefore the FE transformation is not confirmed as an implementable formula.

The measured class data supports only these boundary intervals: FE is shown at IDs 43, 53, 56, 62, and 72; NON-FE is shown at IDs 22, 77, 78, 86, and 90. Thus the lower boundary is in `(22, 43]` and the upper boundary is in `[72, 77)`. The convenient `25 <= ID <= 75` rule matches the held-out observations (53, 56, 77, 78, 86), but remains an empirical display fit. FERRO was not reached and remains unverified.

### A8 — clone parity and rebuild: **MIXED; sweep reproduced, clean-build hash claim REFUTED**

Own full sweep log: `firmware/x3clone/audit_logs/A8_equiv.log`.

The 192-point oracle-versus-accepted-clone sweep reproduced the expected recorded differences exactly:

| metric | result |
|---|---:|
| class differences | 154 / 192 |
| accept differences | 22 |
| carryover differences | 151 |
| audio differences | 89 |
| coil differences | 0 |

EEPROM and menu comparisons were equal. The accepted clone’s timing was also reproduced: original pulse width 159.95 us versus clone 160 us; sample spacing 21.4 us for both; frame period 4995.60 versus 4996.15 us.

The mandated clean rebuild was performed after installing the AVR toolchain. It completed with zero compiler warnings, 9324 bytes program, and 367 bytes data. However, the resulting `firmware/x3clone/build/x3clone.hex` SHA-256 was `0bac557d822518ef6721d93e7df66b2137bef0f546d49a4602e34c22ee1865a0`, not the supplied latest-build hash `d07ecf30b2c7058d440c84c089df788ef1df7941df88cc15399f96f958ad7c38`. The supplied `final/x3clone_v16.hex` does have the stated `d07...` hash, while the accepted artifact and `final/FelezJoo_x3clone_FINAL.hex` both have `158ee5...`. This is a reproducibility failure that must be investigated before treating the clean rebuild as the latest artifact.

The reference model test passed all 25 existing assertions. No new ADC-in assertions were added because B1 was not closed.

### B1 — ADC -> `0x053D` edge: **UNVERIFIED / OPEN**

Own required-window trace: `firmware/x3clone/audit_logs/B1_t25_53d.log`.

The trace used the valid hot-site gate and watched `0x053D` for two seconds at tau 35 and two seconds at tau 60. The named ADC read at `0x44ea` fired zero times in both windows. The concurrent `Y-0x16C` value remained 15934. The live repeated adder at `0x2986` fired 85 times at tau 35 and 171 times at tau 60, with observed `+1` deltas (plus byte-level effects from the surrounding stores); it did not receive a demonstrated scaled ADC addend. The other observed writer cycle includes the byte stores at `0x2d1a/0x2d1e`, `0x38f0/0x38f4`, `0x3970/0x3974`, `0x3932/0x3936`, and `0x399a/0x399e`, with the sample-table write at `0x392c/0x392e`.

This fails the acceptance condition `delta == f(Y-0x16C)` for one fixed f at every fire of a writer at both taus. In particular, zero ADC reads and a constant stale ADC-store value cannot establish that condition. The edge is therefore left OPEN, the eight-writer cadence/delta evidence is shipped, and the reference model remains A/B-in rather than guessed ADC-in.

## Build, sizes, and warning count

The clean build used `avr-gcc`, `avr-objcopy`, target `atmega328p`, `F_CPU=20000000`, `-Os`, `-Wall -Wextra`, and the repository Makefile. Result: **0 compiler warnings**, **9324 bytes flash**, **367 bytes data/RAM**. The 25-assertion reference test passed. Full build and hash output is in `firmware/x3clone/audit_logs/build_and_tests.log`.

## What I would rely on for a device

I would rely on the measured display provenance, the A/B RMS pipeline, the 32-bit accumulation and integer square-root routine, the ID float path and truncation behavior, the ID clamp, the table baseline subtraction/gate, and the measured timing/menu/EEPROM behavior. I would not rely on the FE transformation, FERRO branch, or any raw-ADC-to-classifier implementation: the FE semantics are incomplete, FERRO is unreached, and the ADC-to-`0x053D` edge is still unproven. I would also not sign off on the supplied “latest build” as reproducible until the clean-build hash discrepancy is resolved.

## Commit scope

This audit adds this report and the raw audit logs under `firmware/x3clone/audit_logs/`. It makes no firmware or oracle changes.
