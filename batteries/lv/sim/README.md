# LV battery BMS simulator

This folder holds a simulator that runs the decompiled BMS firmware of the GivEnergy LV battery
(versions 3020 and 3022) on a computer. It compiles the unchanged C source in `../bms-3020/src`
and `../bms-3022/src` with GCC for 32-bit ARM Linux with the soft-float calling convention
(Debian armel), and runs it under qemu in Docker. RAM and the peripheral registers sit at their
real addresses, so the firmware's names and pointer arithmetic work as on the battery. Around
the firmware are models of the chip's peripherals, the measuring chip, the EEPROM and the pack,
a scenario runner with a CSV trace, a TCP port for an outside Modbus master, and stacks of up
to five packs. Nothing in `src/` is ever changed: `make check` fails if anything there is
edited, staged or added.

## Quick start

Docker must be able to run `linux/arm/v5` images. Docker Desktop on a Mac has the qemu support
for that built in. On Linux with plain Docker Engine I first install qemu's binfmt handlers,
for example with `docker run --privileged --rm tonistiigi/binfmt --install arm` or the
distribution's `qemu-user-static` package. ST's StdPeriph headers must be on the machine too
("ST's StdPeriph library" at the end).

    ./run.sh make -j8 check             # all tests, both builds; about 9 minutes on my Mac
    ./run.sh make VERSION=3020 build    # gives build/3020/bmssim
    ./run.sh build/3020/bmssim --version 3020 --scenario tests/scenarios/charge_to_full.scn \
        --trace build/charge.csv        # one scenario, one trace row a battery second
    ./run.sh build/3020/bmssim --version 3020 --tcp 5020 --realtime   # a Modbus RTU port

The first `run.sh` builds the `bmssim-armel` image from the `Dockerfile`. "Running it" below
lists the other targets, and "The TCP port" says how a client outside the container connects.

## What is not modelled or is assumed

- The cells' built-in open-circuit curve (21 points, 2.50 V at 0 % to 3.65 V at 100 %) and
  their 1 mOhm of series resistance are my own invention, not calibrated to real cells. Times
  to the top of charge and the voltages on the way, in this README and in the tests, are
  properties of that curve. A scenario's `curve FILE` line replaces both with a curve of your
  own ("Scenarios and the trace"). Either way the model has no relaxation: a cell's voltage
  follows its current at once, through the one resistance.
- The 50 mA that a balanced cell bleeds is my assumption; I do not know the board's balance
  resistor.
- The charge and discharge limits (HR25, HR26, HR27) depend on the model words in the EEPROM. A
  blank part gets the firmware's own model string, which gives the generic profile of 70 A; a
  family B, variant Y pack at 160 Ah gives 90 A in HR25 and 80 A in HR26 and HR27
  (`tools/make_eeprom.py --model`, "Starting from a battery's state").
- ADC index 8 reads the pack's own voltage while a switch is closed, and 0 V while both are
  open: no inverter voltage on the terminals is modelled. ADC index 10 is not modelled.
- SPI reads give 0. The measuring chip is only written, as the firmware only writes it.
- The RS485 direction pins (PB2 on the inverter port, PA8 on the pack link) are recorded but do
  not gate the bytes.
- USB and FatFs are empty stubs.
- The EEPROM has no 5 ms write cycle: the firmware waits 5 ms before every byte access, so the
  part would never be busy when it looks.
- Temperatures stay where a scenario sets them: there is no thermal model.
- With a `requests` file, a request still in flight after 2000 ms (`REPLY_LIMIT_MS`) is taken
  as answered, so a reply that goes on longer than that overlaps the next request. The file
  names in `requests` lines are relative to the working directory, not to the scenario file.
- On the TCP port in lockstep, a request whose bytes come with a pause longer than the idle
  window (20 ms unless `--tcp-idle-ms` says otherwise) goes on the line in pieces at least one
  50 ms step apart. If the pieces end up 125 ms or more of battery time apart, the firmware's
  parser resets between them and the request is lost.

## How it runs the firmware

`host/memory.c` does the chip's start-up copy of the `initial_ram_*` arrays into RAM, and
`host/runtime.c` makes a division by zero give 0, as armcc's library does. GCC's own float to
integer conversions already saturate as armcc's do (NaN gives 0), so I do not replace them.

## The C API

`host/sim.h` is the public C API: the clock, the inverter port and the other USARTs, the pins,
the EEPROM, the pack and the firmware readers. A test or a Modbus master under test needs only
that header, and `host/stack.h` for a stack of packs. The per-module headers (`clock.h`,
`periph.h`, `pack_model.h`, `fw_readers.h`, `memory.h`, `periph_internal.h`, `rtos_port.h`)
include it and add what the models share with each other.

## Boot and the battery clock

`sim_boot` (`host/sim.h`) resets the simulated chip and runs the firmware's `main` up to
OSStart, so the five tasks exist. `sim_run_ms` then moves battery time on one millisecond at a
time: SysTick fires once the firmware has started it, raised interrupts are delivered, and the
tasks run until each of them waits again. Battery time is a 64-bit count of milliseconds; the
firmware only ever sees its 1 ms tick.

`host/rtos_port.c` replaces `os_cpu_a.s`, which is not built. The scheduler is cooperative: a
task gives up the CPU only when it waits in `os_flags_pend`, often deep in a call chain (the
EEPROM byte reads wait 5 ms each), so every task runs on its own host stack (made with a
ucontext; later switches use `_setjmp` and `_longjmp`, which make no system call). The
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

A handler that unmasks interrupts (an `OS_EXIT_CRITICAL` inside it) never switches tasks there:
the switch waits until the handler has returned, as PendSV tail-chains after it on the chip.

## Busy waits

Interrupts reach a task only at its `__enable_irq`, so a task that spins on a flag its
interrupt sets would spin for ever. The firmware has one such spin: `serial_send` waits while
its port is busy (`serial.c:361`). The link wraps it (`--wrap=serial_send`, in
`host/usart_model.c`): while the port is busy, the wrapper moves battery time on 1 ms at a time
with `clock_spin_ms`, which ticks the models and takes interrupts but runs no other task, as on
the chip, and then calls the real `serial_send`. So a second frame queued while the first is
still going out starts at the first millisecond tick after the first frame's last byte, and
the time it took is battery time like any other (`sim_run_ms` may end a little past its end if
a spin crosses it). A spin longer than 10 s (`SIM_SPIN_LIMIT_MS`), one inside a handler or one
with interrupts masked can never end; the run aborts with a message.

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
- USART: bytes at their real timing, with the chip's holding and shift registers (next
  section). SPI: frames finish at once and read 0; SPI1 frames with PC5 low go to the
  measuring chip model. RCC, NVIC, EXTI, PWR, BKP and DMA as the firmware uses them.

## The inverter port and the other USARTs

USART3 (PB10, PB11) is the inverter's RS485 link, on which the battery is a Modbus slave at
9600 baud; PB2 is its driver enable. `sim_inverter_send` puts bytes on the line and
`sim_inverter_recv` takes the battery's reply, with the battery time its first byte started;
`sim_rs485_dir_high_ms` gives the last rise of PB2. USART1 (the pack-to-pack link, PA8) and
UART4 (the ASCII link) use the same model through `sim_usart_send` and `sim_usart_recv`; in a
stack the packs' USART1 lines are joined on one bus ("Stacks" below).

A byte is 10 bits, 1.0417 ms at 9600 baud. `host/usart_model.c` keeps byte times in cycles of
the 72 MHz core, so the rate is exact over a long run (96 bytes take 100 ms), while battery
time stays in whole milliseconds: a byte lands at the first tick at or after its stop bit. The
transmitter has the chip's holding register in front of its shift register, so TXE and TC
behave as on the chip, a byte written while TXE is clear replaces the one waiting, and the
bytes of a reply follow each other with no gap. A received byte that lands while the last is
unread sets ORE and is lost. The firmware writes DR with plain stores, which the model picks
up at every USART call, every interrupt delivery and after every handler and task run. Bytes
written after a reset request never go out. The direction pins are recorded but do not gate
the bytes.

What the firmware does on the port (`tests/test_inverter_port.c` pins each):

- Replies start about 14.2 s after a boot with a blank EEPROM: `coordination_poll` runs from
  control pass 2001, and the first pass, which writes the defaults, lasts until 4185 ms.
- A master polling FC3 count 28 every 240 ms sees 99.2 to 103.2 ms (median 101.2 ms) from the
  end of its request to the end of the reply, as the inverter captures do (97 to 105 ms, p50
  101 ms); an FC4 block of 21 registers takes about 87 ms. The reply's first byte starts 35 ms
  after the poll that sees the request (5 x 6 ms of delays, PB2 up, 5 ms more), 35.7 to
  39.7 ms after the request ends. A request sent as soon as a short reply ends lands in the
  poll's one 30 ms wait and its reply starts about 47 ms later.
- The parser resets only after 125 ms of silence. Half a frame followed at once by a good one
  spoils the good one, and so does noise (a byte that is not an address sends the parser to a
  state it leaves only after the silence).
- Two requests back to back: the first reply is cut after 6 bytes when the second is
  dispatched, and only the second reply comes whole. A master must wait for each reply.
- After 30 s with no valid request the current limits (HR26 charge, HR27 discharge) are capped
  at 1600 (16 A, 0.1 C of 160 Ah); 3020 caps only HR27.
- FC4 with a start from 60 on leaves the reply length unset in the firmware; with GCC's code
  the battery sends 255 bytes. That is the simulator's answer, not necessarily the battery's.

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
200 conversions, as noise would, and the reading moves around 0 without a bias to one sign.
`sim_pack()` also shows the switches the firmware drives (PB3 charge, PC8 or PD2 discharge) and
the balance mask. ADC index 8 is the voltage at the pack's terminals: the pack's own voltage
while either switch is closed, else 0 V (no inverter voltage is modelled), and in a stack the
bus. I only learnt what it measures from the stack code ("Stacks" below); a change reaches the
ADC at the next millisecond boundary.

This changes one thing a lone pack does, compared with a reading of 0 V. Once its terminals
read about its pack voltage, the master's check of its peers (`register_protocol.c:2196-2209`,
the same in 3022) finds every empty record 1 to 5 more than 4 V away from that reading and
counts `protocol_fault52` for it; after 2000 passes it sets that address's flag bits, and the
master then sends FC6 writes to addresses 1 to 5 on USART1 (`register_protocol.c:1417-1426`)
in place of some of its FC3 polls there. Nothing is connected to USART1 on one pack. I know of
no route from it to the inverter port or to charge control: the reading's other users are the
slave's reply (`register_protocol.c:570-573`), the ASCII protocol (`ascii_protocol.c:2123`),
and code in `stm32f10x_it.c:434-500` that nothing calls.

With the cells' physics on (`sim_pack_physics`, which the scenario runner turns on), each cell
holds a charge, counted in mA x ms in 64-bit integers, on an LFP open-circuit curve of 21
points (2.50 V at 0 %, the plateau at 3.25 to 3.35 V, 3.65 V at 100 %, and the end slopes
beyond), with 1 mOhm in series, unless a curve file says otherwise (`curve FILE`, or
`sim_pack_set_curve` in the C API). The capacity is 160 Ah until a scenario sets it. The current
is what the source asks for, taken at each millisecond boundary, and only while the switch
for its direction is closed: charge while PB3 is high, discharge while PC8 or PD2 is high. Once
the discharge path is allowed, PC8 alone is high for 255 control passes, then both for about
100, then PD2 alone for as long as it stays allowed (`advance_charge_cycle` and
`enable_charge_phase`, lines 582 to 607 in 3022, and their caller at 654 to 682), so either pin
must carry it: a precharge, then the main switch. Inside a pass PD2 goes low just before PC8
goes high; the millisecond boundary never sees that. The decompiled function names call PC8 and
PD2 the charge pins, but the firmware's own uses make PB3 the charge switch: it counts a fault
when more than 5 A charges with PB3 off or more than 2 A discharges with PD2 off
(`protection_check_current_output_consistency`), and under-voltage protection opens PC8 and PD2
and leaves PB3 closed, while charge over-temperature protection opens PB3 alone
(`host/pack_model.c` lists the lines). Until 2026-12-16 the simulator had the two the other way
round, which made no difference while both switches moved together. The sources are a fixed current, an
inverter that charges at up to its limit and never above HR26, until the pack reaches its
voltage, and then holds that voltage, and an inverter that discharges at up to its limit and
never above HR27. The inverter reads HR26 and HR27 from the battery's register bank, as if it
had just polled them. Each cell the firmware's balance mask selects bleeds 50 mA (`balance
<mA>` in a scenario changes it). The 50 mA is my assumption: I do not know the board's balance
resistor. A current beyond what the firmware's inputs can measure (about +111 A and
-253 A on the measuring chip, about 123 A either way on the secondary input) gives one warning
on stderr.

## The EEPROM

The firmware keeps its settings, limit banks and event log in an external I2C EEPROM, which
it drives by hand on PB6 (SCL) and PB7 (SDA), both open drain (`eeprom_log.c`).
`host/eeprom_model.c` is a 32 KB 24-series part at device address 0xA0: it follows the
firmware's pin writes, and while it pulls SDA low (for an ACK or a 0 data bit) the firmware's
read of PB7 gives 0, as the wired AND of the real bus would. Writes reach the memory at the
STOP; a read sends bytes for as long as the firmware acknowledges them, so the firmware's own
`i2c_clock_until_released` has work to do, as on the battery.

The memory survives `sim_boot`, as the battery's does. A test that wants a saved EEPROM calls
`sim_eeprom_open(path)` before `sim_boot`. Any file of exactly 32 KB is an image, and the
firmware decides what to make of it (without its settings marker it writes its defaults). A
file that does not exist gives a blank part (all 0xFF) that a flush will write there. A file
that exists but cannot be read, or is not 32 KB, is refused: the open returns -1, the part is
blank and the file is never written. The test runner starts every test blank and with no
file. The file is written only by `sim_eeprom_flush()`, never during or at the end of a run on
its own, so runs stay deterministic and fast. The flush writes a temporary file in the same
directory and renames it over the old one, so the file always holds a whole image, the old one
or the new one. On a blank part the firmware writes its defaults and factory limits during its
first control pass, which then lasts until 4185 ms (`host/sim.h` has the interface).

`bmssim --eeprom FILE` follows the same rules: a refused file ends the run before it starts,
with exit status 2 and the file left alone, and a file that does not exist gives one line on
stderr saying the EEPROM starts blank.

`host/fw_readers.h` reads back what the firmware measured (`fw_cell_mV`, `fw_current_mA`,
`fw_temp_dC` and others) from its named globals; the link puts each name at its at comment
address.

## Scenarios and the trace

`bmssim` plays a scenario file against the firmware it was built with:

    ./run.sh build/3020/bmssim --version 3020 --scenario tests/scenarios/charge_to_full.scn \
        --trace build/charge.csv [--eeprom FILE] [--exact] [--start-ms N] [--replies FILE]

A scenario has one command a line, `<time> <command> <args>`, the time from the start as
`90d`, `2h`, `15m`, `30s` or `500ms`: `cells`, `capacity`, `imbalance`, `soc`, `current`, `temp`,
`balance`, `curve FILE`, `poll gen3`, `poll off`, `requests FILE`, `inverter cvl <V> ccl <A>`,
`inverter discharge <A>`, `inverter off` and `stop` (`host/scenario.h` says what each does).
`temp` takes one temperature for all five sensors or five, one each, in the firmware's order:
sensors 0 to 3 give the maximum and minimum its cell temperature checks and current limits use
(sensor 3 is also the one its MOSFET check reads), and sensor 4 is the one it checks as ambient.
`poll gen3` is the G3 inverter's poll as my captures of a G3's bus show it: FC3 HR0 to HR27
every 240 ms, and one FC4 every 10 s through blocks 1, 1, 2 and 3 of devices 1 to 5. A request
goes out only when the last reply is in or 500 ms have passed, since a second request cuts the
reply going out. If the firmware resets (an HR4 restart, say), the runner boots it again at the
same battery time.

Every number in a scenario is plain decimal (no hex, no exponent), and each is checked against
its range: a cell 100 to 6500 mV, a capacity above 0 and up to 2000 Ah, a state of charge 0 to
100 %, a temperature -40 to 135 C (what the firmware's thermistor curve reads), a balance bleed
0 to 10000 mA, an imbalance -1000 to 1000 mV, a cvl above 0 and up to 120 V, and a current
within what an int32 count of milliamps holds (a current beyond what the firmware can measure
is allowed, with a warning on stderr). Times are at most 3650d. A bad value, a wrong number of
arguments or trailing junk stops the run before it starts with the file and line in the
message. A line timed after the `stop` never runs; it is allowed, with a warning on stderr.

`curve FILE` gives every cell another open-circuit curve and series resistance in place of
the built-in ones. The file has one `resistance <mOhm>` line (above 0 and up to 100 mOhm) and
at least 2 and at most 64 rows of `<soc %> <mV>` (0 to 100 % and 2000 to 4500 mV), with both
columns strictly increasing down the file; `#` starts a comment:

    # a made-up curve, for the format
    resistance 1.5
    0    2500
    10   3200
    50   3300
    90   3350
    100  3600

Between rows the voltage is a straight line, and beyond the first and last rows it goes on with
the end segments' slopes. The cells keep their state of charge when the curve changes, so put
the `curve` line before the `cells`, `soc` and `imbalance` lines it should shape. A bad file
stops the run before it starts, with the scenario's line and the file's own line in the
message. Every run starts on the built-in curve.

SIGINT or SIGTERM ends any run cleanly at its next step, at most a battery second away: the
trace holds every row up to there, the EEPROM is written back if `--eeprom` was given, and the
exit status is 0.

The trace has one row a battery second, with fixed column names (`host/trace.c` lists them):
the model's state of charge, pack voltage, current and lowest and highest cell; the
firmware's switches; HR19 to HR27 but HR24 from the register bank it answers FC3 from; and
pack 1's remaining and calibrated capacity and state of charge from the record it answers FC4
block 2 from. The firmware's values are read from its RAM, never polled, so a trace changes
nothing on the bus. No serial number is ever written. A run uses no wall clock and no random
number, so the same scenario gives the same trace to the byte (the test compares SHA-256).

What the firmware does in `tests/scenarios/charge_to_full.scn` (a pack at 28.44 % with cells
10 mV apart, an inverter at up to 50 A to 56.8 V, polled as a G3 polls), the same in 3020 and
3022:

- Its own count (block 2) stays within 0.1 % of the model while it charges. It starts at
  45.50 Ah of 160 Ah, its default with a blank EEPROM, whatever the cells say; the scenario
  starts the cells there.
- HR21 is not that count: `register_protocol.c` stretches it for display (15 % shows as 4 %,
  95 % as 100 %) and moves HR21 one point at a time towards it. So HR21 starts at 19, is up to
  7 points behind the model at first and 4 to 5 points ahead near the top, and reads 100 from
  a model state of charge of about 95 %.
- At the top it cuts HR26 in steps (70 A, then 32, 8, 3.2 and 0 A) as its top cell rises from
  about 3.53 V to 3.65 V, and its count latches full on the way. HR20 bit 2 stays clear and the
  switches stay closed. It then balances the high cells, but at 50 mA that moves the spread
  of the plateau cells (5 % of charge for 10 mV) only over days, so after 5 h the model's mean
  is still near 96.7 %.
- With a charger that ignores HR26 (`tests/scenarios/overcharge.scn`, 20 A), it cuts HR26 to
  0 as before, sets HR20 bit 2 at a top cell of about 3.66 V, and opens both switches about
  25 s after that cell passes 3.70 V under the current (3.705 V at most).

## Replaying a master's requests

`requests FILE` in a scenario plays another master's requests on the inverter port at their
own times, in place of `poll gen3`, for instance a poll recorded on a real bus. The file has
one request a line, `<ms> <hex>`: the battery time in milliseconds from the start of the run,
then the frame's bytes with their CRC. The runner keeps one request in flight, as a master
must (a second request cuts the reply going out): a request is in flight until some byte has
come back, PB2 is low and the line has been quiet for 4 ms, or until 500 ms pass with no
byte. A request that falls due while one is in flight waits, looked at every millisecond, and
goes out as soon as the reply has ended; each wait is logged and counted. Without a `stop` the
run goes on 1 s past the last request. A scenario may not have both `requests` and
`poll gen3`, and neither goes with `--tcp`.

`--replies FILE` writes every frame the battery sends on the inverter port, one a line:

    <first us> <end us> <hex>

the start of its first byte and the end of the stop bit of its last, in microseconds of
battery time from the start of the run (to the microsecond: USART3 sends at exactly 9600
baud), then the bytes. A frame ends where the line is quiet for more than 2 ms. Lines that
start with `#` are comments; there is one for each request that had to wait. It is refused
with `poll gen3` and with `--tcp`. The log holds the replies as the firmware sends them, so
HR5 to HR9 and FC4 block 1 carry whatever serial number the EEPROM and the firmware give.

The firmware also answers a request it got before it could answer (in its first 14.2 s or
so) once it can: `tests/test_scenario.c` shows a request at 1 s answered at about 14.2 s,
after the runner had given it up, and that frame is in the log like any other.

## Starting from a battery's state

`tools/make_eeprom.py` writes an EEPROM image for `--eeprom`, so that a run starts from a
battery's capacity state rather than the firmware's defaults:

    python3 tools/make_eeprom.py build/state.bin --remaining 12000 --full 14700 \
        --rated 16000 --cycles 700 --cells 16

The capacities are in the firmware's unit, 10 mAh (0.01 Ah, as FC4 block 2 reports them). The
image holds the settings marker, so the firmware loads the words as given and writes no
defaults over them, and every other settings word the firmware writes on a blank part, with
its default value. The rest stays blank, and the firmware fills the limit banks with its
factory limits at its first start. The tool refuses values `settings_load` would replace. The
script's comment gives the details, and `tests/test_eeprom.c` checks both that the image with
no options is word for word what the firmware writes on a blank part and that the firmware
reports the values given in FC4 block 2. bmssim writes the file back only with
`sim_eeprom_flush`, which `bmssim --eeprom` calls at the end of a run, so pass a copy if the
image is to be used again.

`--model TEXT` sets the 20-byte model words at 0x783C (1 to 20 printable ASCII characters,
padded with zero bytes; the default is the firmware's own string). The firmware chooses its
current limit profile from the first two characters, the family and the variant, with the rated
capacity: family B, variant Y at 160 Ah gives 90 A in HR25 and 80 A in HR26 and HR27 after
start-up, where the default gives 70 A in all three (`tests/test_eeprom.c` checks both). I use
only made-up model strings.

## The TCP port

`bmssim --tcp PORT` puts the inverter port on a raw TCP socket, so that a Modbus master outside
the simulator can talk to the battery: a bench poller, a native build of a Battery-Emulator
battery module, or later a real bridge through a TCP to RS485 adapter. The socket carries the
bytes of the RS485 line both ways and nothing else (`host/tcp_port.c`).

    ./run.sh build/3020/bmssim --version 3020 --tcp 5020 --realtime [--scenario FILE] [--tcp-log]

- It listens on 127.0.0.1 only, unless `--bind ADDR` says otherwise. Run as above, that is
  the container's own loopback, for a client in the same container; the end of this section
  says how a client on the host connects. Port 0 lets the system
  choose; the first line on stderr is `bmssim: tcp listening on ADDR:PORT`.
- One client at a time. While one is connected, a second waits in the listen queue. A client
  that leaves leaves the battery running, and the next one may connect.
- The scenario still runs alongside it (the pack, the temperatures, the inverter's current),
  but a scenario with `poll gen3` is refused, since two masters would drive the bus. Without
  `--scenario` the battery rests at 3300 mV a cell, 25 C and 0 A until SIGINT or SIGTERM, which
  end any run with `--tcp` cleanly (and write the EEPROM back if `--eeprom` was given).
- Bytes from the client go on the line at the battery time they are read, at 9600 baud
  spacing (1.0417 ms a byte) however TCP splits them, after any bytes still on the line from
  an earlier read. While more than a second of bytes is waiting on the line I read no more,
  so a client sending faster than 9600 baud is held back by TCP.
- A client that has just connected gets nothing of a frame the battery was already sending:
  bytes are passed on from the first one that starts after at least 4 ms of silence on the
  battery's side, so its first reply is whole.
- After the firmware's boot, replies start about 14.2 s in, as on the in-process port.

There are two ways to keep time.

With `--realtime`, battery time follows the host's monotonic clock and is never ahead of it.
The run moves on 1 ms at a time; once it has caught up it waits on the sockets until the
wall clock reaches the next millisecond. A byte from the client goes on the line at the
battery millisecond it was read in, and each byte the battery sends goes to the client in
the millisecond its stop bit ends. Battery time starts at once, client or not.

Without it, the port runs in lockstep with the client, so a test client can run faster than
real time and never miss a reply:

- Battery time stands still until the first client connects.
- Battery time moves on in steps that end on 50 ms boundaries. Before each step I wait for
  the client: the step starts only after 20 ms of wall time in which no byte came in, and
  each read starts the 20 ms again. That is how I decide the client is idle.
  `--tcp-idle-ms N` (1 to 60000) sets that wait to N ms, for a client that needs longer to
  answer, as on a loaded machine; each step then takes at least that much wall time.
- Bytes read in that wait go on the line at the current battery time, which is the step's
  boundary, so a client's request always starts on a 50 ms boundary.
- The bytes the battery sent during a step (those whose stop bit ended in it) go to the
  client together at the end of the step, before the wait. A step never stops for a byte.
- So a client that sends a request and waits always gets the reply, in the steps that cover
  its 100 ms or so; a client that sends nothing lets battery time run on in 50 ms steps.
- The simulator reads the wall clock only to wait, so the same client bytes at the same
  battery times give the same replies at the same battery times (`tests/test_tcp.py` plays
  the same poll twice and compares them).

The bytes carry no time, so `--tcp-log` writes the battery times to stderr, one line each:
`bmssim: tcp rx N bytes at T ms, last ends at U us` for each read from the client (U is when
the stop bit of its last byte ends on the line), `bmssim: tcp tx N bytes, first starts at U
us, last ends at U us` for each write to it, and in lockstep `bmssim: tcp wait T` before each
wait. A lockstep client that wants to pace itself in battery time reads the wait lines, and
sends within the idle window after one to have its bytes start at that T. Connections and
disconnections are logged with or without it.

`tests/test_tcp.py` (`make test-tcp`, and part of `make check`) starts bmssim as a child with
`--tcp 0`, reads the port from its stderr and stops only that child, by its pid, at the end.
It checks a FC3 HR0 count 28 reply over TCP in real time; a client that leaves in the middle
of a reply, or of a request, and comes back gets a clean reply to its next request once the
firmware's 125 ms of silence have reset its parser; and in lockstep, polled as a G3 polls but
on a fixed 250 ms grid of battery time, every reply ends 97 to 105 ms of battery time after
its request ends (100.2 ms each time), and a second run gives the same replies at the same
times. The two lockstep runs go side by side with `--tcp-idle-ms 200`, so a client slowed by a
busy machine still sends inside the window; the replies are compared by their requests'
battery times, so a request that missed its window in one run leaves out only that pair.

The firmware's own work for a 50 ms step takes about 0.1 ms, so a lockstep run goes at the
pace of the idle wait: about 2 battery seconds a wall second with the default 20 ms, and a
quarter of real time with 200 ms. In real time a client on the same machine sees 108 to
112 ms from its send to the reply's last byte, of which 8.3 ms is its own request on the
line.

From outside the container, Docker forwards a published port to the container's own network
address, so bmssim must listen there, and `run.sh` publishes the port on the host's
127.0.0.1 only when `BMSSIM_PUBLISH` names it:

    BMSSIM_PUBLISH=5020 ./run.sh build/3020/bmssim --version 3020 --tcp 5020 --bind 0.0.0.0 \
        --realtime

The `0.0.0.0` is inside the container; on the host only 127.0.0.1:5020 is open.

## Speed

The simulator is meant for long runs (a day, 90 days), so it has two fast paths. Both are off
by default, so the tests of the models above see every interrupt; the scenario runner turns
both on, and `--exact` turns them off again. Neither changes anything the firmware can see, and
`tests/test_scenario.c` runs the same input with and without each and compares the results.

- ADC batching (`sim_adc_batching`). Exact delivery runs TIM3_IRQHandler and
  ADC1_2_IRQHandler 4931 times a battery second. With batching, TIM3's updates are owed and
  done in a batch just before firmware code that could read their results runs (any task,
  any interrupt handler but SysTick's and the serial ports'), with what ADC1_2_IRQHandler does
  written out in `host/periph_adc.c`. The test compares the cell, current and temperature
  readings, the cell sums and both current rings every millisecond for 65 s, and all of RAM
  every second.
- Quiet skipping (`sim_quiet_skipping`). A millisecond in which only SysTick and the idle task
  would run, and no other interrupt, byte or pack change is due, changes nothing but the tick
  counts, so the run loop passes over a stretch of them at once (`host/clock.c`). The idle
  task's own passes are done by the port too (`host/rtos_port.c`), and in a millisecond that is
  busy only with a byte, a SysTick that would wake no task is counted rather than taken. The
  test runs 96 s with an inverter polling and compares all of RAM after every poll, every byte
  on the inverter port with its time, and the task and tick counts; a second test compares
  the trace of a short scenario played both ways.

Where the time went (sampled with `PROFILE=1`, which links with gprof's `-pg`): at first a
battery second polled every 240 ms took about 7.7 ms of wall time (130 times real time). A
third of it was the two ADC interrupts per scan; much of the rest was `swapcontext`, which
makes a system call for the signal mask at every task switch, and the per-millisecond work of
the models (64-bit divisions, the five data registers, every GPIO write). With the cheaper
switch, batching, skipping and those trims, a battery second of `poll gen3` takes about 1.8 ms
(about 550 times real time; a day in about 160 s). About half the milliseconds are passed over
as quiet. What is left is mostly the firmware's own work (`measurement_update_current` alone is
about a ninth of it) and the milliseconds that carry bytes on the inverter port, each of which
runs the port's interrupt.

## Stacks

Paralleled packs work as a stack. The pack at address 0 is the master: it answers the inverter
for every pack and polls the others over USART1, the pack-to-pack RS485 link, at 9600 baud
(`pack_protocol_task`, `register_protocol.c`). `bmssim --packs N` runs N packs, each its own
copy of the firmware with its own pack model and its own EEPROM file `FILE.0` to `FILE.N-1`
when `--eeprom FILE` is given; tests use `host/stack.h`.

    ./run.sh build/3020/bmssim --version 3020 --scenario FILE --packs 2 [--eeprom FILE] ...

A pack's address comes from PB12 to PB15, which the firmware reads with pull-ups
(`runtime_read_pack_address`, `runtime.c:244-270`): PB12 low gives 1, PB13 low 2, PB14 low 3,
PB15 low 4, and none low gives 0. Pack n gets its pin low, so its address is n. Address 5
cannot be expressed, so a stack has 1 to 5 packs, not 6.

In a scenario the lines that set the pack (`cells`, `capacity`, `imbalance`, `soc`, `temp`,
`balance`, `curve`) set every pack alike; `current` and the `inverter` lines are the stack's inverter,
whose current splits between the packs (below); the poll and a requests file go to pack 0, and
the trace is pack 0's (its model and the registers it answers with). A pack that resets is
booted again at the same battery time.

`pack N` in front of one of those lines sets pack N alone, so the packs of a stack can start at
different charges, spreads, temperatures or curves (`0 pack 1 soc 80`, `0 pack 1 capacity 100`).
`pack N link off` takes pack N off the bus and the terminals (`sim_stack_connect`), as a pulled
cable would, and `pack N link on` joins it again; `pack N comms off` takes it off the
pack-to-pack link only (`sim_stack_comms`), as a pulled RS485 cable would, while it still carries
its share of the current; `pack N off` switches it off for good
(`sim_stack_stop`). A pack line for a pack the run does not have, and `link`, `comms` or `off`
with one battery, fail the run before the boot; `pack 0` with one battery is that battery.
`sim_stack_terminal` gives what an inverter on the stack's terminals sees (the bus voltage and
the current all the packs carry) without selecting a pack.

### How the packs share one process

All packs run in one process and take turns at the firmware's fixed addresses. What one pack
owns, and the stack swaps when it selects another:

- the firmware's RAM (64 KB at 0x20000000);
- the peripheral registers (0x30000 bytes at 0x40000000) and the system control space (4 KB
  at 0xE000E000);
- the firmware's globals that have no at comment and live in the host's data (the five in
  `measurement_protection.c` and the `initial_ram_*` arrays), as `sim_fw_data_table` lists
  them;
- every per-pack host model: `clock.c` (battery time, pending interrupts, the reset reason,
  quiet skipping, the pack's driver coroutine and its host stack), `rtos_port.c` (the five
  task contexts and their host stacks, the scheduler state, `sim_stats`), `periph_gpio.c`,
  `periph_timer.c`, `periph_adc.c` (the ADC codes and the batching state), `periph_misc.c`
  (RTC, backup registers, EXTI, DMA), `usart_model.c` (all five USARTs with their queues and
  logs, and the inverter's side of USART3), `afe_model.c`, `pack_model.c` (cells, current,
  physics), `eeprom_model.c` (the memory and its file name) and `stubs.c`.

`host/pack_state.ld` gathers the data of those host objects into one range of whole pages,
so everything in them is per pack by construction, including anything added to them later.
Everything else is shared: the stack itself, the scenario runner, the trace, the TCP port,
the command line, the tests and the C library. Each pack has one memory file (memfd) with its
copy of RAM, the peripherals and the host range, and selecting a pack maps its file over the
three with `MAP_FIXED`; the system control space and the outside globals are copied. The
addresses stay the same, so the firmware's pointers and the task contexts' stack pointers
stay right for each pack. `tests/test_stack.c` checks it: two packs, where pack 1 has other
cells, temperatures and current, a slave's address, and no bus, leave pack 0 byte for byte
as it is alone, over a polled minute (all of its RAM, its register ranges, its outside
globals, every byte on the inverter port with its time, and its task and tick counts), once
with exact delivery and once with the fast paths.

### Lockstep

`sim_stack_run_ms` moves every running pack on one battery millisecond at a time, in pack
order: each pack is selected and runs its millisecond (the models, the interrupts and the
tasks) on its own driver coroutine, whose host stack is in the pack's own pages. A task that
spins in `serial_send` ("Busy waits" above) does not move time on by itself as on one
battery: it waits for its pack's next turn, while the others have theirs. Quiet milliseconds
are passed over at once only when every running pack would be quiet for the whole span and no
byte on the bus lands in it.

### The bus

A byte a pack starts on USART1 reaches every other pack on the bus, landing in its receiver at
the first millisecond tick at or after its stop bit ends, the timing of the inverter port. A
byte always ends after the millisecond its sender started it in, so no receiver misses it
whatever the pack order. The sender does not hear itself (the driver and receiver enables tied
together, as I assume the board has them), and the direction pin PA8 is not looked at.

When two packs drive the line at once (a byte starts before another pack's byte has ended),
both bytes reach every receiver as the bitwise AND of the two, a line that any driver pulls
low. That is my choice; two RS485 drivers fighting give an undefined level. The bus counts
them (`sim_stack_bus_stats`). The collision is found when the later byte starts, so a receiver
that already took the earlier byte keeps it whole; that can only happen when the later byte
starts from its sender's interrupt handler in the very millisecond the earlier one lands, and
the receiver comes first in pack order.

### Voltage and current

The terminals of the packs on the bus are joined. Each pack's ADC index 8 reads the bus: the
mean of the voltages of the packs with a switch closed, or 0 V with none. The master needs it:
it lets a slave close its switches only when the slave's pack voltage is within 1 V of that
reading (`pack_balance_and_control`, `register_protocol.c:2143-2146` in 3020), so with the
reading at 0 V no slave would ever join. A pack alone on the bus reads its own voltage, as one
battery does.

With physics on, the inverter's current splits as on a common bus: every pack that carries
current sees the same bus voltage V, so pack k carries (V - OCV_k) / R, where OCV_k is the sum
of its cells' open-circuit voltages and R is 16 mOhm (16 cells of 1 mOhm). With I in all,
that is I / N plus (mean OCV - OCV_k) / R. A pack whose switch for the direction of its share
is open carries nothing; I take out the pack whose share is blocked the most and work the
split out again, until no share is blocked. A charger puts in up to its limit and pack 0's
HR26, and no more than keeps V at its voltage; a discharger takes out up to its limit and
pack 0's HR27. A pack switched off or off the bus carries nothing. The shares are worked out before
each millisecond, and a change of one, like a change of the bus voltage, is passed on at the
next millisecond, so no quiet span is passed over then. `tests/test_stack.c` charges two packs
of different charge at 30 A for a minute and finds every byte of both packs' RAM, their
charge and their currents the same with the fast paths as with exact delivery; while pack 1
waits for the master to let it close, it carries 0 A and pack 0 takes all 30 A.

### What the firmware does in a stack

`tests/test_stack.c` pins each, in 3020 and 3022, with pack 0 polled as an inverter polls it:

- The master answers FC4 for device d from its record d - 1 (`pack_coordination.c:757-769`),
  so device 2's block 2 is pack 1's own capacities (from pack 1's EEPROM), and device 1 is
  pack 0's.
- HR11 is the sum of the design capacities of the packs that take part, in Ah
  (`register_protocol.c:1842-1899`): 260 for packs of 160 Ah and 100 Ah.
- HR26 is the lowest pack's own charge limit times the number of packs
  (`measurement_protection.c:2309` in 3020, `:2359` in 3022), each pack's limit taken from its
  record in 0.01 A, with one exception (`:2310-2312` in 3020, `:2360-2362` in 3022): if that
  product is below the highest pack's limit and the lowest limit is above a capacity limit,
  HR26 is the highest pack's limit. The capacity limit is the lowest pack's rated capacity
  times 40 / 10 in 3020 (`:2308`) and times 40 / 100 in 3022 (`:2358`). Neither holds for two
  packs of 70 A and 50 A, since 100 A is above 70 A. It climbs there in steps of 10 A, one
  every 11 calls: at a ramp count of 300 it adds 1000 and sets the count back to 290
  (`:2330-2340` in 3020, `:2381-2387` in 3022).
  It is called from `soc_reconcile_capacity`, about once a second in these runs, so the steps
  come about 11 s apart. Packs of 160 Ah (70 A) and 100 Ah (50 A) give 100 A, reached
  44 s after boot.
- A slave counts the 50 ms passes of `pack_protocol_task` since the last frame for its address
  and at 1200 of them, 60 s, opens PC8, PD2 and PB3 (`register_protocol.c:1514-1523`). With
  the master switched off at 40 s, pack 1 opened both paths 59.25 s later: its last frame came
  0.75 s before the master stopped, as the master asks each of addresses 1 to 5 in turn.

### Speed

Swapping is what a stack costs. Each switch from one pack to the next maps three ranges (about
1.5 to 3 us each under qemu in Docker on the Mac) and copies 4 KB, and the pack then takes a
page fault of about 1 us for each page it touches, about 13 in a millisecond; a pack's own
millisecond costs a few microseconds. `make stack-speed` runs a polled day for one, two and
three packs and prints the speed of each. On the Mac in the container (3020, the three runs
side by side), a day took 188 s for one pack (460 times real time), 3716 s for two (23 times)
and 5916 s for three (15 times), with 52 %, 44 % and 39 % of milliseconds passed over as
quiet. So a stack runs at about a twentieth and a thirtieth of one pack's speed, not a half
and a third. Laying out the host variables so they share fewer pages made no measurable
difference, and pre-faulting the mapped ranges only moves the cost.

## Running it

I run everything through `run.sh`, which starts the `bmssim-armel` container with the forgiv
tree mounted read-only and only `build/` writable. It builds the image from the `Dockerfile`
on first use, and again whenever the `Dockerfile` changes (the image carries the file's hash as
a label); the base image is pinned by its digest.

    ./run.sh make VERSION=3020 build    # gives build/3020/bmssim
    ./run.sh make VERSION=3022 build
    ./run.sh make VERSION=3020 test-c   # the C tests, linked with the 3020 firmware
    ./run.sh make VERSION=3020 test-tcp # the TCP port and the command line, against bmssim
    ./run.sh make -j8 check             # all tests, both builds, and check-src
    ./run.sh make check-src             # fails on any change, staged change or new file in src
    ./run.sh make probe                 # maps the fixed address ranges inside the container
    ./run.sh make VERSION=3020 speed    # one polled day in under 173 s (not in check)
    ./run.sh make VERSION=3020 ninety-days   # 90 days at rest, polled (hours; not in check)
    ./run.sh make VERSION=3020 stack-speed   # a polled day for 1, 2 and 3 packs (hours)
    ./run.sh make VERSION=3020 PROFILE=1 build   # build/3020-prof/bmssim, for gprof
    ./run.sh make clean                 # removes both builds, the profiling builds and build/long

`SIM_TEST_ONLY=name` runs only the C tests whose names contain name, for example
`./run.sh env SIM_TEST_ONLY=model build/3020/tests/test_eeprom`. `tests/test_cli.py` covers the
command line: the EEPROM file's rules, a signal ending a run, a warning for lines after the
stop, and two processes giving the same trace to the byte.

`tools/gen_layout.py` reads the RAM address of every global from the `/* at: */` comments in the
source. It never works an address out from a name.

## Linking the simulator into another program

`./run.sh make VERSION=3022 lib` builds `build/3022/libbmssim.a`, the firmware and the host side
without the command line (`host/main.c`), for a program that brings its own `main` and drives
the simulator through `host/sim.h` and `host/scenario.h`, for example a Modbus master's own code
in the same process. The firmware's `main` is renamed `fw_main` in it, as in the tests. The
program must be built for the same armel target, in this image or one built on it (or for the
native build below, with its flags), and linked
with the options in `build/3022/libbmssim.flags`: the whole archive, the RAM layout and
`host/pack_state.ld` as linker scripts, the `--wrap` options and `-no-pie`. The archive is thin,
so it holds the objects' paths, not the objects: it needs this `build` folder at the same path
when the program is linked. `scenario_run` with a `port_step` hands the inverter port to the
program, which then sends requests with `sim_inverter_send` and reads replies with
`sim_inverter_recv` at whatever step it asks for. C++ includes the headers inside
`extern "C" { }`.

## The native 32-bit x86 build

For long runs on an x86-64 Linux machine, `make ARCH=native32` builds the same targets for 32-bit
x86 into `build/<version>-native32`, run in the `bmssim-native32` container
(`Dockerfile.native32`: Debian bookworm for x86-64 with gcc's 32-bit multilib, so the same Debian
release, gcc and C library as the armel image):

    BMSSIM_ARCH=native32 ./run.sh make ARCH=native32 VERSION=3022 lib     # or build, test-c

The binaries are static and run on the host itself, with no qemu. The armel build stays the
reference: a native binary is for runs whose traces have been shown to be the same as the armel
build's, byte for byte. What the native build changes, and only for it:

- The compiler flags. The same optimisation and defines, `-funsigned-char` (ARM's char is
  unsigned), SSE2 arithmetic (`-msse2 -mfpmath=sse`), so each float and double operation is
  rounded once to its own type as ARM's soft-float library rounds it, `-ffp-contract=off`, and
  none of the hardening a host compiler may add by default. The firmware units also get
  `-mno-fp-ret-in-387`: a float comes back in eax, where a uint would, as on ARM's soft-float
  convention. The firmware relies on that: `eeprom_read_value32` is a uint function in
  `eeprom_log.c` and a float one in `settings_core.c`. The host's own units keep the usual
  convention, as they call the C library.
- `host/runtime.c`: the ARM helpers the firmware calls by name (`__aeabi_memcpy`, and
  `__aeabi_f2iz` and `__aeabi_f2uiz` with libgcc's results out of range), and division by zero.
  An x86 divide by zero faults; a SIGFPE handler decodes the divide, gives a quotient and
  remainder of 0 as ARM's helpers do here, and steps over it, and the 64-bit helpers are wrapped
  to do the same. Any division by zero is counted on stderr at exit.
- `tools/gen_layout.py` reads the x86 relocations as it reads the ARM ones.
- The link is static (`-m32 -static`), so a program linked with the library can checkpoint
  itself by saving its pages.

One difference stays. A conversion from float or double to an integer that the compiler makes
itself, not through the named helpers above, gives x86's result when the value is out of range
(0x80000000 for an int), where ARM's gives the nearest value that fits. No flag changes that, so
the conversion tests in `tests/test_runtime.c` run on armel only. To check that a run meets no
such conversion, build it with `-fsanitize=float-cast-overflow -fsanitize-undefined-trap-on-error`
added to `FW_CFLAGS` in the Makefile (`shift-exponent` in the same list catches a shift by 32 or
more, which also differs): a run that ends with no trap met none. Comparing a run's trace with
the armel build's checks it too.

## ST's StdPeriph library

The firmware includes headers from ST's StdPeriph library V3.5.0, which is not in this
repository. I get it as described in `docs/development/toolchains.md` at the repository root,
and `run.sh` looks for it in this order: the `STDPERIPH35` environment variable, the
`stdperiph35` key in `toolchain.local.toml` in this folder (for example
`stdperiph35 = "~/toolchains/stdperiph35"`), `~/toolchains/stdperiph35`, and last
`inverters/gen3-lv/a316/lib/stdperiph35` in this tree, where that document puts it. Only the
headers are used; ST's `.c` files are not compiled.
