# FelezJoo PI Firmware Build & Test Makefile
# Targets:
#   make hex       - Build ATmega328P Full 18.5V HEX (requires avr-gcc)
#   make hex-12v   - Build ATmega328P 12V HEX
#   make demo      - Build ATmega328P Demo HEX
#   make diag      - Build ATmega328P Diagnostic HEX
#   make all-hex   - Build all ATmega328P HEX variants and verify flash budget
#   make test      - Build and run host unit tests (requires g++)
#   make clean     - Remove build/ artifacts

FW_VER    ?= v16.19
FW_SRC    ?= firmware/$(FW_VER)/FelezJoo_$(FW_VER).ino
BUILD_DIR ?= build

AVR_CXX     ?= avr-g++
AVR_OBJCOPY ?= avr-objcopy
AVR_SIZE    ?= avr-size
HOST_CXX    ?= g++

MCU         ?= atmega328p
F_CPU       ?= 20000000UL
FLASH_MAX   ?= 32768
RAM_MAX     ?= 2048

AVR_FLAGS := -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -std=gnu++11 -flto -ffunction-sections -fdata-sections \
             -mcall-prologues -mrelax -fshort-enums -fno-inline-small-functions -fno-split-wide-types \
             --param=inline-call-cost=2 -fno-exceptions -fno-rtti -fno-threadsafe-statics \
             -Wall -Wextra -Wno-unused-function -x c++
AVR_LDFLAGS := -mmcu=$(MCU) -Os -flto -mcall-prologues -mrelax -Wl,--gc-sections -Wl,--relax

HOST_FLAGS := -std=gnu++17 -O2 -Wall -Wextra -Werror -Wno-unused-function -fsanitize=address,undefined

.PHONY: all hex hex-12v demo diag all-hex test clean

all: test

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

define build_avr
	@echo "==> Building $(1) from $(FW_SRC)"
	$(AVR_CXX) $(AVR_FLAGS) $(2) $(FW_SRC) $(AVR_LDFLAGS) -o $(BUILD_DIR)/$(1).elf
	$(AVR_OBJCOPY) -O ihex -R .eeprom $(BUILD_DIR)/$(1).elf $(BUILD_DIR)/$(1).hex
	$(AVR_SIZE) -B $(BUILD_DIR)/$(1).elf
	@python3 -c 'import subprocess, sys; \
		out = subprocess.check_output(["$(AVR_SIZE)", "-B", "$(BUILD_DIR)/$(1).elf"], text=True).splitlines()[1].split(); \
		text, data, bss = int(out[0]), int(out[1]), int(out[2]); \
		flash, ram = text + data, data + bss; \
		print(f"Size check [$(1)]: Flash={flash}/$(FLASH_MAX) B ({flash*100.0/$(FLASH_MAX):.1f}%), Static RAM={ram}/$(RAM_MAX) B ({ram*100.0/$(RAM_MAX):.1f}%)"); \
		sys.exit(0 if flash <= $(FLASH_MAX) and ram < $(RAM_MAX) - 256 else 1)'
endef

hex: $(BUILD_DIR)
	$(call build_avr,FelezJoo_$(FW_VER)_Full,)

hex-12v: $(BUILD_DIR)
	$(call build_avr,FelezJoo_$(FW_VER)_12V,-DFELEZJOO_12V)

demo: $(BUILD_DIR)
	$(call build_avr,FelezJoo_$(FW_VER)_Demo,-DPOWER_LIMIT=100)

diag: $(BUILD_DIR)
	$(call build_avr,FelezJoo_$(FW_VER)_Diag,-DDIAG_BUILD)

all-hex: hex hex-12v demo diag

test: $(BUILD_DIR)
	@echo "==> Building and running AVR v16.19 host tests"
	$(HOST_CXX) $(HOST_FLAGS) -Itests/avr_mock tests/test_v16_19.cpp -o $(BUILD_DIR)/test_v16_19 -lm
	./$(BUILD_DIR)/test_v16_19
	@echo "==> Syntax-checking AVR build variants (12V, POWER_LIMIT, DIAG, PI_77x70)"
	$(HOST_CXX) $(HOST_FLAGS) -Itests/avr_mock -DFELEZJOO_12V -fsyntax-only tests/test_v16_19.cpp
	$(HOST_CXX) $(HOST_FLAGS) -Itests/avr_mock -DPOWER_LIMIT=100 -fsyntax-only tests/test_v16_19.cpp
	$(HOST_CXX) $(HOST_FLAGS) -Itests/avr_mock -DDIAG_BUILD -fsyntax-only tests/test_v16_19.cpp
	$(HOST_CXX) $(HOST_FLAGS) -Itests/avr_mock -DBOARD_VARIANT=1 -fsyntax-only tests/test_v16_19.cpp
	@echo "==> Building and running Pico RP2040 host tests"
	$(HOST_CXX) $(HOST_FLAGS) -Itests/pico_mock tests/test_pico.cpp -o $(BUILD_DIR)/test_pico
	./$(BUILD_DIR)/test_pico
	$(HOST_CXX) $(HOST_FLAGS) -Itests/pico_mock -DPOWER_LIMIT=5 tests/test_pico.cpp -o $(BUILD_DIR)/test_pico_pwr
	./$(BUILD_DIR)/test_pico_pwr

clean:
	rm -rf $(BUILD_DIR)
