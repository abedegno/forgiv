# The BMS simulator build. Run it in the armel container: ./run.sh make [VERSION=3020|3022] build
#
#   lib     builds build/<version>/libbmssim.a and its link options, for another program
#   build   compiles the firmware units, writes the RAM layout, links build/<version>/bmssim and
#           checks that every RAM name sits at its comment address in it
#   probe   checks that the container can map memory at the firmware's fixed addresses
#   test-c  builds and runs the C tests for one version, linked with the firmware
#   check   runs the Python tests, builds both versions with their C tests and TCP tests and
#           runs check-src
#   test-tcp  runs tests/test_tcp.py, tests/test_replay_cli.py, tests/test_stack_cli.py and
#           tests/test_cli.py against one version's bmssim (the TCP port, the requests file and
#           replies log, --packs, and the EEPROM file, signals and scenario warnings)
#   check-src fails if anything under ../bms-3020/src or ../bms-3022/src has changed, been
#           staged or been added
#   speed   one polled battery day in under 173 s (tests/test_speed.c; not in check)
#   ninety-days  plays tests/scenarios/ninety_days_at_rest.scn (hours; not in check)
#   stack-speed  one polled day for 1, 2 and 3 packs, with bmssim's speed (hours; not in check)
#
# ARCH=native32 builds the same targets for 32-bit x86 Linux (gcc -m32, static) into
# build/<version>-native32, to run without qemu: BMSSIM_ARCH=native32 ./run.sh make ARCH=native32
# VERSION=3022 lib. The armel build stays the reference (README, "The native 32-bit x86 build").

VERSION ?= 3020
ARCH ?= armel
SRC := ../bms-$(VERSION)/src
BUILD := build/$(VERSION)$(if $(filter native32,$(ARCH)),-native32)$(if $(PROFILE),-prof)
STDPERIPH35 ?= /opt/stdperiph35

SHELL := /bin/bash
.SHELLFLAGS := -o pipefail -c
CC := gcc
PYTHON := python3

# The firmware flags. armcc's char is unsigned and its arithmetic wraps; the soft-float calling
# convention lets a float travel where another file declares a uint.
FW_CFLAGS := -O1 -funsigned-char -fwrapv -fno-strict-aliasing -fno-builtin -march=armv5te \
	-mfloat-abi=soft -DSTM32F10X_CL
# The native 32-bit x86 build: the same optimisation, char, overflow and aliasing rules, with
# SSE2 arithmetic (each float and double operation rounded once, as ARM's soft-float library
# does), no contraction into fused operations and none of the hardening the build host's
# compiler may add by default. Floats come back from firmware functions in eax, as a uint
# would: the firmware declares eeprom_read_value32 float in one file and uint in another, which
# works on ARM's soft-float convention (FW_ARCH_CFLAGS, firmware units only, as the host's
# calls to the C library need the usual convention). The link is static, for checkpoints.
ifeq ($(ARCH),native32)
FW_CFLAGS := -O1 -funsigned-char -fwrapv -fno-strict-aliasing -fno-builtin -m32 -msse2 \
	-mfpmath=sse -ffp-contract=off -fno-stack-protector -fcf-protection=none -U_FORTIFY_SOURCE \
	-DSTM32F10X_CL
FW_ARCH_CFLAGS := -mno-fp-ret-in-387
ARCH_LDFLAGS := -m32 -static
# 64-bit division by zero gives 0, as armcc's library does (host/runtime.c).
ARCH_WRAPS := -Wl,--wrap=__divdi3 -Wl,--wrap=__udivdi3 -Wl,--wrap=__moddi3 -Wl,--wrap=__umoddi3 \
	-Wl,--wrap=__divmoddi4 -Wl,--wrap=__udivmoddi4
else ifneq ($(ARCH),armel)
$(error ARCH is armel or native32)
endif
# The host glue and the C tests use the firmware's code generation too, so a test sees the same
# char, overflow and soft-float behaviour.
TARGET_CFLAGS := $(FW_CFLAGS)
# PROFILE=1 builds into build/<version>-prof and links with gprof's -pg, for finding where time
# goes. Only the link has -pg: the PC samples need no mcount calls, which would distort them.
ifneq ($(PROFILE),)
PROF_LDFLAGS := -pg
endif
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

# The link must resolve every symbol: the host side provides what the firmware does not build.
UNRESOLVED := -Wl,--unresolved-symbols=report-all

FW_DIRS := app board rtos cmsis data util
FW_SOURCES := $(sort $(filter-out $(SRC)/board/usb/% $(SRC)/app/usb/%, \
	$(shell find $(addprefix $(SRC)/,$(FW_DIRS)) -name '*.c')))
FW_OBJECTS := $(patsubst $(SRC)/%.c,$(BUILD)/fw/%.o,$(FW_SOURCES))

# The host side: memory image and armcc's run-time results, plus the start-up copy table that
# gen_layout writes.
# 64-bit file offsets and inode numbers for the host's own file calls: on a 32-bit build,
# stat and readdir fail on a file system with large inode numbers without them.
HOST_CFLAGS := $(TARGET_CFLAGS) -fno-pie -Wall -Wextra -Ihost -I$(SRC)/rtos -I$(SRC)/include \
	-DSIM_FW_VERSION=$(VERSION) -D_FILE_OFFSET_BITS=64
HOST_HEADERS := $(wildcard host/*.h)
HOST_OBJECTS := $(BUILD)/host/memory.o $(BUILD)/host/runtime.o $(BUILD)/host/initial_ram.o \
	$(BUILD)/host/clock.o $(BUILD)/host/rtos_port.o $(BUILD)/host/stubs.o \
	$(BUILD)/host/periph_gpio.o $(BUILD)/host/periph_timer.o $(BUILD)/host/periph_adc.o \
	$(BUILD)/host/periph_misc.o $(BUILD)/host/usart_model.o $(BUILD)/host/host_tables.o \
	$(BUILD)/host/afe_model.o $(BUILD)/host/pack_model.o $(BUILD)/host/fw_readers.o \
	$(BUILD)/host/eeprom_model.o $(BUILD)/host/scenario.o $(BUILD)/host/trace.o \
	$(BUILD)/host/stack.o
# The per-pack host state in whole pages, for stacks (host/pack_state.ld, host/stack.c).
PACK_STATE_LD := -Wl,-T,host/pack_state.ld
# The RTOS port (host/rtos_port.c) wraps three firmware functions: OSTaskStkInit, to give each
# task its own host stack, and os_flags_pend and os_task_delay, to count task passes. The USART
# model (host/usart_model.c) wraps serial_send, to move battery time on while it spins.
WRAPS := -Wl,--wrap=OSTaskStkInit -Wl,--wrap=os_flags_pend -Wl,--wrap=os_task_delay \
	-Wl,--wrap=serial_send

# The C tests. Each binary is built for one version and links the firmware, with the firmware's
# main renamed fw_main at object level so the runner in tests/helpers.c owns main.
TEST_CFLAGS := $(TARGET_CFLAGS) -fno-pie -Wall -DSIM_FW_VERSION=$(VERSION) -D_FILE_OFFSET_BITS=64
TEST_CPPFLAGS := -include include/armcc_compat.h -I$(SRC)/include -I$(BUILD)/tests -Ihost -Itests
FW_STARTUP := $(BUILD)/fw/app/system/startup.o
SIM_FW_OBJECTS := $(filter-out $(FW_STARTUP),$(FW_OBJECTS)) $(BUILD)/host/fw_startup.o
C_TESTS := $(BUILD)/tests/test_runtime $(BUILD)/tests/test_boot $(BUILD)/tests/test_periph \
	$(BUILD)/tests/test_measurement $(BUILD)/tests/test_eeprom $(BUILD)/tests/test_inverter_port \
	$(BUILD)/tests/test_scenario $(BUILD)/tests/test_stack
# The test links also wrap the firmware functions count_calls counts (tests/helpers.c), and
# OSCtxSw for the hook a test can put there (sim_test_on_ctxsw).
TEST_WRAPS := -Wl,--wrap=runtime_timers_tick -Wl,--wrap=ADC1_2_IRQHandler -Wl,--wrap=OSCtxSw
.SECONDARY: $(C_TESTS:=.o) $(BUILD)/tests/test_speed.o $(BUILD)/tests/helpers.o

.PHONY: build lib check check-src probe test-python test-c test-tcp clean ninety-days speed stack-speed
.DELETE_ON_ERROR:

build: $(BUILD)/bmssim

$(BUILD)/fw/%.o: $(SRC)/%.c include/armcc_compat.h
	@mkdir -p $(@D)
	$(CC) $(FW_CFLAGS) $(FW_CPPFLAGS) -MMD -MT $@ -MF $(@:.o=.d) -E $< | $(PACKED_REWRITE) > $(@:.o=.i)
	$(CC) $(FW_CFLAGS) $(FW_ARCH_CFLAGS) -c $(@:.o=.i) -o $@

$(BUILD)/layout.ld $(BUILD)/code_addresses.tsv $(BUILD)/misaligned.tsv $(BUILD)/initial_ram.c &: \
		tools/gen_layout.py $(FW_OBJECTS)
	$(PYTHON) tools/gen_layout.py $(SRC) $(BUILD) $(FW_OBJECTS)

$(BUILD)/host/%.o: host/%.c $(HOST_HEADERS)
	@mkdir -p $(@D)
	$(CC) $(HOST_CFLAGS) -c $< -o $@

# The simulator as a library for another program, which brings its own main: the firmware with
# its main renamed fw_main and the host side without the command line (README, "Linking the
# simulator into another program"). The archive is thin, so each member keeps its path and
# host/pack_state.ld still finds the per-pack objects. libbmssim.flags holds the link options.
lib: $(BUILD)/libbmssim.a $(BUILD)/libbmssim.flags

$(BUILD)/libbmssim.a: $(SIM_FW_OBJECTS) $(HOST_OBJECTS) $(BUILD)/host/tcp_port.o
	rm -f $@
	ar rcsT $@ $^

$(BUILD)/libbmssim.flags: $(BUILD)/libbmssim.a $(BUILD)/layout.ld host/pack_state.ld
	echo "$(ARCH_LDFLAGS) -no-pie -Wl,--whole-archive $(abspath $(BUILD)/libbmssim.a) -Wl,--no-whole-archive" \
		"-Wl,-T,$(abspath $(BUILD)/layout.ld) -Wl,-T,$(abspath host/pack_state.ld)" \
		"$(WRAPS) $(ARCH_WRAPS) $(UNRESOLVED) -lm" > $@

$(BUILD)/host/initial_ram.o: $(BUILD)/initial_ram.c host/memory.h
	@mkdir -p $(@D)
	$(CC) $(HOST_CFLAGS) -c $< -o $@

# sim_code_address's table, from the code addresses in the at comments and the functions the
# firmware objects define, and the list of the firmware's variables for sim_boot.
$(BUILD)/host_tables.c: tools/gen_host_tables.py $(BUILD)/code_addresses.tsv \
		tools/code_addresses_extra.tsv $(FW_OBJECTS)
	$(PYTHON) tools/gen_host_tables.py $@ $(BUILD)/code_addresses.tsv \
		tools/code_addresses_extra.tsv -- $(FW_OBJECTS)

$(BUILD)/host/host_tables.o: $(BUILD)/host_tables.c host/host_tables.h
	@mkdir -p $(@D)
	$(CC) $(HOST_CFLAGS) -c $< -o $@

# bmssim's main is host/main.c (the command line), so it links the firmware with its main
# renamed fw_main, as the tests do.
$(BUILD)/bmssim: $(SIM_FW_OBJECTS) $(HOST_OBJECTS) $(BUILD)/host/main.o $(BUILD)/host/tcp_port.o \
		$(BUILD)/layout.ld host/pack_state.ld
	$(CC) $(PROF_LDFLAGS) $(ARCH_LDFLAGS) -no-pie -o $@ $(SIM_FW_OBJECTS) $(HOST_OBJECTS) \
		$(BUILD)/host/main.o $(BUILD)/host/tcp_port.o \
		-Wl,-T,$(BUILD)/layout.ld $(PACK_STATE_LD) $(WRAPS) $(ARCH_WRAPS) $(UNRESOLVED) -lm \
		2> $(BUILD)/link.log \
		|| { cat $(BUILD)/link.log; exit 1; }
	$(PYTHON) tools/gen_layout.py --verify $(SRC) $@

# Maps RAM, peripherals and 0xE000E000 at their real addresses, linked as bmssim is.
probe: $(BUILD)/probe_map
	$(BUILD)/probe_map

$(BUILD)/probe_map: tests/probe_map.c $(BUILD)/layout.ld
	$(CC) -O1 -Wall -DHELD_BY_BINARY=1 $(ARCH_LDFLAGS) -no-pie -o $@ $< -Wl,-T,$(BUILD)/layout.ld

test-python:
	$(PYTHON) -m pytest -q --tb=short tests/test_gen_layout.py tests/test_make_eeprom.py

# The tests include firmware headers, so they get the same __packed rewrite.
$(BUILD)/tests/%.o: tests/%.c tests/testmain.h tests/helpers.h $(HOST_HEADERS) \
		$(BUILD)/tests/protocol_params.h include/armcc_compat.h
	@mkdir -p $(@D)
	$(CC) $(TEST_CFLAGS) $(TEST_CPPFLAGS) -E $< | $(PACKED_REWRITE) > $(@:.o=.i)
	$(CC) $(TEST_CFLAGS) -c $(@:.o=.i) -o $@

# ProtocolParams is declared in register_protocol.c, not in a header. The tests take the
# firmware's own declaration from there: the typedef that ends "} ProtocolParams;".
$(BUILD)/tests/protocol_params.h: $(SRC)/app/comm/register_protocol.c
	@mkdir -p $(@D)
	{ echo '#include "ghidra_types.h"'; \
	  awk '/^typedef/ { block = "" } { block = block $$0 "\n" } \
	       /^} ProtocolParams;/ { printf "%s", block; found = 1; exit } \
	       END { exit !found }' $<; } > $@

$(BUILD)/host/fw_startup.o: $(FW_STARTUP)
	@mkdir -p $(@D)
	objcopy --redefine-sym main=fw_main $< $@

$(BUILD)/tests/%: $(BUILD)/tests/%.o $(BUILD)/tests/helpers.o $(HOST_OBJECTS) $(SIM_FW_OBJECTS) \
		$(BUILD)/layout.ld host/pack_state.ld
	$(CC) $(PROF_LDFLAGS) $(ARCH_LDFLAGS) -no-pie -o $@ $< $(BUILD)/tests/helpers.o $(HOST_OBJECTS) \
		$(SIM_FW_OBJECTS) -Wl,-T,$(BUILD)/layout.ld $(PACK_STATE_LD) $(WRAPS) $(ARCH_WRAPS) $(TEST_WRAPS) \
		$(UNRESOLVED) -lm 2> $@.link.log || { cat $@.link.log; exit 1; }

# The TCP port, with bmssim as a child of each test (tests/test_tcp.py), the command line's
# requests file and replies log (tests/test_replay_cli.py), its stacks (tests/test_stack_cli.py)
# and the rest of the command line (tests/test_cli.py). check runs it on its own, after the C
# tests, as its lockstep client has a window of wall time (200 ms) to answer in.
test-tcp: $(BUILD)/bmssim
	BMSSIM=$(BUILD)/bmssim BMSSIM_VERSION=$(VERSION) $(PYTHON) -m pytest -q --tb=short \
		tests/test_tcp.py tests/test_replay_cli.py tests/test_stack_cli.py tests/test_cli.py

test-c: $(C_TESTS)
	@for t in $(C_TESTS); do echo "$$t"; $$t || exit 1; done

# The plan's speed check: one polled battery day in under 173 s. Not in check, since a bound on
# wall time fails on a busy machine.
speed: $(BUILD)/tests/test_speed
	$(BUILD)/tests/test_speed

# 90 battery days at rest, polled as a G3 polls (hours of wall time, so not in check). The trace
# goes to build/<version>/ninety_days_at_rest.csv.
ninety-days: $(BUILD)/bmssim
	$(BUILD)/bmssim --version $(VERSION) --scenario tests/scenarios/ninety_days_at_rest.scn \
		--trace $(BUILD)/ninety_days_at_rest.csv

# One battery day polled as a G3 polls, for one battery and for stacks of two and three packs,
# each line bmssim's summary with its speed. No bound: a stack is far slower than one pack
# (README, "Stacks"), and a wall-clock bound fails on a busy machine.
stack-speed: $(BUILD)/bmssim
	for n in 1 2 3; do echo "$$n packs:"; \
		$(BUILD)/bmssim --version $(VERSION) --scenario tests/scenarios/polled_day.scn \
			--packs $$n 2>&1 | tail -n 1; done

check: test-python
	$(MAKE) VERSION=3020 build test-c
	$(MAKE) VERSION=3020 test-tcp
	$(MAKE) VERSION=3022 build test-c
	$(MAKE) VERSION=3022 test-tcp
	$(MAKE) check-src

# Fails on any change to the firmware sources: an edit, a staged change or a new file.
check-src:
	@changes=$$(git status --porcelain --untracked-files=all -- ../bms-3020/src ../bms-3022/src) || \
		{ echo "check-src: git status failed, so I cannot show the sources are unchanged"; exit 1; }; \
	if [ -n "$$changes" ]; then \
		echo "the firmware sources have changed:"; echo "$$changes"; exit 1; fi

-include $(FW_OBJECTS:.o=.d)

# The two builds, their profiling and native builds and build/long, where I keep long runs'
# binaries and traces. Everything the Makefile writes is under build/<version>, build/<version>-prof or
# build/<version>-native32.
clean:
	rm -rf build/3020 build/3022 build/3020-prof build/3022-prof build/3020-native32 \
		build/3022-native32 build/long
