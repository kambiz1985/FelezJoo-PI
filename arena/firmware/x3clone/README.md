# x3clone — behavioural clone of the FelezJoo PI x3 3.35 FULL firmware

| file | what |
|---|---|
| `x3clone.ino` | the clone, AVR C++ for ATmega328P @ 20 MHz |
| `build.sh` | builds `build/x3clone.{elf,hex,bin,lst,sym}` |
| `build/x3clone.hex` | flashable image |
| `ARCHITECTURE.md` | programme map, main loop, acquisition, decision stage, SRAM map |
| `PINMAP.md` | MCU pin -> net -> component, cross-checked against the listing |
| `EEPROM_MAP.md` | EEPROM word/byte map with the real FULL defaults |
| `MENU_SPEC.md` | boot frames, 13 menu rows, value steps, key actions |
| `SCOPE_NOTES.md` | waveform evidence (and the fact that no scope capture exists) |
| `CLONE_REPORT.pdf` | acceptance tables vs the original image, deviations, checklist |
| `HARDWARE_AB_CHECKLIST.txt` | 4-line bench check |
| `make_report.py` | regenerates the PDF from `sim/acceptance.json` |
| `sim/` | avr8js differential harness (`compare.js`, `acceptance.js`, probes) |

## Build

```sh
./build.sh          # needs avr-gcc / avr-libc
```

## Verify against the original image

```sh
cd sim
node compare.js boot     # boot + search frames, original vs clone
node compare.js menu     # 13-row menu walk, original vs clone
node compare.js sens     # sensitivity screen
node sweep.js orig       # stimulus sweep, original
node sweep.js clone      # stimulus sweep, clone
node acceptance.js       # full acceptance run -> acceptance.json
python3 ../make_report.py
```

`sim/felezsim.js` and `sim/symbols_x3.json` are the read-only harness and symbol
map from `firmware/x3fix/sim/`; `sim/symbols_clone.json` is generated for the
clone image (programme size, SRAM size, `.data` load address).

## Not reconstructed

* the float32 coefficients of the ID / NON-FE stage (see `CLONE_REPORT.pdf` §9),
* the loop behind the 5.25 s pause before the auto-delay screen,
* any absolute analog waveform (no oscilloscope capture exists in the repository).
