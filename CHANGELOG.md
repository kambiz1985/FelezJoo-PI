# Changelog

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
