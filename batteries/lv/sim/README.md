# LV battery BMS simulator

This folder will hold a simulator that runs the decompiled BMS firmware of the GivEnergy LV
battery (versions 3020 and 3022) on a computer. It compiles the unchanged C source in
`../bms-3020/src` and `../bms-3022/src` with GCC for 32-bit ARM Linux with the soft-float calling
convention (Debian armel), and runs it under qemu in Docker. RAM and the peripheral registers sit
at their real addresses, so the firmware's names and pointer arithmetic work as on the battery.

At this stage the build compiles every firmware unit, writes the RAM layout, links with every
symbol resolved, boots the firmware and runs its tasks and interrupts on a simulated clock, with
models of the chip's peripherals, the measuring chip, the EEPROM and the pack. `host/memory.c` does
the chip's start-up copy of the `initial_ram_*` arrays into RAM, and `host/runtime.c` makes a
division by zero give 0, as armcc's library does. GCC's own float to integer conversions already
saturate as armcc's do (NaN gives 0), so I do not replace them. Nothing in `src/` is ever changed:
`make check` fails if it is.

## Boot and the battery clock

`sim_boot` (`host/clock.h`) resets the simulated chip and runs the firmware's `main` up to
OSStart, so the five tasks exist. `sim_run_ms` then moves battery time on one millisecond at a
time: SysTick fires once the firmware has started it, raised interrupts are delivered, and the
tasks run until each of them waits again. Battery time is a 64-bit count of milliseconds; the
firmware only ever sees its 1 ms tick.

`host/rtos_port.c` replaces `os_cpu_a.s`, which is not built. The scheduler is cooperative: a
task gives up the CPU only when it waits in `os_flags_pend`, often deep in a call chain (the
EEPROM byte reads wait 5 ms each), so every task runs on its own host stack (a ucontext). The
USB task, which on the battery doubles as the idle loop, is replaced by an idle task with the
same priority and period; the USB, FatFs and boot-loader entry points the rest of the firmware
calls are empty stubs in `host/stubs.c`, except the boot-loader's flash write, which ends the
run.

The firmware passes task entries as integer code addresses (0x08023C09). `sim_code_address`
maps them back to functions through a table that `tools/gen_host_tables.py` writes from the
code addresses in the at comments. `tools/code_addresses_extra.tsv` adds the one task entry no
at comment names.

## Interrupts, resets and the run guard

Interrupts are taken in NVIC priority order (the priority byte the firmware set, then the vector
number), with SysTick last, and only once the firmware has enabled them. One raised while a task
runs is taken at the task's next `__enable_irq`, so a task it makes ready is in the scheduler's
next choice, as on the chip.

A reset ends the run: a write of SYSRESETREQ to SCB AIRCR (seen at the DSB that follows it, or
before the next millisecond), the window watchdog switched on, the boot-loader's flash write and
standby. `sim_run_ms` stops in that millisecond and `sim_reset_reason()` says which it was.

If tasks switch, or `os_flags_pend` returns, more than 10000 times in one millisecond
(`SIM_GUARD_LIMIT`), a task's wait never blocks; the run aborts with a message naming it.

## Peripheral models

`host/periph_*.c` define the ST StdPeriph functions the firmware calls, under ST's names, working
on the register memory at the real addresses, so the firmware's direct register reads and writes
see the same state (`host/periph.h` lists what tests can set). In short:

- GPIO: inputs follow the pin's mode, its pull-up or pull-down and what a test drives with
  `sim_gpio_in`; edges reach EXTI.
- Timers: TIM3 (4931.5 Hz) and TIM4 (40 Hz) raise their update interrupts at the exact long-run
  rate. Each TIM3 update starts an ADC scan that fills the firmware's DMA buffer from
  `sim_adc_set_code` and raises ADC1_2, so the firmware's ADC handler runs once per scan, as on
  the chip.
- RTC: the seconds counter runs on battery time, seeded from the start time; the backup
  registers start at 0, so the firmware's first boot sets 2017-03-01 (`sim_bkp_set` gives a
  battery that already has its mark).
- USART: only the status bits, one received byte at a time (`sim_usart_queue_rx`) and one sent
  byte a millisecond. SPI: frames finish at once and read 0; SPI1 frames with PC5 low go to the
  measuring chip model. RCC, NVIC, EXTI, PWR, BKP and DMA as the firmware uses them.

## The measuring chip and the pack

The measuring chip (`host/afe_model.c`) has no digital readings: the firmware only writes it,
to pick the cell it puts on ADC index 5 (register 1) and the mode of its current amplifier on
index 4 (register 2), and to set the balance mask (registers 8 and 9). My amplifier has gain 10
and zero 1250, and its reference outputs make the firmware's start-up calibration come out at
exactly those values.

The pack (`host/pack_model.h`) holds 16 cell voltages, the current and five temperatures, as
the test sets them with `sim_pack_set_cells`, `sim_pack_set_current` and `sim_pack_set_temps`.
Each value becomes the ADC code that the firmware's own conversion turns back into it, with
the firmware's default calibration (`host/pack_model.c` gives each formula and where it is in
the firmware); for the temperatures I invert the firmware's own thermistor curve. The firmware
keeps its current samples in rings of 200 conversions, so I give a ring a fixed mix of two
adjacent codes to reach steps of about 0.5 mA. A sum of exactly 0 leaves the firmware's
reading where it was, so at 0 A the sum alternates between just above and just below 0 every
200 conversions, as noise would, and the reading moves around 0 without a bias to one sign. `sim_pack()` also shows the switches the
firmware drives (PB3 discharge, PC8 or PD2 charge) and the balance mask. The current flows as
set: what the switches do to it comes with the cell physics.

## The EEPROM

The firmware keeps its settings, limit banks and event log in an external I2C EEPROM, which
it drives by hand on PB6 (SCL) and PB7 (SDA), both open drain (`eeprom_log.c`).
`host/eeprom_model.c` is a 32 KB 24-series part at device address 0xA0: it follows the
firmware's pin writes, and while it pulls SDA low (for an ACK or a 0 data bit) the firmware's
read of PB7 gives 0, as the wired AND of the real bus would. Writes reach the memory at the
STOP; a read sends bytes for as long as the firmware acknowledges them, so the firmware's own
`i2c_clock_until_released` has work to do, as on the battery.

The memory survives `sim_boot`, as the battery's does. A test that wants a saved EEPROM calls
`sim_eeprom_open(path)` before `sim_boot`; the file must be exactly 32 KB, and a missing, short,
unreadable or wrong-size file gives a blank part (all 0xFF). The test runner starts every
test blank and with no file. The file is written only by `sim_eeprom_flush()`, never during or
at the end of a run on its own, so runs stay deterministic and fast. On a blank part the
firmware writes its defaults and factory limits during its first control pass, which then
lasts until 4185 ms (`host/periph.h` has the interface).

`host/fw_readers.h` reads back what the firmware measured (`fw_cell_mV`, `fw_current_mA`,
`fw_temp_dC` and others) from its named globals; the link puts each name at its at comment
address.

## Running it

I run everything through `run.sh`, which starts the `bmssim-armel` container (built from the
`Dockerfile` on first use) with the forgiv tree mounted read-only and only `build/` writable:

    ./run.sh make VERSION=3020 build    # gives build/3020/bmssim
    ./run.sh make VERSION=3022 build
    ./run.sh make VERSION=3020 test-c   # the C tests, linked with the 3020 firmware
    ./run.sh make check                 # all tests, both builds, and the unchanged-source check
    ./run.sh make probe                 # maps the fixed address ranges inside the container

`tools/gen_layout.py` reads the RAM address of every global from the `/* at: */` comments in the
source. It never works an address out from a name.

## ST's StdPeriph library

The firmware includes headers from ST's StdPeriph library V3.5.0, which is not in this
repository. I get it as described in `docs/development/toolchains.md` at the repository root, and
`run.sh` looks for it in this order: the `STDPERIPH35` environment variable, the `stdperiph35` key
in `toolchain.local.toml` in this folder (for example `stdperiph35 = "~/toolchains/stdperiph35"`),
then `~/toolchains/stdperiph35`. Only the headers are used; ST's `.c` files are not compiled.
