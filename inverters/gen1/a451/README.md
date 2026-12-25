# Gen 1 hybrid inverter: ARM firmware A451

A451 is the ARM half of the Gen 1 hybrid inverter's firmware 451. The DSP half, D452, is in
[`../d452`](../d452). A451 rebuilds byte for byte from C, two assembly files and Keil's own C library,
both piece by piece and in one armlink run. No original bytes are used as blobs. Nothing has been
flashed.

| Supplied by | Bytes |
| --- | ---: |
| Proved source | 100,018 |
| C library members | 1,208 |
| Region table and compressed initial RAM, made by armlink | 260 |
| Alignment padding | 6 |
| Original-byte blobs | 0 |

The file is `ARMStore.bin`: a 4-byte header (version 451, magic 0x5566), then an STM32 image at
0x08014000 with the stack pointer 0x20008DB0 and the reset handler at 0x08022FDC.

The source started from [A187](../a187/README.md), the same inverter's firmware 187. Of the 438
functions built from C, 404 are A187's unchanged apart from addresses, 32 are edited and 2 are new;
3 of A187's are gone. The compiler, library, flags and scheduler are the same. Notes in the source
that name a file under `a316/docs` mean the
[A316 documents](../../gen3-lv/a316/docs/findings.md). They were written for A316, so check
anything specific against this source.

## What differs from A187

All of this is read from the source. None of it has been seen on an inverter. "A pass" is one run of
the task named.

### Modbus (`comm/modbus_slave.c`)

- **Bad CRC accepted over USB:** `modbus_slave_process` compares the CRC of a request from the
  dongle, then sets the result to "good" whatever it was. So a damaged request is carried out,
  writes included. The RS485 port still refuses a wrong CRC.
- **No function 0x10:** `modbus_fc16_write_regs` is gone. Each write is a single register.
- **Addresses on RS485:** the receiver takes 0x32 to 0x37 but not 0x31.
- **Reads:** the holding registers stop at HR179, and HR146 to 179 always read 0, so HR162 to 179
  can be written but not read back. A read that starts at HR180 or above uses an uninitialised
  length. A187 has the same fault from HR360.
- **Missing settings:** HR101, HR102, HR166, HR300 to 318 and HR329 are refused. With HR166 gone
  there is no way to write battery settings to RAM only: each accepted write is saved.
- **HR126 and HR168 to 171:** A187 accepts these and stores nothing. Here HR126 is saved and goes to
  the DSP on page 0. HR168 is this inverter's
  phase and HR169 to 171 take another inverter's fault code and power (see the balance limit below).
- **HR50:** saved only while HR129 is 1. A187 saves it unless HR166 is set.
- **HR23 to 25:** the DSP addresses allowed are 0x8000 to 0xC000, not 0xC000 to 0xE000.
- **Input registers:** the DSP fault words (IR217 to 224) are not served, and slave 0x31 returns
  zeros where A187 has the BMS limits (IR62 and 63).
- **IR87 of a pack:** `modbus_fill_battery_regs` clears byte 55 of the buffer where byte 95 is
  meant. So the low byte of the design capacity in IR86/87 always reads 0. IR101/102 have it whole.
- **Meters:** polled every 10 passes, not 40. The link counts as lost after 60,000 passes
  (5 minutes) without an answer, not 2,000 (10 seconds).

### Charge and discharge (`control/scheduler.c`)

- **Charge target:** with HR20 set, `sched_charge_slots_eval` stops the charge slot at HR116 itself.
  A slot within one day stops at HR116 - 1. A slot past midnight stops at HR116 and needs HR27 = 1.
- **Lithium at 0 %:** `charge_target_window_eval` is new. After 60 s at SOC 0 it forces charging
  until the SOC is 5 % or more, whatever the slots say. It also works out a charge window from
  01:00 to 05:59, but nothing reads the result.
- **Eco discharge:** `batt_night_recovery_charge` also sets `discharge_active` outside the slots,
  with HR27 = 1. It starts after 15 s with the SOC above the reserve, the battery above HR97 and the
  load above the PV power, and stops after 15 s
  with one of the first two gone or the PV power more than 1,500 above the load.
- **Three-phase balance:** `phase_balance_limit` is new. With grid code 7 and HR168 at 1 to 3, it
  lowers the output limit sent to the DSP when two phases differ by more than 43,000 (4.3 kW if the
  unit is 0.1 W). It passes two of the three powers through 16 bits, so larger ones are compared
  wrongly. It also raises a flag when this inverter should report its own power, but nothing in
  this image reads that flag.
- **Forced battery state (HR329):** gone.
- **Line resistance check:** `batt_line_resistance_check` is still never called.

### DSP link (`comm/dsp_link.c`)

- **Frame:** bytes 3 to 6 carry the CT power as 32 bits. A187 sends the power rate, a battery state
  and a setpoint there. There are 7 settings pages, not 8, and 6 telemetry pages, not 7.
- **Grid voltage check:** `dsp_link_settle_tick` compares the DSP's grid voltage with the ARM's own
  reading during the first 500 calls. More than 1,000 apart for 200 calls sets fault bit 0x100.
- **Calibration request (HR175):** sent only while a PV input is at 1,550 (155.0 V) or more, and not
  cleared after a number of frames as in A187.
- **BMS limits:** the charge and discharge limits on telemetry page 5 are not read.
- **HR110 and HR114:** page 0 carries the balance limit where A187 has HR110. HR114 is on page 4.

### Status, battery data and settings

- **Aux link fault (`fault_check_mode`):** the loss of the auxiliary MCU's link sets run mode 3, like
  any other fault. A187 ignores that one.
- **SOC (`task_monitor`):** reads 0 at charge status 7 for lithium too, not only for lead acid.
- **Status LED 1 (`led_status_update`):** does not blink at a low SOC.
- **Pack records (`bms_poll`):** one request every 400 passes, not 500. A negative MOS temperature,
  and a negative highest or lowest cell temperature, is not stored, so the old value stays.
- **Settings block:** 0xA9 bytes, not 0xC9. HR179 defaults to 1 and HR115 to 0
  (`cfg_load_defaults`).
- **Grid limits (`board.c`):** the tables differ for some grid codes, and the 10-minute voltage limit
  (HR83) has its own value per code. A187 has 2,530 for all.

### USB

- **Dongle that stops taking data (`CDC_SendData`):** A187 writes 5,000 to `usb_cdc_timer`, which
  restarts the USB port. Here only the low byte is written, so the timer becomes 136 when it was
  below 256 and the port is not restarted by this.
- **Stuck line check:** `usbh_line_state_stuck` and `usbh_read_line_state` are gone.
- **Update files (`usb/usbh_usr.c`):** as in A187, a DSP or ARM image is taken whenever its version
  differs. **A451 does not refuse an image for another inverter generation.**

## Rebuilding

The firmware is not in `firmware/manifest.toml`, so there is nothing to fetch. Put your own copy of
the file at `firmware/gen1/A451_ARMStore.bin` with the image's Intel HEX form beside it as
`A451.hex`. `docs/rebuild.json` has the hash of the bin.

```
python3 tools/check_map.py
python3 tools/gate.py
python3 tools/gate.py --whole
```

Run these from this directory with a Python that has Exhume's dependencies. The settings are the
same as A187's: see `toolchain.example.toml` and the
[toolchain page](../../../docs/development/toolchains.md). `--whole` needs a licensed MDK and says
SKIPPED without one. `docs/rebuild.json` records the hashes of the last proof.

As for A187, `tools/gate.py` links the RAM blocks with 4-byte alignment, because the C library's work
area is at 0x20007050 here.

`map/functions.tsv` and `map/data.tsv` list every function and global with its address.
`map/names.tsv` records where each name comes from, at A451's addresses. Its `old` column keeps the
placeholder name from an earlier extraction: A316's for most rows, A187's for some, and A451's own
for the rows that are new here. `map/filenames.tsv` does the same for the files. The globals that
still have an address for a name are ones the firmware never uses, or only clears.
