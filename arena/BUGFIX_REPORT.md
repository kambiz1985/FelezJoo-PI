# FelezJoo PI v17.2 — Bugfix Report

This document summarizes the critical and high-severity bugs resolved across Phases 1–3 of the STM32F411CEU6 + ESP32-C6 dual-MCU upgrade. Full audit details (P1-01..P1-38) are in `docs/Phase1_Bug_Report_and_Technical_Justification.md`, and the Persian build/implementation guide is in `docs/FelezJoo_v17_2_Phase2_Report_and_Build_Guide_FA.pdf`.

| ID | File | Severity | Issue | Fix Applied |
| :--- | :--- | :--- | :--- | :--- |
| P1-01 | `firmware/v17.0/stm32_blackpill/hw.cpp` | Critical | `ADC_CR2_EXTSEL = 8` selected `TIM4_TRGO` (unclocked); TIM3 PSC hardcoded for 84 MHz | Fixed `EXTSEL = 6` (`TIM3_TRGO`), computed TIM3 clock dynamically from `SystemCoreClock` / `RCC->CFGR` |
| P1-02 | `firmware/v17.0/common/fj_dsp.h` | Critical | `PulseFrame::sum` was `uint16_t` (overflows at `44 * 4095 = 180180`) | Widened `PulseFrame::sum` to `uint32_t` |
| P1-03 | `firmware/v17.0/common/fj_dsp.cpp` | Critical | `DecayEstimator::fitTau(1.6f, ...)` used legacy AVR 1.6 us bin width instead of 1.0 us | Added `Config::bin_width_us = 1.0f` and passed `c.bin_width_us` |
| P1-04 | `FelezJoo_Blackpill.ino`, `FelezJoo_ESP32C6_LCD.ino` | Critical | Unclamped `uint8_t` casts on `MSG_SETTINGS` / web `toInt()` (negative wraps to 255) | Added explicit range clamping on both STM32 and ESP32 |
| P1-05 | `firmware/v17.0/stm32_blackpill/hw.cpp` | Critical | Blocking `fj_read_aux()` JEOC poll with no timeout & no watchdog | Added bounded timeout in `fj_read_aux()` and 1 s `IWDG` watchdog |
| P1-06 | `pcb/v17-lite/generate_v17_lite_pcb.py` | Critical | `MCP6002` gain 101x (`R5=1K, R6=100K`) clipped & slew-limited flyback (~10 kHz BW) | Changed `R5=10K` (gain = 11x, ~91 kHz BW) |
| P1-07 | `firmware/v17.0/stm32_blackpill/hw.cpp` | High | 1 MHz `ADC_IRQn` per-sample interrupt + `__disable_irq()` frame copy | Replaced with circular `DMA2_Stream0` + lock-free double-buffered `FjFrame` |
| P1-10 | `firmware/v17.0/common/fj_dsp.cpp` | High | `Config::frame_rate_hz` never updated from `pps`; notch filters stuck at 200 Hz | Updated `frame_rate_hz` on `MSG_SETTINGS` and recomputed notch biquads |
| P1-11 | `firmware/v17.0/common/fj_dsp.cpp` | High | Unnormalized NLMS `GroundBalance` (`1 + ref^2 ~ 4e9` froze adaptation) | Normalized inputs by `0.001f` before `GroundBalance::update()` |
| P1-24 | `firmware/v17.0/common/fj_dsp.h` | Medium | Missing `<cmath>` broke host `g++` builds | Added `#include <cmath>` |
| P1-28 | `firmware/v17.0/common/fj_dsp.cpp` | Medium | `ScanMap::add()` class voting was non-functional | Implemented Boyer-Moore confidence-weighted voting |
| P1-30 | `pcb/v17-lite/generate_v17_lite_pcb.py` | High | No gate pulldown or fast turn-off diode on `IRF840` | Added `R20 (10K)` gate-source pulldown and `D7 (1N5819)` fast turn-off diode |
| P1-35 | `firmware/v17.0/esp32c6_lcd/FelezJoo_ESP32C6_LCD.ino` | High | Single-threaded `loop()` starved 921600 bps UART RX during Wi-Fi/LCD draws | Moved UART RX decoding to dedicated FreeRTOS `link_task` |
