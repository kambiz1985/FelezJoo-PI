# FelezJoo PI Firmware Build & Test Makefile
# Targets:
#   make hex           - Build optimized ATmega328P Full v16.19P HEX (requires avr-gcc)
#   make hex-12v       - Build optimized ATmega328P 12V HEX
#   make demo          - Build optimized ATmega328P Demo100 HEX
#   make diag          - Build optimized ATmega328P Diagnostic HEX
#   make all-hex       - Build all HEX variants and verify the 32KB flash budget
#   make test          - Run baseline + optimized + Pico host unit tests (requires g++)
#   make test-opt      - Run only v16.19P Full/Demo100 host tests
#   make test-v17      - Run v17 core + v17.1 regression host tests
#   make test-v17-fixes - Run only the v17.1 hidden-bug regression suite
#   make opt-artifacts - Regenerate persistent v16.19P HEX/ELF/.eep/symbol/size files
#   make v16.20-artifacts - Regenerate persistent v16.20 HEX/ELF/.eep/symbol/size files
#   make sim-opt       - Run avr8js instruction-level simulation and performance comparison
#   make clean         - Remove build/ artifacts
#
# To build the untouched original v16.19 instead:
#   make hex FW_VER=v16.19 FW_SRC=firmware/v16.19/FelezJoo_v16.19.ino

FW_VER    ?= v16.19P
FW_SRC    ?= firmware/v16.19-Opt/FelezJoo_v16.19_Opt.ino
BASE_SRC  ?= firmware/v16.19/FelezJoo_v16.19.ino
OPT_DIR   ?= firmware/v16.19-Opt
V1620_DIR ?= firmware/v16.20
V1620_SRC ?= $(V1620_DIR)/FelezJoo_v16.20.ino
BUILD_DIR ?= build

AVR_CXX     ?= avr-g++
AVR_OBJCOPY ?= avr-objcopy
AVR_OBJDUMP ?= avr-objdump
AVR_SIZE    ?= avr-size
AVR_NM      ?= avr-nm
HOST_CXX    ?= g++

MCU         ?= atmega328p
F_CPU       ?= 20000000UL
FLASH_MAX   ?= 32768
RAM_MAX     ?= 2048

AVR_FLAGS := -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -std=gnu++11 -flto -ffunction-sections -fdata-sections \
             -mcall-prologues -mrelax -fshort-enums -fno-inline-small-functions -fno-split-wide-types \
             -fno-exceptions -fno-rtti -fno-threadsafe-statics -Wall -Wextra -Wno-unused-function -x c++
AVR_LDFLAGS := -mmcu=$(MCU) -Os -flto -mcall-prologues -mrelax -Wl,--gc-sections -Wl,--relax

HOST_FLAGS := -std=gnu++17 -O2 -Wall -Wextra -Werror -Wno-unused-function -fsanitize=address,undefined
OPT_TEST_FLAGS  := -DFJ_HOST_TEST -Itests/avr_mock
DEMO_TEST_FLAGS := -DFJ_HOST_TEST -DPOWER_LIMIT=100 -DDEMO_MIN_UI=1 -Itests/avr_mock
DEMO_FLAGS      ?= -DPOWER_LIMIT=100 -DDBG_SCREEN=0 -DDEMO_MIN_UI=1

OPT_FULL_ELF := $(OPT_DIR)/FelezJoo_v16.19P_Full.elf
OPT_FULL_HEX := $(OPT_DIR)/FelezJoo_v16.19P_Full.hex
OPT_DEMO_ELF := $(OPT_DIR)/FelezJoo_v16.19P_Demo100.elf
OPT_DEMO_HEX := $(OPT_DIR)/FelezJoo_v16.19P_Demo100.hex
OPT_DEMO_EEP := $(OPT_DIR)/FelezJoo_v16.19P_Demo100.eep
BASE_ELF     := $(OPT_DIR)/baseline_v16.19_Full.elf
BASE_HEX     := $(OPT_DIR)/baseline_v16.19_Full.hex

V1620_FULL_ELF := $(V1620_DIR)/FelezJoo_v16.20_Full.elf
V1620_FULL_HEX := $(V1620_DIR)/FelezJoo_v16.20_Full.hex
V1620_DEMO_ELF := $(V1620_DIR)/FelezJoo_v16.20_Demo100.elf
V1620_DEMO_HEX := $(V1620_DIR)/FelezJoo_v16.20_Demo100.hex
V1620_DEMO_EEP := $(V1620_DIR)/FelezJoo_v16.20_Demo100.eep

.PHONY: all hex hex-12v demo diag all-hex test test-opt test-v17 test-v17-fixes pcb-v17 pcb-v17-lite web-v17 \
        opt-artifacts opt-full opt-demo opt-baseline v16.20-artifacts v16.20-full v16.20-demo sim-opt clean

all: test test-v17

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

define check_elf_size
	@python3 -c 'import subprocess, sys, os; p = "$(1)"; \
		out = subprocess.check_output(["$(AVR_SIZE)", "-B", p], text=True).splitlines()[1].split(); \
		text, data, bss = int(out[0]), int(out[1]), int(out[2]); \
		flash, ram = text + data, data + bss; \
		name = os.path.basename(p); \
		print(f"Size check [{name}]: Flash={flash}/$(FLASH_MAX) B ({flash*100.0/$(FLASH_MAX):.1f}%), Static RAM={ram}/$(RAM_MAX) B ({ram*100.0/$(RAM_MAX):.1f}%)"); \
		sys.exit(0 if flash <= $(FLASH_MAX) and ram < $(RAM_MAX) - 256 else 1)'
endef

define build_avr
	@echo "==> Building $(1) from $(FW_SRC)"
	$(AVR_CXX) $(AVR_FLAGS) $(2) $(FW_SRC) $(AVR_LDFLAGS) -o $(BUILD_DIR)/$(1).elf
	$(AVR_OBJCOPY) -O ihex -R .eeprom $(BUILD_DIR)/$(1).elf $(BUILD_DIR)/$(1).hex
	$(AVR_SIZE) -B $(BUILD_DIR)/$(1).elf
	$(call check_elf_size,$(BUILD_DIR)/$(1).elf)
endef

define run_opt_tests
	@echo "==> Building and running FelezJoo v16.19P Full host tests"
	$(HOST_CXX) $(HOST_FLAGS) $(OPT_TEST_FLAGS) tests/test_v16_19_opt.cpp -o $(BUILD_DIR)/test_v16_19_opt_full -lm
	./$(BUILD_DIR)/test_v16_19_opt_full
	@echo "==> Building and running FelezJoo v16.19P Demo100 host tests"
	$(HOST_CXX) $(HOST_FLAGS) $(DEMO_TEST_FLAGS) tests/test_v16_19_opt.cpp -o $(BUILD_DIR)/test_v16_19_opt_demo -lm
	./$(BUILD_DIR)/test_v16_19_opt_demo
	@echo "==> Syntax-checking v16.19P build variants (12V, DIAG, PI_77x70)"
	$(HOST_CXX) $(HOST_FLAGS) $(OPT_TEST_FLAGS) -DFELEZJOO_12V -fsyntax-only tests/test_v16_19_opt.cpp
	$(HOST_CXX) $(HOST_FLAGS) $(OPT_TEST_FLAGS) -DDIAG_BUILD -fsyntax-only tests/test_v16_19_opt.cpp
	$(HOST_CXX) $(HOST_FLAGS) $(OPT_TEST_FLAGS) -DBOARD_VARIANT=2 -fsyntax-only tests/test_v16_19_opt.cpp
endef

hex: $(BUILD_DIR)
	$(call build_avr,FelezJoo_$(FW_VER)_Full,)

hex-12v: $(BUILD_DIR)
	$(call build_avr,FelezJoo_$(FW_VER)_12V,-DFELEZJOO_12V)

demo: $(BUILD_DIR)
	$(call build_avr,FelezJoo_$(FW_VER)_Demo100,$(DEMO_FLAGS))

diag: $(BUILD_DIR)
	$(call build_avr,FelezJoo_$(FW_VER)_Diag,-DDIAG_BUILD)

all-hex: hex hex-12v demo diag

test: $(BUILD_DIR)
	@echo "==> Building and running original AVR v16.19 host tests"
	$(HOST_CXX) $(HOST_FLAGS) -Itests/avr_mock tests/test_v16_19.cpp -o $(BUILD_DIR)/test_v16_19 -lm
	./$(BUILD_DIR)/test_v16_19
	@echo "==> Syntax-checking original AVR build variants (12V, POWER_LIMIT, DIAG, PI_77x70)"
	$(HOST_CXX) $(HOST_FLAGS) -Itests/avr_mock -DFELEZJOO_12V -fsyntax-only tests/test_v16_19.cpp
	$(HOST_CXX) $(HOST_FLAGS) -Itests/avr_mock -DPOWER_LIMIT=100 -DDBG_SCREEN=0 -fsyntax-only tests/test_v16_19.cpp
	$(HOST_CXX) $(HOST_FLAGS) -Itests/avr_mock -DDIAG_BUILD -fsyntax-only tests/test_v16_19.cpp
	$(HOST_CXX) $(HOST_FLAGS) -Itests/avr_mock -DBOARD_VARIANT=1 -fsyntax-only tests/test_v16_19.cpp
	$(run_opt_tests)
	@echo "==> Building and running Pico RP2040 host tests"
	$(HOST_CXX) $(HOST_FLAGS) -Itests/pico_mock tests/test_pico.cpp -o $(BUILD_DIR)/test_pico
	./$(BUILD_DIR)/test_pico
	$(HOST_CXX) $(HOST_FLAGS) -Itests/pico_mock -DPOWER_LIMIT=5 tests/test_pico.cpp -o $(BUILD_DIR)/test_pico_pwr
	./$(BUILD_DIR)/test_pico_pwr

test-opt: $(BUILD_DIR)
	$(run_opt_tests)

# Persistent optimized artifacts (used by the simulator and by programming tools)
$(OPT_FULL_ELF): $(FW_SRC)
	$(AVR_CXX) $(AVR_FLAGS) $(FW_SRC) $(AVR_LDFLAGS) -o $@
$(OPT_FULL_HEX): $(OPT_FULL_ELF)
	$(AVR_OBJCOPY) -O ihex -R .eeprom $< $@

$(OPT_DEMO_ELF): $(FW_SRC)
	$(AVR_CXX) $(AVR_FLAGS) $(DEMO_FLAGS) $(FW_SRC) $(AVR_LDFLAGS) -o $@
$(OPT_DEMO_HEX): $(OPT_DEMO_ELF)
	$(AVR_OBJCOPY) -O ihex -R .eeprom $< $@
$(OPT_DEMO_EEP): tools/gen_demo_eep.py
	python3 $< $@

$(BASE_ELF): $(BASE_SRC)
	$(AVR_CXX) $(AVR_FLAGS) $(BASE_SRC) $(AVR_LDFLAGS) -o $@
$(BASE_HEX): $(BASE_ELF)
	$(AVR_OBJCOPY) -O ihex -R .eeprom $< $@

$(OPT_DIR)/symbols_baseline.json: $(BASE_ELF) tools/gen_symbols.py
	AVR_NM=$(AVR_NM) AVR_OBJDUMP=$(AVR_OBJDUMP) python3 tools/gen_symbols.py $< baseline $@
$(OPT_DIR)/symbols_Full.json: $(OPT_FULL_ELF) tools/gen_symbols.py
	AVR_NM=$(AVR_NM) AVR_OBJDUMP=$(AVR_OBJDUMP) python3 tools/gen_symbols.py $< opt $@
$(OPT_DIR)/symbols_Demo100.json: $(OPT_DEMO_ELF) tools/gen_symbols.py
	AVR_NM=$(AVR_NM) AVR_OBJDUMP=$(AVR_OBJDUMP) python3 tools/gen_symbols.py $< opt $@
$(OPT_DIR)/size_summary.json: $(BASE_ELF) $(OPT_FULL_ELF) $(OPT_DEMO_ELF) $(BASE_HEX) $(OPT_FULL_HEX) $(OPT_DEMO_HEX) tools/gen_size_summary.py
	AVR_SIZE=$(AVR_SIZE) python3 tools/gen_size_summary.py \
		baseline_v16.19:$(BASE_ELF):$(BASE_HEX) \
		v16.19P_Full:$(OPT_FULL_ELF):$(OPT_FULL_HEX) \
		v16.19P_Demo100:$(OPT_DEMO_ELF):$(OPT_DEMO_HEX) $@

opt-full: $(OPT_FULL_HEX)
opt-demo: $(OPT_DEMO_HEX) $(OPT_DEMO_EEP)
opt-baseline: $(BASE_HEX)

opt-artifacts: $(OPT_FULL_HEX) $(OPT_DEMO_HEX) $(OPT_DEMO_EEP) $(BASE_HEX) \
               $(OPT_DIR)/symbols_baseline.json $(OPT_DIR)/symbols_Full.json \
               $(OPT_DIR)/symbols_Demo100.json $(OPT_DIR)/size_summary.json
	$(AVR_SIZE) -B $(BASE_ELF) $(OPT_FULL_ELF) $(OPT_DEMO_ELF)
	$(call check_elf_size,$(OPT_FULL_ELF))
	$(call check_elf_size,$(OPT_DEMO_ELF))
	@echo "==> Persistent v16.19P artifacts are up to date in $(OPT_DIR)"

# Persistent v16.20 artifacts (standalone firmware/v16.20 source -> HEX for ATmega328P)
$(V1620_FULL_ELF): $(V1620_SRC)
	$(AVR_CXX) $(AVR_FLAGS) $(V1620_SRC) $(AVR_LDFLAGS) -o $@
$(V1620_FULL_HEX): $(V1620_FULL_ELF)
	$(AVR_OBJCOPY) -O ihex -R .eeprom $< $@

$(V1620_DEMO_ELF): $(V1620_SRC)
	$(AVR_CXX) $(AVR_FLAGS) $(DEMO_FLAGS) $(V1620_SRC) $(AVR_LDFLAGS) -o $@
$(V1620_DEMO_HEX): $(V1620_DEMO_ELF)
	$(AVR_OBJCOPY) -O ihex -R .eeprom $< $@
$(V1620_DEMO_EEP): tools/gen_demo_eep.py
	python3 $< $@

$(V1620_DIR)/symbols_v16_20.json: $(V1620_FULL_ELF) tools/gen_symbols.py
	AVR_NM=$(AVR_NM) AVR_OBJDUMP=$(AVR_OBJDUMP) python3 tools/gen_symbols.py $< opt $@
$(V1620_DIR)/symbols_v16_20_Demo100.json: $(V1620_DEMO_ELF) tools/gen_symbols.py
	AVR_NM=$(AVR_NM) AVR_OBJDUMP=$(AVR_OBJDUMP) python3 tools/gen_symbols.py $< opt $@
$(V1620_DIR)/size_summary.json: $(V1620_FULL_ELF) $(V1620_DEMO_ELF) $(V1620_FULL_HEX) $(V1620_DEMO_HEX) tools/gen_size_summary.py
	AVR_SIZE=$(AVR_SIZE) python3 tools/gen_size_summary.py \
		v16.20_Full:$(V1620_FULL_ELF):$(V1620_FULL_HEX) \
		v16.20_Demo100:$(V1620_DEMO_ELF):$(V1620_DEMO_HEX) $@

v16.20-full: $(V1620_FULL_HEX)
v16.20-demo: $(V1620_DEMO_HEX) $(V1620_DEMO_EEP)

v16.20-artifacts: $(V1620_FULL_HEX) $(V1620_DEMO_HEX) $(V1620_DEMO_EEP) \
                  $(V1620_DIR)/symbols_v16_20.json $(V1620_DIR)/symbols_v16_20_Demo100.json \
                  $(V1620_DIR)/size_summary.json
	$(AVR_SIZE) -B $(V1620_FULL_ELF) $(V1620_DEMO_ELF)
	$(call check_elf_size,$(V1620_FULL_ELF))
	$(call check_elf_size,$(V1620_DEMO_ELF))
	@echo "==> Persistent v16.20 artifacts are up to date in $(V1620_DIR)"

sim-opt: opt-artifacts
	@echo "==> Running avr8js instruction-level simulation"
	node tools/sim_v16_19_opt.js

# v17 (BlackPill + ESP32-C6) — portable core host tests and PCB generator
V17_DIR := firmware/v17.0
V17_COMMON := $(V17_DIR)/common

test-v17: $(BUILD_DIR) test-v17-fixes
	@echo "==> Building and running v17 protocol/DSP/scan/HUD/audio host tests"
	$(HOST_CXX) -std=gnu++17 -O2 -Wall -Wextra -Werror -DFJAUDIO_HOST_TEST -I$(V17_COMMON) \
		$(V17_DIR)/tests/test_v17.cpp $(V17_COMMON)/fj_protocol.cpp \
		$(V17_COMMON)/fj_dsp.cpp $(V17_COMMON)/fj_hud.cpp \
		$(V17_COMMON)/fj_hud_land.cpp $(V17_COMMON)/fj_hud_compact.cpp \
		$(V17_COMMON)/fj_audio.cpp -lm -o $(BUILD_DIR)/test_v17
	./$(BUILD_DIR)/test_v17
	@echo "==> Syntax-checking v17 web app JavaScript (node required)"
	@if command -v node >/dev/null 2>&1; then \
		python3 -c 'from pathlib import Path; s=Path("$(V17_DIR)/app/index.html").read_text(); Path("$(BUILD_DIR)/v17_app.js").write_text(s.split("<script>")[1].split("</script>")[0])'; \
		node --check $(BUILD_DIR)/v17_app.js && echo "JavaScript syntax OK"; \
		node $(V17_DIR)/tools/smoke_ui.js; \
	else echo "node not found - skipped"; fi

# v17.1 hidden-bug regression suite (docs/FelezJoo_v17_1_Bugs_FA.md)
test-v17-fixes: $(BUILD_DIR)
	@echo "==> Building and running v17.1 hidden-bug regression tests"
	$(HOST_CXX) -std=gnu++17 -O2 -Wall -Wextra -Werror -I$(V17_COMMON) \
		$(V17_DIR)/tests/test_v17_1_fixes.cpp $(V17_COMMON)/fj_dsp.cpp \
		$(V17_COMMON)/fj_protocol.cpp -lm -o $(BUILD_DIR)/test_v17_1_fixes
	./$(BUILD_DIR)/test_v17_1_fixes

pcb-v17:
	@echo "==> Regenerating v17 PCB (KiCad + Gerber + drill + drawings)"
	python3 pcb/v17/generate_pcb.py

pcb-v17-lite:
	@echo "==> Regenerating the v17-Lite single-layer home-print PCB"
	python3 pcb/v17-lite/generate_v17_lite_pcb.py

web-v17:
	@echo "==> Regenerating ESP32 web_app.h from app/index.html"
	python3 $(V17_DIR)/tools/gen_webheader.py

clean:
	rm -rf $(BUILD_DIR)
