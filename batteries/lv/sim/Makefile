# The BMS simulator build. Run it in the armel container: ./run.sh make [VERSION=3020|3022] build
#
#   build   compiles the firmware units, writes the RAM layout, links build/<version>/bmssim and
#           checks that every RAM name sits at its comment address in it
#   probe   checks that the container can map memory at the firmware's fixed addresses
#   check   runs the tests, builds both versions and checks that the firmware sources are unchanged

VERSION ?= 3020
SRC := ../bms-$(VERSION)/src
BUILD := build/$(VERSION)
STDPERIPH35 ?= /opt/stdperiph35

SHELL := /bin/bash
.SHELLFLAGS := -o pipefail -c
CC := gcc
PYTHON := python3

# The firmware flags. armcc's char is unsigned and its arithmetic wraps; the soft-float calling
# convention lets a float travel where another file declares a uint.
FW_CFLAGS := -O1 -funsigned-char -fwrapv -fno-strict-aliasing -fno-builtin -march=armv5te \
	-mfloat-abi=soft -DSTM32F10X_CL
# One section per global, so the layout can place each defined RAM global at its address.
FW_CFLAGS += -fdata-sections -fno-common -fno-pie
# The prototypes disagree between files, a few calls have no prototype and firmware_main is a
# uint alias of int main, as armcc allowed.
FW_CFLAGS += -Wno-discarded-qualifiers -Wno-int-conversion -Wno-implicit-function-declaration \
	-Wno-attribute-alias
# ST's headers, as the opts comments name them. ST's .c files are not built.
FW_CPPFLAGS := -include include/armcc_compat.h \
	-I$(STDPERIPH35)/Libraries/STM32F10x_StdPeriph_Driver/inc \
	-I$(STDPERIPH35)/Libraries/CMSIS/CM3/CoreSupport \
	-I$(STDPERIPH35)/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x \
	-I$(STDPERIPH35)/Project/STM32F10x_StdPeriph_Template
# armcc's "typedef __packed struct" becomes GCC's "typedef struct __attribute__((packed))"
# (include/armcc_compat.h says why this is not a macro).
PACKED_REWRITE := sed -E 's/__packed[[:space:]]+(struct|union)/\1 __attribute__((packed))/g'

# Until the host glue exists the link only reports what is missing (build/<version>/unresolved.txt).
UNRESOLVED := -Wl,--unresolved-symbols=report-all -Wl,--warn-unresolved-symbols

FW_DIRS := app board rtos cmsis data util
FW_SOURCES := $(sort $(filter-out $(SRC)/board/usb/% $(SRC)/app/usb/%, \
	$(shell find $(addprefix $(SRC)/,$(FW_DIRS)) -name '*.c')))
FW_OBJECTS := $(patsubst $(SRC)/%.c,$(BUILD)/fw/%.o,$(FW_SOURCES))

.PHONY: build check probe test-python clean
.DELETE_ON_ERROR:

build: $(BUILD)/bmssim

$(BUILD)/fw/%.o: $(SRC)/%.c include/armcc_compat.h
	@mkdir -p $(@D)
	$(CC) $(FW_CFLAGS) $(FW_CPPFLAGS) -MMD -MT $@ -MF $(@:.o=.d) -E $< | $(PACKED_REWRITE) > $(@:.o=.i)
	$(CC) $(FW_CFLAGS) -c $(@:.o=.i) -o $@

$(BUILD)/layout.ld $(BUILD)/code_addresses.tsv $(BUILD)/misaligned.tsv &: tools/gen_layout.py $(FW_OBJECTS)
	$(PYTHON) tools/gen_layout.py $(SRC) $(BUILD) $(FW_OBJECTS)

$(BUILD)/bmssim: $(FW_OBJECTS) $(BUILD)/layout.ld
	$(CC) -no-pie -o $@ $(FW_OBJECTS) -Wl,-T,$(BUILD)/layout.ld $(UNRESOLVED) 2> $(BUILD)/link.log \
		|| { cat $(BUILD)/link.log; exit 1; }
	sed -n "s/.*undefined reference to \`\(.*\)'/\1/p" $(BUILD)/link.log | sort -u > $(BUILD)/unresolved.txt
	@echo "$(VERSION): $$(wc -l < $(BUILD)/unresolved.txt) unresolved symbols in $(BUILD)/unresolved.txt"
	$(PYTHON) tools/gen_layout.py --verify $(SRC) $@

# Maps RAM, peripherals and 0xE000E000 at their real addresses, linked as bmssim is.
probe: $(BUILD)/probe_map
	$(BUILD)/probe_map

$(BUILD)/probe_map: tests/probe_map.c $(BUILD)/layout.ld
	$(CC) -O1 -Wall -DHELD_BY_BINARY=1 -no-pie -o $@ $< -Wl,-T,$(BUILD)/layout.ld

test-python:
	$(PYTHON) -m pytest -q tests/test_gen_layout.py

check: test-python
	$(MAKE) VERSION=3020 build
	$(MAKE) VERSION=3022 build
	git diff --exit-code -- ../bms-3020/src ../bms-3022/src

-include $(FW_OBJECTS:.o=.d)

clean:
	rm -rf build/3020 build/3022
