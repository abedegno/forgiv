# Gen 1 hybrid inverter: ARM firmware A453

A453 is the ARM half of the Gen 1 hybrid inverter's firmware 453. It is for the older 4xx hardware,
not for the later units that 187 is for: see the [overview](../README.md) before anything else. Its DSP
half is D452, in [`../d452`](../d452). A453 rebuilds byte for byte from C, two assembly files and Keil's
own C library, both piece by piece and in one armlink run. No original bytes are used as blobs. Nothing
has been flashed.

| Supplied by | Bytes |
| --- | ---: |
| Proved source | 99,608 |
| C library members | 1,208 |
| Region table and compressed initial RAM, made by armlink | 260 |
| Alignment padding | 8 |
| Original-byte blobs | 0 |

The file is `ARMStore.bin`: a 4-byte header (version 453, magic 0x5566), then an STM32 image at
0x08014000 with the stack pointer 0x20008DB8 and the reset handler at 0x08022DC4.

The source started from [A451](../a451/README.md). Of A451's 438 functions built from C, 431 are
unchanged apart from addresses and the name of one settings field, 6 are edited and 1 is gone. 2 are
new here, and both are the same as A187's. The compiler, library, flags and scheduler are the same.
Notes in the source that name a file under `a316/docs` mean the
[A316 documents](../../gen3-lv/a316/docs/findings.md). They were written for A316, so check
anything specific against this source.

## What differs from A451

This is every difference. All of it is read from the source. None of it has been seen on an inverter.

| Function | File | Change |
| --- | --- | --- |
| `modbus_fc06_write_reg` | `comm/modbus_slave.c` | HR166 added, 13 writes depend on it, HR168 and HR171 store nothing |
| `modbus_fc03_read_holding` | `comm/modbus_slave.c` | version 453 in HR21, HR166 can be read |
| `phase_balance_limit` | `control/scheduler.c` | gone |
| `task_schedule` | `control/scheduler.c` | no longer calls it |
| `batt_line_resistance_check` | `control/scheduler.c` | sets HR179 to 0 first; still never called |
| `usbh_line_state_stuck`, `usbh_read_line_state` | `usb_host/core/usbh_core.c` | new, as in A187 |
| `USBH_Process` | `usb_host/core/usbh_core.c` | calls the stuck line check |
| `USBH_USR_MSC_Application` | `usb/usbh_usr.c` | acts on its result |

One initial value differs as well: `phase_power_limit` starts at 100, not 46.

### Real Time Control (HR166)

GivEnergy's release notes call this Real Time Control Logic. While HR166 is not 0, a write of these 13
registers changes the setting in RAM, and so takes effect, but is not saved to the EEPROM:

| Register | Setting |
| --- | --- |
| HR20 | charge target on or off |
| HR27 | battery power mode |
| HR50 | active power rate (this also sets HR121 to 0, as before) |
| HR56, HR57 | discharge slot 1, start and end |
| HR59 | discharge on or off |
| HR94, HR95 | charge slot, start and end |
| HR96 | charge on or off |
| HR110 | battery reserve |
| HR111, HR112 | battery charge and discharge limits |
| HR116 | charge target SOC |

- **Still saved:** every other register that A451 saves. That includes **discharge slot 2 (HR44 and
  HR45)**, the calibration (HR29), the DSP's minimum reserve (HR114), the night charge time (HR108) and
  HR166 itself. HR51, HR52, HR122 and HR130 to 137 follow HR129, not HR166.
- **A later save takes the RAM values too:** the settings are one EEPROM block, saved whole. When
  anything else marks that block, the present values of the 13 registers go with it. This can be a
  write of another setting, a write of HR166, a step of the calibration, a change of battery type found
  by `batt_auto_judge_type`, or a change found by the CT or meter direction check. So HR166 = 1 saves
  EEPROM writes, but it does not promise that the old values come back after a restart.
- **Turning it off keeps the present values:** writing HR166 = 0 saves the block as it is.
- **Values:** 0 or 1. The default is 0. Writing the value that HR166 already has gets the error reply, so
  a controller that sets it again and again should not take that error as a failure.
- **HR50:** now follows HR166 alone. In A451 it is saved only while HR129 is 1.
- **After an update from A451:** HR166 uses the byte where A451 keeps HR168 (+0x72), and the block and its
  layout version are otherwise the same. An inverter with HR168 at 1 to 3 would start A453 with that
  number in HR166, which counts as on.

A187 has the same register and also applies it to function 0x10 and to HR318. A453, like A451, has neither.

### Three-phase balance

- `phase_balance_limit` is gone, so inverters on three phases are no longer kept in balance by HR168 to
  171. `phase_power_limit` still goes to D452 on page 0, but it is always 100 %.
- HR168 still takes 0 to 3 and refuses more, but stores nothing. HR169 and HR170 fill RAM that nothing
  uses. HR171 is accepted and dropped.
- `max3_u32` stays in the image without a caller.

### USB

- **Stuck line check:** when the USB line state has not changed for 1,000 passes of the host's class
  state, A453 sends the dongle its line coding again. A451 does this once per connection.

### Reads and HR179

- **Reads:** HR166 can be read. The rest of HR146 to 179 still reads 0.
- **HR179:** still accepted and saved. The only function that uses it would clear it first, and nothing
  calls that function.

## What is the same as in A451

Everything else in [A451's README](../a451/README.md) holds here too, its section on what the settings do
in D452 included. Some points that matter to a user of the registers:

- a request with a bad CRC is accepted over USB;
- there is no function 0x10;
- HR101, HR102, HR300 to 318 and HR329 are refused;
- **A453 does not refuse an image for another inverter generation.** A DSP or ARM file on a USB stick is
  taken whenever its version differs.

## Names

The names are A451's, and `ram_only_writes` for HR166 is A187's. These still have a neutral name because
neither half shows a meaning: `hr31` (HR31 and HR32), `hr121`, `hr124_value`, `hr167`, `f74`, `f75`, the
four spare pairs `gain_24` to `offset_36`, and 19 globals that have an address for a name: 17 are written
but never read, and 2 are never used. HR168 to 171 keep the names of their use in A451, because A453
shows none. The other grid codes than 4 stay numbers.

## Rebuilding

The firmware is not in `firmware/manifest.toml`, so there is nothing to fetch. Put your own copy of
the file at `firmware/gen1/A453_ARMStore.bin` with the image's Intel HEX form beside it as
`A453.hex`. `docs/rebuild.json` has the hash of the bin.

```
python3 tools/check_map.py
python3 tools/gate.py
python3 tools/gate.py --whole
```

Run these from this directory with a Python that has Exhume's dependencies. The settings are the
same as A451's: see `toolchain.example.toml` and the
[toolchain page](../../../docs/development/toolchains.md). `--whole` needs a licensed MDK and says
SKIPPED without one. `docs/rebuild.json` records the hashes of the last proof.

As for A451, `tools/gate.py` links the RAM blocks with 4-byte alignment, because the C library's work
area is at 0x20007054 here.

`map/functions.tsv` and `map/data.tsv` list every function and global with its address.
`map/names.tsv` records where each name comes from, at A453's addresses. Its `old` column keeps the
placeholder name from an earlier extraction, as in A451. `map/filenames.tsv` does the same for the files.
