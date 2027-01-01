# Changelog

## [v16.20] - 2026-12-04
### Added
- **پنجرهٔ بالانس کویل (Coil-Lift Window)** در `firmware/v16.19-Opt/`: پلهٔ تخت/یکنواخت
  کویل با شرط `|s_lp[0] - s_lp[3]| * 5 <= |s_lp[0]|` (اختلاف ≤ ۲۰٪، `l0 > 8`) شناسایی
  می‌شود تا فلزات بزرگ و کند (مثل نقره τ=80µs و شمش طلا τ=100µs با افت ≥ ۳۵٪) کور
  نشوند؛ در طول حرکت `detect_run` هدف اعلام نمی‌کند و پس از پایان حرکت، پنجره با نشستن
  سیگنال بسته می‌شود (`LIFT_SETTLE_FR=12` فریم، سقف `LIFT_MAX_FR=80` فریم، شمارنده‌های `uint8_t`).
- **جذب صرفاً مؤلفهٔ مشترک + قفل سریع LMS**: داخل پنجرهٔ بالانس فقط مؤلفهٔ مشترک هم‌علامت
  تپ‌ها جذب `s_base` می‌شود و LMS در `GB_TRACK_FR=12` فریم اول (~240..400ms) با گام ۸ برابر
  قفل سریع می‌شود (`target_to_ground_ratio`: از `0.509` در پایه و `1.667` در v16.19P به `9.000`).
- **ابزارها و هارنس شبیه‌ساز** (از `arena/4f66c7db`):
  - `tools/sim_v16_19.js`: بارگذاری کامل تصویر HEX با گزارش `flashOverflowB`، مقداردهی اولیهٔ
    `.data` از LMA واقعی ELF، اصلاح منطق نوشتن EEPROM در avr8js (overwrite به‌جای AND)،
    و تشخیص ریستارت میانی (`pc === 0`).
  - `tools/gen_symbols.py`: استخراج `data_section` از `avr-objdump -h` و صدور نمادهای
    `s_lift_hold` / `s_lift_fr` / `s_lift_mv` / `s_gb_fr`.
  - `tools/sim_lift.js` و `docs/FelezJoo_v16.20_GroundBalance_Report_FA.md` (تحلیل ریشه‌ای `GND_GUARD`).
- **تست‌های هاست `tests/test_v16_19_opt.cpp`**: پوشش کامل بلند کردن یکنواخت کویل، فلز بزرگ/کند
  (τ=100µs)، تفکیک آهن در `iron_reject=5/14/30`، آستانهٔ ویسکوزیته `IRON_VISC_MIN=35` و رگرسیون
  پاک‌شدن `s_lift_mv` و جمع‌شدن سریع `s_nf` در مرحلهٔ settle (**فول 57/57**، **دمو 262/262**).
- **بازتولید فایل‌های دائمی AVR v16.20** در `firmware/v16.19-Opt/`: `FelezJoo_v16.19P_Full.hex/.elf`
  (32732/32768 B، 99.9%)، `FelezJoo_v16.19P_Demo100.hex/.elf` (31154/32768 B، 95.1%)، `.eep`،
  `size_summary.json`، `sim_results.json` و `symbols_*.json` (همگی با `avr-g++ 14.3.0`).

### Fixed
- **سنس کاذب پس از بلند کردن کویل** (v16.19P) و **کوری روی فلزات بزرگ/کند** (اصلاح PR #39).
- **باگ پنهان `s_lift_mv` در مرحلهٔ settle** (`f68ebe7d`): `s_lift_mv` پیش‌تر تا بسته شدن کامل
  پنجره `1` می‌ماند و جمع‌شدن سریع `s_nf` در `nf_learn` اجرا نمی‌شد؛ اکنون به‌محض پایان حرکت
  صفر می‌شود.
- **حفظ غیرآهن خالص در حداکثر `iron_reject=30`** (`f68ebe7d`): تغییر `IRON_GATE_STEP` از 8 به 5
  تا حداقل `iron_gate` روی `110` بماند (`fe=100` همیشه `CLS_NONFE`).
- **باگ UBSan شیفت چپ عدد منفی** در `ground_track` (`(int32_t)c * 4096L`) و **سرریز فلش AVR**.
- **`MainsDetector`** (v17 core): بازنویسی با همبستگی نشت‌دار I/Q (Goertzel) برای کارکرد Auto Notch.
- **`classify()`** (v17 core): خاموش بودن کامل فیلتر آهن هنگام `iron_reject = 0`.
- **`test_v17_1_fixes.cpp`**: هم‌ترازی `HwGatingMirror` با منطق واقعی `hw.cpp`.
- **CI `firmware-ci.yml`**: پاک‌سازی پیش از `make sim-opt` تا تساوی mtime در checkout باعث
  نادیده‌گرفتن بازساخت `.elf`/`.hex` نشود؛ بررسی نحوی `sim_v16_19.js` / `sim_lift.js` / `gen_symbols.py`
  و امکان اختیاری `commit_artifacts` در `workflow_dispatch`.

### Changed
- **جداول سرعت پاسخ سریع‌تر**: `k_speed_lp` و `k_speed_stable` (`4a63dc46`).
- **تفکیک آهن تیزتر**: `IRON_GATE_TOP` (350→260)، `IRON_GATE_STEP` (10→5؛ پیش‌فرض `n=14` ⇒ 190،
  حداقل `n=30` ⇒ 110) و `IRON_VISC_MIN` (45→35).
- **آستانهٔ CFAR عمیق‌تر**: `base` (3→2) و ضریب نویز `nthr` (11→10) در `thr_of_nf`؛ حداقل دامنهٔ
  قابل تشخیص در `avr8js` از `7` به `6` رسید (مبادلهٔ طبیعی: در نویز یکنواخت مصنوعی 0..6 با `Sens=13`،
  نرخ آلارم کاذب `34/1000` است — روی زمین پرنویز کاهش `Sens` یا برگرداندن `base=3` آن را صفر می‌کند).
- `FW_VERSION_STR` → `"v16.20"`، `EEPROM_VERSION` → 34 (سازگار با 31..33، تنظیمات حفظ می‌شود).

## [v17.2] - 2026-11-30
### Added
- **STM32F411CEU6 DMA2 Circular Capture**: Replaced 1 MHz `ADC_IRQn` with `DMA2_Stream0` Channel 0 circular buffer (`hw.cpp`), lock-free double-buffered `FjFrame`, and `IWDG` 1 s hardware watchdog.
- **ESP32-C6 FreeRTOS Link Task**: Dedicated `link_task` for 921600 bps UART SLIP decoding (`FelezJoo_ESP32C6_LCD.ino`).
- **Host Unit Tests**: `firmware/v17.0/tests/test_phase2.cpp` verifying 32-bit `PulseFrame::sum`, `1.0 us` ET `fitTau()`, normalized NLMS `GroundBalance`, and `ScanMap` voting.
- **v17-Lite Single-Layer PCB Updates**: Added `D7` (`1N5819`) fast turn-off diode and `R20` (`10K`) gate-to-source pulldown on `IRF840`; regenerated Gerbers, KiCad PCB, toner-transfer SVG, netlist, and BOM (`pcb/v17-lite/`).
- **LTspice Simulation Netlist**: `hardware/sim/FelezJoo_v17_2_AFE_TX.cir` for TX gate-driver (`TC4420` + `IRF840`) and 11x `MCP6002` AFE verification.
- **Documentation**: `docs/Phase1_Bug_Report_and_Technical_Justification.md`, `docs/FelezJoo_v17_2_Phase2_Report_and_Build_Guide_FA.pdf`, `BUGFIX_REPORT.md`, and `CHANGELOG.md`.

### Fixed
- `ADC_CR2_EXTSEL` corrected from `8` (`TIM4_TRGO`) to `6` (`TIM3_TRGO`), and TIM3 prescaler computed dynamically from `SystemCoreClock`.
- `PulseFrame::sum` widened from `uint16_t` to `uint32_t`.
- `DecayEstimator::fitTau()` updated from `1.6 us` to `c.bin_width_us` (`1.0 us`).
- `MCP6002` first-stage gain reduced from 101x (`R5=1K`) to 11x (`R5=10K`, `R6=100K`).
- Input clamping added to STM32 `MSG_SETTINGS` and ESP32 `handle_settings()`.
