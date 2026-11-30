# Phase 1 — Deep Code Audit & Bug Report + TC4427 / MCP6002 Justification

**Repository:** https://github.com/kambiz1985/FelezJoo-PI
**Latest commit audited:** `f0bbfa71ed03cb0e95d68fbb970e35ab1363841d` (2026-11-30, `main`, squashed import)
**Branch:** `arena/d9b09186-felezjoo-pi` (branched from `f0bbfa7`)
**Date:** 2026-11-30
**Auditor role:** Senior Embedded / PI Detector Engineer (STM32F4 + ESP32-C6 + mixed-signal + home-etch PCB)
**Scope:** `firmware/v17.0/` (latest dual-MCU architecture: STM32F411 BlackPill + ESP32-C6 LCD),
`pcb/v17-revB/` + `pcb/v17-lite/` + `pcb/v17/`, `firmware/v16.19-Opt/` (legacy AVR reference only).
**Method:** line-by-line review of `common/fj_protocol.*`, `common/fj_dsp.*`, `stm32_blackpill/hw.cpp`,
`stm32_blackpill/FelezJoo_Blackpill.ino`, `esp32c6_lcd/FelezJoo_ESP32C6_LCD.ino`, `pcb/v17-revB/hardware.py`;
host-test execution (`make test-v17`); cross-check of CMSIS register semantics (RM0368), datasheets
(TC4420/TC4427, MCP6002, IRF740/IRF840, STM32F411), and prior reports
(`docs/FelezJoo_v17_1_Bugs_FA.md`, `docs/FelezJoo_v17_1_Bugfix_FA.md`).

> **Supersedes:** the previous stub `docs/Phase1_Bug_Report_and_Technical_Justification.md`
> (which cited `firmware/FelezJoo_Hamid_v13.8.3.ino` and commit `75e1a68` and pointed to an
> external PDF). That stub does **not** describe the current v17 code and is replaced by this file.
> The v17.1 "20 bugfixes" in `docs/FelezJoo_v17_1_Bugs_FA.md` were re-verified: most are real,
> but **BUGFIX 1 is incomplete** (see P1-02) and **BUGFIX 4/5 rest on a wrong premise** about
> `rc_w0` status bits (harmless, but indicates the review gap this audit closes).

**Status: ⏸ AWAITING YOUR APPROVAL — Phase 2 (porting / PCB / simulation) will NOT start until you approve this report and answer §5.**

---

## 1. Executive summary

The v17 architecture is **directionally correct** and already implements most of what you mandated:
dual-MCU split (STM32 = real-time PI engine, ESP32-C6 = LCD + Wi-Fi AP + web app), SLIP + CRC16
framing at 921600 baud, 1 MSPS equivalent-time sampling, per-tap median/EMA, NLMS ground balance,
CFAR hold, 3D scan fusion. The shared `common/` core is genuinely portable and host-tested.

However, **the code as committed cannot be built, triggered, or trusted on hardware without fixes.**
Six Critical defects block correct operation (wrong ADC trigger source, 16-bit truncation of 32-bit
tap sums, 60 % τ/ID error, unclamped settings on both MCUs, blocking aux-ADC hang, and a 101× analog
gain stage that saturates and slew-limits the decay curve). A further ~20 High/Medium defects
(no DMA, no NVIC priorities, no ACK/retry, no watchdog, dead calibration/multi-freq features,
single-threaded ESP32 loop, long gate loop, single-supply MCP6002 overdrive, no AGND split)
must be fixed in Phase 2 before any depth/ID claim can be validated.

**Host-test status (this sandbox, g++ 11): `make test-v17` currently FAILS** — `fj_dsp.h` uses
`cosf()` without `#include <cmath>` (P1-24). On Arduino it compiles because `Arduino.h` pulls in
`<math.h>`; on the host (and in CI on some toolchains) it does not. This alone proves the
"tested on PC" claim is toolchain-fragile.

**What is salvageable:** `fj_protocol.*` (SLIP/CRC/length checks are sound), the per-tap filter
architecture, the exclusive-window concept, the RevB netlist discipline (single source of truth in
`hardware.py`), and the v17-Lite single-layer approach. **What must be rewritten in Phase 2:**
the STM32 sampling layer (DMA circular + timer TRGO + proper priorities), the aux-ADC path,
the settings validation layer on both MCUs, the AFE gain/attenuator network, and the gate-driver
footprint for TC4427. No module is "unsalvageable" in the sense of requiring a from-scratch
DSP rewrite — but the sampling and AFE layers require redesign, not patching.

---

## 2. Bug report table

Severity: **Critical** = wrong/dead detector or hang/safety risk · **High** = major depth/ID/stability
degradation or data loss · **Med** = degraded accuracy, drift, or robustness gap · **Low** = doc/cosmetic.
Type: Logic / Timing / Memory / Interrupt / Comm / Analog / Build.

| ID | File / Line | Sev | Type | Description | Fix proposal (Phase 2) |
|---|---|---|---|---|---|
| P1-01 | `stm32_blackpill/hw.cpp:152` | **Critical** | Timing/Logic | ADC trigger source wrong: `EXTSEL=8` = **TIM4_TRGO**, not TIM3_TRGO (RM0368: 6 = TIM3_TRGO). TIM4 is never clocked/enabled (`RCC` enables TIM2/TIM3 only). ADC never hardware-triggers → `ADC_IRQHandler` never fires → no frames. Comment claims "TIM3_TRGO" but code selects TIM4. | Set `EXTSEL=6`. Verify with scope (PA1 trigger vs PA6 pulse). Add `static_assert`/comment with RM0368 table reference. Gate Phase 2 on scope capture. |
| P1-02 | `common/fj_dsp.h:83-84` + `stm32_blackpill/FelezJoo_Blackpill.ino:146` | **Critical** | Memory | **BUGFIX 1 incomplete.** `hw.cpp` widened tap sums to `uint32_t` (max 44×4095=180 180), but `PulseFrame::sum[]` is still `uint16_t`. `pf.sum[i]=f.sum[i]` truncates modulo 65 536. Taps wrap to garbage; DSP `sum*16/n` is wrong on every strong target. Host tests use small synthetic sums and never catch it. | Widen `PulseFrame::sum` to `uint32_t` (protocol-independent, host+target). Add host test with `sum=180180` asserting no wrap. Saturate, never wrap, in any future narrowing. |
| P1-03 | `common/fj_dsp.cpp:319` | **Critical** | Logic | `fitTau(1.6f, …)` hardcodes 1.6 µs/bin (legacy AVR ADC step) while v17 ADC steps at **1.0 µs**. τ is 60 % too large; `ID10=140·log2(10τ)−365` shifts by `140·log2(1.6)≈+95` ID units. Gold window (150–600) is systematically wrong. | Pass `1.0f` derived from actual TIM tick (`1e6 / TIM_clock`). Add host test: synthetic τ=10 µs → ID within ±5. Make bin width a `Config` field set from `pps`/tick, never a literal. |
| P1-04 | `stm32_blackpill/FelezJoo_Blackpill.ino:108-128` + `esp32c6_lcd/FelezJoo_ESP32C6_LCD.ino:467-484` | **Critical** | Comm/Logic | **No validation on either side.** STM32 `MSG_SETTINGS` copies `sens/pulse/integral/pps/coil` raw (0–255). ESP32 `handle_settings` forwards `toInt()` raw (negative wraps to 255). `sens=255` → negative threshold (always active); `pulse=0` → CCR1=0 (no TX); `integ=0` → `n=0` → permanent overload. Only `CMD_SET_SENS` clamps; the main settings path does not. | Clamp on **both** MCUs (defense in depth): `sens 1–20, pulse 20–300 µs, integ 8–64 µs, pps 20–1000, coil 5–60 cm, iron 0–30, ground 0–10`. Reject out-of-range with `ACK ok=0`, keep last-good config. Host-test every boundary. |
| P1-05 | `stm32_blackpill/hw.cpp:188-196` + `FelezJoo_Blackpill.ino:151` | **Critical** | Interrupt/Timing | `fj_read_aux()` busy-polls `JEOC` with **no timeout**, called **every frame (200 Hz)**. ADC ISR (`hw.cpp:72`) also reads `JDR1` on `JEOC` — if injected completes during a regular ISR, the ISR clears `JEOC` before main polls → main spins forever with TIM3 still driving the coil (no watchdog). Each aux read also preempts/aborts a regular 1 MHz sample, skewing tap `n`. | Read aux at 5–10 Hz max, with 100 µs timeout + error counter. Move aux to **ADC2** (F411 has ADC1/2/3; PA4/PA5 mux to ADC2_IN4/5) or DMA-scan with injected disabled during TX. Never poll in the frame loop. Add IWDG (P1-12). |
| P1-06 | `pcb/v17-revB/hardware.py` U2/R5/R6/C13/R10/C14 + `fj_dsp.cpp` (AFE assumptions) | **Critical** | Analog | **AFE saturates and slew-limits.** MCP6002 stage is gain **101×** (`R6/R5=100K/1K`) with `VREF=1.65 V`: `Vout=101·Vin−165 V`. Input is AC-coupled flyback (tens of volts) via `C13 100 nF` + `R10 100 Ω` with **no attenuator**. BAT85 clamps limit `AFE_IN` to ~0–3.6 V, but 101× still rails the output on every pulse. Worse, MCP6002 GBW 1 MHz at gain 101 → **BW ≈10 kHz**, slew 0.6 V/µs → input slew limit ≈6 mV/µs. The first 20 µs of decay (MHz content) is distorted; τ fit and FE are meaningless. | Redesign in Phase 3: **attenuate first** (e.g. 10:1 divider or capacitive tap), then gain **10–20×** (BW 50–100 kHz). Add series-R + shunt-C protection sized for flyback energy. Validate by scope + LTspice (Phase 4) before re-tuning DSP thresholds. See §4.2. |
| P1-07 | `stm32_blackpill/hw.cpp:49-73` (whole file: no DMA) | High | Timing/Interrupt | **No DMA.** ADC ISR at 1 MHz (1 M interrupts/s, 4-iteration loop + branches ≈50–100 cycles) consumes 50–100 % CPU, starving `loop()` (DSP float, UART, telemetry). Any stall (aux poll, `Link.write` block, DSP) jitters sampling. User mandate was DMA circular; current code is ISR-polling. | Phase 2: **TIM3 TRGO → ADC1 DMA circular** (e.g. 2×1024 half-buffers), HT/TC callbacks process bulk blocks. ISR only for overrun/error. This is the single largest latency/stability win. |
| P1-08 | `stm32_blackpill/hw.cpp:139,157` | High | Interrupt | **No NVIC priorities.** `TIM3_IRQn` and `ADC_IRQn` both default priority 0. TIM3 ISR (frame copy + `millis()`) can delay the 1 MHz ADC ISR past its 1 µs period → `OVR` (never checked/cleared) → silent sample loss. No priority, no overrun counter. | Set `ADC` highest (0), `TIM3` next (1), `USART2`/`SysTick` lower. Clear/check `OVR`, count overruns, expose in telemetry. Document priority map in `board.h`. |
| P1-09 | `stm32_blackpill/hw.cpp:77-92` + `213-219` | High | Interrupt/Memory | **Single-slot publish with silent overwrite.** TIM3 ISR overwrites `s_pub` every pulse; if `loop()` stalls, frames are lost with no counter. `fj_take_frame()` uses `__disable_irq()` (blocks **all** IRQs including 1 MHz ADC) for a ~15-word copy → jitter. `millis()` called inside TIM3 ISR. | Double-buffer (or 4-deep ring) + overrun counter. Copy with ADC-IRQ masked only (or lock-free sequence). Move `millis()` to main; timestamp in main. |
| P1-10 | `common/fj_dsp.h:102` + `FelezJoo_Blackpill.ino` (never sets `frame_rate_hz`) + `fj_dsp.cpp:180-181` | High | Logic/Timing | `Config::frame_rate_hz` defaults to 200 and is **never updated from `pps`**. Notch biquads hardcoded `fs=200`, `BumpGuard`/`NoiseFloor` use `1000/frame_rate_hz`. At `pps=20` or `1000` (both reachable via settings), notch frequency, bump decay, and CFAR hold timing are all wrong. | Sync `cfg.frame_rate_hz = cfg.pps` in every settings/pulse path. Recompute notch coefficients on `pps` change (or normalize to per-frame domain). Host-test at pps=50/200/1000. |
| P1-11 | `common/fj_dsp.cpp:256` + `fj_dsp.h` `GroundBalance` | High | Logic | **NLMS unnormalized.** `gb_.update(primary, lp[3])` where `primary`=sum of taps (up to 262 k) and `ref`=single tap (up to 65 k). `denom=1+ref²` (≈4×10⁹) makes `Δw≈μ·y/ref` ≈0 → `w` effectively frozen; when `w≠0`, `w·ref` dwarfs `primary`. Ground balance does nothing predictable. | Normalize taps to ADC units (`sum/n`) before NLMS, scale `ref` to ~1.0, or replace with EMA baseline subtraction (`primary − EMA(late)`). Re-tune `μ` on synthetic ground+target data. |
| P1-12 | Whole STM32 + ESP32 (no `IWDG`/`WWDG`/failsafe) | High | Logic/Safety | **No watchdog, no failsafe.** If ADC/aux hangs (P1-05), UART dies, or ESP32 disconnects, STM32 keeps last settings and keeps pulsing forever. No link timer, no safe-state revert, no gate pulldown at the MOSFET gate itself (`R9` is at driver *input* only). | IWDG 500 ms fed in `loop()`; link-loss timer (5 s) → revert to safe `pps=200/pulse=150/sens=10`; 10 kΩ gate-to-source at Q1; TX pin low during reset (already via pulldown, add gate pulldown). |
| P1-13 | `FelezJoo_Blackpill.ino:170` + `fj_protocol.h` `ScanPoint::amplitude` | High | Memory/Comm | `sp.amplitude=(int16_t)strength` wraps: `strength` (Q4 sum, up to ~262 k) exceeds `int16` range. Strong targets report **negative** amplitude to ESP32/web/ScanMap. `snr_x10=(int16)(snr*10)` (line 239) similarly wraps when `snr>3276`. | Saturate to `32767` immediately; Phase 2: widen `ScanPoint::amplitude` to `int32` with protocol version bump, or scale to ADC units (`strength/16`, max ~16 k, fits `int16`). Clamp `snr_x10`. |
| P1-14 | `esp32c6_lcd/FelezJoo_ESP32C6_LCD.ino:455-464,467-525,888-946` | High | Comm/Timing | **Single-threaded ESP32 loop.** `WebServer::handleClient()` + full-screen TFT redraw (250 ms) + UART poll share one `loop()`. TFT SPI block (~30 ms+) starves UART RX (921600 baud, 128 B FIFO) → SLIP frames dropped (CRC resync hides it as "telemetry gaps"). Comment claims "link task" but no FreeRTOS task exists. | Split: Link task (UART+decoder, core 0, priority high) + UI/Web task. Ring-buffer UART RX. Never block link on TFT/Web. |
| P1-15 | `pcb/v17-revB/hardware.py` U1/Q1/R1 + `FIXED` coords | High | Analog/Design | **Gate loop too long, no fast-off, no gate pulldown.** U1 at (12,46), Q1 at (24,14) ≈32 mm apart; `R1 10 Ω` auto-placed. Loop inductance (~30–40 nH) + TC4420 6 A edges → ringing/EMI. `R1` symmetric (no fast turn-off diode) → slow fall extends blanking delay. No 10 kΩ gate-to-source at Q1. | Phase 3: place TC4427 adjacent to Q1, `Rg` within 5 mm of gate, loop <15 mm. Split `Rg` (e.g. 22 Ω + 1N4148 ∥ 4.7 Ω) for fast-off. Add 10 kΩ gate-source. See §4.1. |
| P1-16 | `pcb/v17-revB/hardware.py` U1 (TC4420) vs user mandate (TC4427) | High | Design | **TC4420 ≠ TC4427 pinout.** RevB U1 uses TC4420 DIP-8 (`1/8 VDD, 2 IN, 4/5 GND, 6/7 OUT`). TC4427 DIP-8 is (`1 IN, 2 GND, 3 OUT, 4 NC, 5 IN, 6 GND, 7 OUT, 8 VDD`). Not a drop-in; schematic/PCB/BOM must change. BOM/wiring say "TC4420 / TC4427" as if interchangeable — they are not. | Decide in §5 Q1. Recommended: redesign for **TC4427** (1.5 A sufficient, §4.1), single channel used, second channel NC (or paralleled for 3 A if scope demands). Update `hardware.py`, schematic, BOM, wiring docs together. |
| P1-17 | `common/fj_protocol.*` + both `on_frame` handlers (ignore `seq`, ignore `MSG_ACK`) | High | Comm | **Fire-and-forget link.** `seq` is encoded but never validated; `MSG_ACK` is sent by STM32 but **never read** by ESP32; no retry, no timeout, no state resync. A CRC-dropped `MSG_SETTINGS` silently diverges ESP32 `cur` vs STM32 `cfg`. `CMD_PING` from STM32 `setup()` is ignored by ESP32 (no handler). | ACK with echoed `seq` + 3× retry (100 ms) for SETTINGS/COMMAND; ESP32 re-pushes settings on link restore; STM32 link-loss flag in telemetry. Keep SLIP/CRC (sound), add reliability layer. |
| P1-18 | `stm32_blackpill/hw.cpp:130,161` + `platformio.ini` | High | Timing | **Clock assumption undocumented.** `PSC=84` assumes 84 MHz timer clock. WeAct BlackPill F411CE standard config is 100 MHz SYSCLK (25 MHz HSE → PLL), APB1 timer clock 100 MHz → tick 1.19 MHz, pulse/ADC 19 % fast. Code never reads `SystemCoreClock` or documents the core clock. Buzzer (TIM2) shares the error. | Derive `PSC = TIM_clock/1e6 −1` from `SystemCoreClock` + APB prescalers at runtime. Document expected core (100 MHz) in `board.h`. Verify by scope in Phase 4. |
| P1-19 | `common/fj_dsp.cpp:144-166` + `FelezJoo_Blackpill.ino:88-90` (`CMD_CALIBRATE`) | High | Logic | **Depth calibration dead.** `depth_from_amplitude` defaults `ref=threshold·64, zr=10 cm` when `ref_amp=0`. `ref_amp/ref_depth` are **never set** by any protocol message; `CMD_CALIBRATE` only calls `dsp.reset()`. Depth is therefore relative to live threshold (sens/noise/guard) and jumps when sens changes. | Implement calibrate flow: `CMD_CALIBRATE arg=3` captures `ref_amp` at known depth, persists to flash, `depth_from_amplitude` uses absolute ref. Until then, label depth "relative" in UI. |
| P1-20 | `common/fj_dsp.cpp:133-142` (`fe_from_taps`) + `168-176` (`classify`) | High | Logic | **FE=-1 bypasses iron gate.** `fe_from_taps` returns −1 unless `a0>a1>a3` strictly monotonic. Saturated/clipped AFE (P1-06) breaks monotonicity → `fe=-1` → `classify` skips iron test → large iron in gold window (150–600) classifies as **GOLD**. `classify` also maps `UNKNOWN→NONE` via mask (`1<<(6-1)=32`, mask `0x0F` → 0), hiding unknowns. | Treat saturated taps as high-FE (iron) explicitly; require `fe≥0` for GOLD (else UNKNOWN, never GOLD). Preserve UNKNOWN through mask. Host-test saturated-iron case. |
| P1-21 | `stm32_blackpill/FelezJoo_Blackpill.ino:74-79` | High | Memory/Logic | `CMD_SET_PULSE`: `pulse_width_us=(uint8)(arg1*2)` wraps for `arg1>127` (e.g. 200→144 µs). `cfg.pps` keeps unclamped `arg2` (up to 32767) while `fj_tx_apply` clamps internally → config/telemetry mismatch. No upper clamp vs `ARR` in `cfg`. | Clamp `arg1` to 10–150 (pulse 20–300 µs) in `uint16` before narrowing; clamp `pps` 20–1000 in `cfg` itself; clamp `CCR1<ARR` and store clamped value. |
| P1-22 | `esp32c6_lcd/FelezJoo_ESP32C6_LCD.ino:455-464` + `handle_settings` | High | Comm/Security | **Unauthenticated remote reboot.** Wi-Fi AP (`FLEZJOO-17`/`12345678` hardcoded) exposes `GET /api/cmd?cmd=11` (`CMD_REBOOT`) to any LAN client. `CommandPayload::token` (`0x5A5A5A5A`) is never checked by STM32. No auth, no rate limit. | Remove `CMD_REBOOT` from web API (physical button only). Check `token` on STM32 or remove field. Document AP password change procedure. |
| P1-23 | `pcb/v17-revB/hardware.py` U2 VSS=GND + R14/D3/D4 | High | Analog | **Single-supply overdrive risk.** MCP6002 `VSS=GND`, input biased to 1.65 V via `R14 1 MΩ`. Negative flyback below GND is clamped only by BAT85 `D3` (−0.3 V = absolute-max boundary). Input overdrive beyond rails risks phase inversion / latch-up on MCP6002 (RRIO but not overvoltage-tolerant). | Series-R + dual clamps sized so `AFE_IN` stays within −0.3…+3.6 V under worst flyback; verify by LTspice + scope. Consider AC coupling with lower bias impedance + explicit protection divider. |
| P1-24 | `common/fj_dsp.h:328-329` (missing `<cmath>`) | High | Build | `MainsDetector::push` uses `cosf()` but header includes only `<stdint.h>/<stddef.h>`. Host build fails: `make test-v17` → `error: 'cosf' was not declared` (reproduced in this sandbox). Arduino masks it via `Arduino.h`. | Add `#include <cmath>` to `fj_dsp.h`. Re-run `make test-v17` + CI. Add `-Werror` host build to CI (already present, but toolchain-dependent). |
| P1-25 | `common/fj_dsp.cpp:62-110` (`DecayEstimator`) | Med | Logic/Memory | `base_[bin]` is min-ever (only decreases); `sum_[bin]` EMA (0.92/0.08) never decays to zero; `hits_` saturates at 65535. Over 24 h, baseline drifts down, `amp=sum−base` inflates, τ biases. No periodic reset except manual calibrate. | Sliding-window baseline (e.g. 10 s min-tracking with slow rise) or periodic `reset()` of `base_` when curve idle. Document 24 h drift test in Phase 4. |
| P1-26 | `common/fj_dsp.h:318-340` (`MainsDetector`) | Med | Logic | `e50_/e60_` integrate `x²` with `x` up to 65 k (`x²≈4×10⁹`, float precision loss); `n_` grows unbounded (`cosf(w·n)` loses precision after ~1 h at 200 Hz); `fs` assumed 200 (see P1-10). `detect()` threshold `1.0` is meaningless at this scale. | Normalize `x` (÷1000), wrap phase (`n mod period`), use live `fs`. Or replace with Goertzel on normalized signal. Host-test 50 vs 60 Hz discrimination. |
| P1-27 | `common/fj_dsp.cpp:353-356` (quality) | Med | Logic | `quality=40+6·snr` clamped 0–100, where `snr=strength/nf` (`nf≥2`, `strength` up to 262 k) → `snr` in thousands → quality **always 100** on any detection. Confidence is meaningless; ScanMap weighting and UI CONF% are decorative. | Derive quality from `strength/threshold` ratio + ID/FE agreement + guard state, calibrated to 0–100. Host-test weak vs strong targets. |
| P1-28 | `common/fj_dsp.cpp:377-410` (`ScanMap::add`) | Med | Logic | "Confidence-weighted voting" is dead code: `votes_` accumulates but `cls_` is set only if `cls==0` or same; the `else` branch is empty. **First class wins forever** per cell. Comment claims voting; code does last-writer-wins inverted (first-writer-wins). | Implement true per-class vote arrays (4× float per cell — memory: 64×64×40×4×4 B = 2.6 MB, too large for ESP32? Reduce grid or use `int16` votes) or remove claim and document first-wins. Phase 2 decision. |
| P1-29 | `FelezJoo_Blackpill.ino:81-85,119` | Med | Logic/Comm | `CMD_SET_GAIN` / `CMD_SET_ANGLE_SRC` are no-ops but `ACK ok=1`. `cfg.multi_freq` parsed but **never used** (no pulse alternation). `search_mode` stored but never applied. Phone/LCD believe settings took effect. | Return `ok=0` for unimplemented commands, or implement. Either implement multi-freq alternation or remove flag from protocol docs. Never ACK success for no-ops. |
| P1-30 | `esp32c6_lcd/FelezJoo_ESP32C6_LCD.ino:485,506,614` | Med | Logic | `reserved[5]` bit0 double-used: **LCD-owns-KEY** (`|=0x01`) and **theme** (`&1`). Setting theme=1 unintentionally enables LCD menu ownership (STM32 `lcd_menu=reserved[5]&0x01`). | Allocate separate bits: bit0=KEY owner, bit1=theme. Migrate with version note. Host-test both combinations. |
| P1-31 | `esp32c6_lcd/FelezJoo_ESP32C6_LCD.ino:335` + `425-453` | Med | Comm/Memory | `settings_pushed` overwrites STM32 state with ESP32 defaults on first telemetry, racing phone-app settings (no handshake). `handle_points` builds unbounded `String` (2000 pts × ~80 ch ≈160 KB, `reserve(4096)`) → heap fragmentation / watchdog on ESP32-C6. | Handshake: ESP32 requests STM32 state (or phone pushes first). Stream/chunk `/api/points` (e.g. 100 pts/response). Cap `points` retention with explicit overflow flag. |
| P1-32 | `pcb/v17-revB/hardware.py` (single `GND`, ferrites `L1/L2` only) | Med | Design | **No AGND/DGND split, no star ground.** Single `GND` net + hatched B.Cu pour. Violates mandate (analog ground separated, star at PSU). HV `SW` currents share return with AFE reference → ground bounce into MCP6002/ADC. | Split `AGND`/`DGND` (0 Ω or ferrite + star at buck/PSU entry). Keep AFE traces away from `SW`/`VBAT`. Phase 3 layout rule. |
| P1-33 | `pcb/v17-revB/hardware.py` `C5/C22/C9/C10` (auto-placed) | Med | Design | **Decoupling placement not guaranteed.** Driver (`C5 100 nF`+`C22 10 µF`) and AFE (`C9`+`C10`) caps are auto-packed in group regions, not constrained within 5 mm of IC VDD/VSS pins. TC4420 6 A transients + MCP6002 RRIO need tight loops. | Hand-place 100 nF within 3 mm of each VDD/VSS pair, bulk within 10 mm. Add placement constraints to generator. Verify in Phase 3 DRC. |
| P1-34 | `pcb/v17-revB/hardware.py` `D1 P6KE18A` + `J2 12-18 V` | Med | Design | **TVS margin zero at 18 V.** `P6KE18A` (standoff 18 V) on a rail specified to 18 V → high leakage at max VBAT; repetitive 200 pps flyback energy heats TVS. `C1 4n7/1 kV` snubber helps but TVS energy not calculated. | Limit rail to 15 V max **or** use `P6KE24A`. Calculate repetitive energy; verify by thermal test. Document max VBAT on silkscreen. |
| P1-35 | `pcb/v17-revB/` (148 vias, hatched GND) + `design_check.txt` | Med | Fab/Process | **Home-fab hostile + no DRC.** 148 vias (1.8/0.9 mm) + hatched B.Cu GND (0.9 mm hatch) is fragile for toner transfer (front/back alignment, hatch breaks). `design_check.txt` admits KiCad DRC never run. HV traces 0.9 mm undersized for 2–3 A coil pulses. | Base Phase 3 on **v17-Lite single-layer** (0.8/1.0 mm, 0.5 mm clearance, jumper vias) with HV traces widened to 1.5–2.0 mm. Run KiCad DRC/ERC before fab. See §5 Q5. |
| P1-36 | `common/fj_protocol.cpp:100-110` (Q4 split) + `FelezJoo_Blackpill.ino:44-46` | Low | Comm | Q4 `int32` split via `(int16)(v>>16)` uses arithmetic shift on negative (implementation-defined pre-C++20; works on ARM, fragile). `send_ack` echoes `seq_tx` (TX counter) not RX `seq` — ACK seq meaningless (and ignored anyway, P1-17). | Use `uint32` memcpy for Q4 halves. Echo RX `seq` in ACK. Document as C++20 `>>` on signed is arithmetic, or cast via `uint32`. |
| P1-37 | `pcb/v17-revB/hardware.py` `R2` note + `RevB README` §3 | Low | Doc | Stale scale comment: `R2` note says "firmware scale 267/47" (=5.68, wrong); firmware correctly uses `raw·4575/1000` (22 k/4.7 k on 3.3 V). RevB README repeats stale scale. | Fix comments to `4575/1000`. No code change. |
| P1-38 | `firmware/v17.0/README_FA.md` + `platformio.ini` (BLE) | Med* | Comm (gap) | **BLE bridge missing.** User objective requires ESP32-C6 as Wi-Fi/**BLE** bridge to mobile app. Code implements Wi-Fi AP + web app only; BLE mentioned as "ready/addable" but no GATT service, no `platform_ble_ready()` implementation beyond stub. | Phase 2: add BLE GATT (telemetry notify + settings write) alongside Wi-Fi AP, or explicitly descope BLE with rationale. *Gap vs objective, not a regression. |

**Notes on prior "BUGFIX" claims (re-verified):**
- BUGFIX 2 (SMPR 15→3 cycles), 3 (MODER clear), 6 (UART before IRQ), 8 (per-frame angle),
  9 (pps clamp), 10 (audio clamp), 11 (iron gate first + floor 200), 12 (depth −1 below threshold),
  14 (noise from late tap + cap), 15 (per-tap filters), 16 (spike-run always), 17 (voting claim —
  see P1-28, code does not vote), 20 (battery scale) are **real and correctly fixed**.
- BUGFIX 4 (`SR=~JEOC` "clears EOC") and BUGFIX 5 (`SR=0` ordering) rest on a **wrong premise**:
  TIM/ADC `SR` bits are `rc_w0` (write-0-to-clear, write-1 = no effect). `SR=~JEOC` writes 1 to EOC
  (no effect) and 0 to JEOC (clears) — already correct. `SR=0` also clears UIF. Both fixes are
  harmless but do not fix what they claim. No action needed beyond correcting comments.
- BUGFIX 1 (exclusive windows) is correct in `hw.cpp` but **incomplete** end-to-end (P1-02).
- BUGFIX 7 (sat reset in critical section) is **not actually implemented**: `s_sat` is copied/reset
  in TIM3 ISR without `__disable_irq()`; ADC ISR increments `s_sat` concurrently. Same-priority
  ISRs cannot preempt each other on Cortex-M, so the race is benign *only* while priorities stay
  equal — fragile once P1-08 is fixed. Phase 2 DMA design removes the shared counter entirely.

---

## 3. What the audit did NOT find (strengths to preserve in Phase 2)

- **Protocol framing is sound:** SLIP delimiters/escapes, CRC16-CCITT (init `0xFFFF`, poly `0x1021`),
  length checks (`len≤250`, `len_==len+5`), garbage-before-delimiter rejection, and LE helpers are
  correct and host-tested. Phase 2 keeps this wire format (adds ACK/retry on top, no breaking change).
- **Exclusive gated windows** (first-match-wins) correctly prevent triple-counting when
  `integral_us>16`. Keep the concept; move to DMA block processing.
- **Per-tap filter chains** (BUGFIX 15) are the right architecture for ID/FE. Keep.
- **Iron-gate-before-gold + floor 200** (BUGFIX 11) is correct policy. Keep, plus P1-20 hardening.
- **RevB generator discipline** (single `hardware.py` → KiCad/Gerber/BOM/netlist) is excellent
  for home fab. Phase 3 extends it rather than replacing it.
- **v17-Lite single-layer** (0.8/1.0 mm tracks, 0.5 mm clearance, 2.0 mm pads, jumper vias) already
  satisfies the toner-transfer mandate better than RevB. Phase 3 builds on Lite.

---

## 4. Technical justification — TC4427 + MCP6002 integration

### 4.1 TC4427 gate driver (mandated) — integration point: `PA6 → TC4427 → IRF740 gate`

**Why a dedicated driver at all (vs STM32 pin direct):** STM32F411 GPIO sources ~8 mA; IRF740 gate
needs ~60 nC in <200 ns (≈300 mA peak) plus Miller-plateau handling. Direct drive would be slow,
lossy, and EMI-noisy. A MOSFET driver is mandatory. The existing RevB already has this stage
(TC4420); the question is TC4427 vs TC4420.

| Parameter | TC4427 (mandated) | TC4420 (current RevB) | Implication |
|---|---|---|---|
| Peak source/sink | 1.5 A / 1.5 A | 6 A / 6 A | IRF740 needs ~0.6–1.2 A peak with 10 Ω (below). 1.5 A is sufficient; 6 A is overkill → more EMI, higher cost, larger loop energy. |
| Delay | ~40 ns typ | ~30 ns typ | Both negligible vs 1 µs ADC step and 150 µs pulse. |
| Supply | 4.5–18 V | 4.5–18 V | Both run from VBAT 12 V. Local 100 nF + 10 µF required (already `C5/C22`). |
| Package/pinout | DIP-8: `1 IN, 2 GND, 3 OUT, 4 NC, 5 IN, 6 GND, 7 OUT, 8 VDD` | DIP-8: `1/8 VDD, 2 IN, 3 NC, 4/5 GND, 6/7 OUT` | **Not pin-compatible.** Redesign required (P1-16). |
| Channels | Dual (two independent drivers) | Single (tied outputs) | TC4427 second channel can stay NC, or parallel both for ~3 A / lower impedance if scope shows slow edges. |
| Iran availability | Widely available (DIP-8, Tehran/Esfahan electronics markets, Torob/EShop listings common) | Also widely available | Both meet the "available in Iran" constraint. TC4427 is typically cheaper and smaller loop energy. No prohibitive cost either way. |

**Gate-resistor / layout optimization (for Phase 3, to be proven by scope in Phase 4):**
- IRF740: `Qg≈60 nC, Ciss≈1.0 nF, Rds(on)≈0.4 Ω` (vs IRF840: `Qg≈100 nC, Rds≈0.85 Ω`).
  IRF740 switches ~40 % faster with half the conduction loss — recommended (see §5 Q2).
  Both are common in Iran; IRF740 is the better PI choice for fast turn-off.
- With `Rg=10 Ω`, `VDD=12 V`: `Ipk≈(12−10)/10≈1.2 A <1.5 A` ✓. Charge time `≈Qg/Iavg≈60 nC/0.6 A≈100 ns`.
  Damping: loop `L≈20 nH` (tight layout) + `Ciss≈1 nF` → `2·√(L/C)≈9 Ω`, so `Rg=10 Ω` is near-critical
  damping (minimal ringing). This validates the existing 10 Ω value — **keep 10 Ω as baseline**.
- **Fast turn-off:** PI blanking delay is dominated by gate fall + Miller plateau. Symmetric 10 Ω
  is a compromise. Phase 3 will provide split `Rg`: `Ron=22 Ω` (rise, less EMI) ∥ diode ∥ `Roff=4.7 Ω`
  (fall, fast off), plus **10 kΩ gate-to-source at Q1** (missing today, P1-15). Final values set by
  scope (ringing <10 % overshoot, fall <150 ns) in Phase 4, not by guess.
- **Layout:** TC4427 within 5 mm of Q1 gate, `Rg` at the gate pin, `VDD/GND` caps at driver pins,
  `SW`/`GND` HV loop wide (≥1.5 mm) and short. Target gate loop <15 mm (vs ~40 mm today).

**Verdict:** TC4427 is justified and preferred over TC4420 for this design (sufficient current,
lower EMI/cost, dual-channel option). **Condition:** approve footprint redesign (P1-16) — it is
not a BOM-only swap.

### 4.2 MCP6002 op-amp (mandated) — integration point: `sense tap → level shifter → PA1 (ADC1_IN1)`

**Why MCP6002:** Dual, rail-to-rail I/O, 1.8–6 V (runs from 3.3 V), 1 MHz GBW, 0.6 V/µs slew,
100 µA/amp, DIP-8, widely available in Iran (also MCP6004 quad / TLV9302 as alternates noted in BOM).
No other cheap DIP-8 RRIO dual meets the home-fab + availability constraints as well. The mandate
to use it is reasonable — **but the current 101× topology misuses it** (P1-06). The justification
below is for the *corrected* topology Phase 3 will implement.

**Level-shifting / buffering (primary role — justified):**
- PI decay at the sense tap is bipolar (flyback ringing ±tens of volts, decaying oscillation).
  STM32 ADC accepts only 0–3.3 V. MCP6002 single-supply with `VREF=1.65 V` bias shifts the bipolar
  decay to unipolar: `Vout = VREF + G·(Vin − VREF)`, centered at 1.65 V, swinging ~0.2–3.1 V for
  small decays. This **prevents clipping** (small-signal decays stay in range) and, with BAT85
  clamps + series-R, **protects the ADC** from flyback overvoltage. The second amp as a unity buffer
  isolates the ADC charge bucket (`C16 1 nF`) from the gain stage, preventing sampling kickback.
  This is the correct integration point and matches the existing `U2` placement (gain A + buffer B).
- **Corrected gain:** attenuate first (10:1), then `G=10–20` (not 101). Net sensitivity is set by
  attenuator×gain, but closed-loop BW becomes `1 MHz/15 ≈65 kHz` (vs 10 kHz at 101×) and input
  slew limit rises to ~40 mV/µs — sufficient for the decay's first 20 µs. Phase shift at
  10–50 kHz becomes <15° (vs >60° at 101×), preserving τ-fit accuracy. Exact divider/gain set in
  Phase 3 from measured flyback amplitude (scope), then DSP thresholds re-tuned.

**Peak detector / sample-and-hold (secondary role — explicitly NOT recommended as primary):**
- MCP6002 high-Z input (1 pF) *could* drive a diode+cap peak detector, but PI discrimination
  (ID/FE) needs the **full decay shape** (τ), not just peak amplitude. A peak detector discards
  τ information and degrades gold/iron separation. The current equivalent-time sweep (40 bins ×
  1 µs) already captures the curve without S/H. **Recommendation:** keep MCP6002 as linear level
  shifter + buffer; do **not** add a peak-detector stage. If a future fast-blanking S/H is needed,
  it will be a separate switch+cap stage, not a repurposing of U2.

**Bandwidth / phase-shift justification (the critical caveat):**
- At gain 101, MCP6002 cannot follow the PI decay (P1-06). At gain 10–20 with input attenuation,
  it can. The op-amp does not introduce *fundamental* phase shift beyond its dominant pole;
  with BW ≥65 kHz and decay content ≤50 kHz, group delay is <2.5 µs (2–3 ADC bins) — acceptable
  and calibratable (blanking delay `delay_us` absorbs it). Phase 4 LTspice + scope will prove
  `0–3.3 V` compliance and edge cleanliness before DSP re-tuning. **Do not re-tune DSP thresholds
  until the AFE is fixed** — current thresholds assume the broken gain.

**Decoupling / layout (mandated, currently not guaranteed — P1-33):**
- 100 nF within 3 mm of `VDD` (pin 8) / `VSS` (pin 4), 10 µF bulk nearby, `VREF` 100 nF at divider.
  `+3V3_A` via ferrite from `+3V3` (already `L1`) is correct; add `AGND` star (P1-32).

**Verdict:** MCP6002 is justified as level shifter + ADC buffer. **Condition:** approve gain/attenuator
redesign (P1-06) — the current 101× stage must not be built as-is.

---

## 5. Clarifying questions — answers required before Phase 2 (do not guess)

Please reply with approvals / choices (e.g. "Approve Phase 2 with Q1=TC4427, Q2=IRF740, …"):

- **Q1 — Gate driver:** Approve redesign from TC4420 to **TC4427** (new DIP-8 footprint, single channel
  used, second NC)? Or keep TC4420 and drop the TC4427 mandate? If TC4427, parallel both channels
  or single?
- **Q2 — MOSFET:** Approve switch from **IRF840 → IRF740** (faster, lower loss, both available in Iran)?
  Or keep IRF840 for stock reasons?
- **Q3 — AFE gain:** Approve **attenuator + gain 10–20** redesign (changes sensitivity calibration;
  DSP thresholds will be re-tuned after scope/LTspice)? Or do you have measured flyback amplitude
  data to size the divider differently?
- **Q4 — STM32 clock:** Confirm BlackPill variant: **WeAct F411CE, 25 MHz HSE, 100 MHz SYSCLK**?
  Phase 2 will derive timer PSC from `SystemCoreClock` regardless, but scope verification needs
  the expected clock. Any deviation (e.g. 84 MHz core)?
- **Q5 — PCB fab:** Base Phase 3 on **v17-Lite single-layer** (toner-friendly, jumper vias) or
  **RevB 2-layer** (148 vias, fab-shop)? Board size limit? Max coil current (for HV trace width)?
- **Q6 — ESP32 framework + BLE:** Keep **Arduino + TFT_eSPI** (fastest path, current code) or move to
  **ESP-IDF**? Is **BLE GATT** required in Phase 2, or is Wi-Fi AP + web app sufficient for now
  (BLE in Phase 4/5)?
- **Q7 — Battery range:** **12 V only** or **12–18 V**? (Affects TVS choice P1-34, divider, buck.)
- **Q8 — Angle sensor:** **360° pot** (current `J7`), **encoder**, or **none** (scan without angle)?
  Affects `PA5` allocation and 3D-scan claims.

**Phase 2 preview (not started):** STM32 bare-metal LL/CMSIS + DMA circular (lowest latency; Arduino
core retained only for ESP32) · binary protocol kept (SLIP/CRC) + ACK/retry/version · ESP32 link-task
split · AFE + gate-driver redesign per §4 · IWDG + failsafes. Full plan, file layout, and test matrix
will be presented for approval *after* your Q1–Q8 answers.

---

## 6. Reproduction / verification log

- `git log --oneline --all` → single commit `f0bbfa7` (squashed import, 2026-11-30).
- `make test-v17` (this sandbox) → **FAIL** at `test-v17-fixes` build: `fj_dsp.h:328: 'cosf' was not declared` (P1-24).
- Register checks: `hw.cpp:152` EXTSEL, `fj_dsp.h:84` truncation, `fj_dsp.cpp:319` bin width,
  `hardware.py` U1/U2 pinouts and AFE resistor values — all verified by direct file read (line numbers above).
- No hardware/scope available in this environment; all analog/timing claims marked for Phase 4
  scope + LTspice verification. No PCB was fabricated; no Gerber was regenerated in Phase 1.

---

*End of Phase 1 report. Awaiting approval + Q1–Q8 answers before Phase 2.*
