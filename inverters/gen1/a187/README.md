# Gen 1 hybrid inverter: ARM firmware A187

A187 is the ARM half of the Gen 1 hybrid inverter's firmware 187. The DSP half, D187, is in
[`../d187`](../d187). A187 rebuilds byte for byte from C, two assembly files and Keil's own C library,
both piece by piece and in one armlink run. No original bytes are used as blobs. Nothing has been
flashed.

| Supplied by | Bytes |
| --- | ---: |
| Proved source | 109,352 |
| C library members | 1,208 |
| Region table and compressed initial RAM, made by armlink | 256 |
| Alignment padding | 8 |
| Original-byte blobs | 0 |

The file is `ARMStore.bin`: a 4-byte header (version 187, magic 0x5566), then an STM32 image at
0x08014000 with the stack pointer 0x20008DC8 and the reset handler at 0x080253D4.

The source started from the Gen 2 inverter's [A922](../../gen2-lv/a922/README.md), which itself
started from the Gen 3 LV inverter's A316. Of the 438 functions built from C, 361 are A922's
unchanged, 70 are edited and 7 are new; 15 of A922's are gone. The compiler, library, flags and
scheduler are the same. Notes in the source that name a file under `a316/docs` mean the
[A316 documents](../../gen3-lv/a316/docs/findings.md). They were written for A316, so check
anything specific against this source.

## What differs from A922

All of this is read from the source. None of it has been seen on an inverter.

### Structure

- **Tasks:** there are seven, not eight. The meter task is gone, so the tasks from `task_monitor`
  on have one number less (`application_startup.c`).
- **RS485:** the energy meters and the Modbus slave share USART3, with the driver enable on PB2.
  `task_modbus_rs485` is the meters' master and the slave at once. A frame that starts with 1 or 2
  is taken as a meter's answer, so the inverter does not answer those two addresses on this port.
  USART2 is not set up.
- **Meters:** at most two (HR7 is 0 to 2). `meter_dir_judge_single` and `meter_dir_judge_dual` find
  out whether a meter is wired backwards and set its bit in HR48 or HR49. The single version counts
  readings above 1000 in one counter and tests the other, so it can turn a meter round but never
  finishes the check.
- **EEPROM blocks:** the settings are 0xC9 bytes, the gains 0x38 and the energy counters 0x7D. There
  are 16 grid codes, not 29.
- **Indicators:** the panel uses PB12 to PB15, PC6 and PC7, and there is a meter LED on PA4. PB14 and
  PB15 follow the sign of the grid power (`ct_power`): PB14 is on while the house exports and PB15
  while it imports. They do not show whether the battery charges.
- **PB5:** it follows `output_enabled`. It is steady high for 20 passes and then high for two out of
  three TIM3 interrupts. A922 calls it the buzzer. The pattern fits a relay coil better, but the code
  does not say what is on the pin (`inv_output_enable_ctrl`).

### Modbus (`comm/modbus_slave.c`)

- **Addresses:** the slave answers HR30's address, 0 and 0x30 to 0x37. The meter addresses 1 to 8,
  the fixed address 0x11 and function 0x16 are gone.
- **Reads:** the holding registers stop at HR359. There is no remote control view at HR480 and the
  calibration registers can be written but not read. A read that starts at HR360 or above uses an
  uninitialised length, as reads in A922's gaps do.
- **Missing settings:** HR104, HR319 to 321, 326 to 328, 330, 332, 351 to 353, 481 to 495, 512, 515,
  4000, 4102, 4103 and 4380 to 4385 are refused. That includes the remote battery power mode (HR494
  and HR495).
- **HR300 to 317 and the gains:** a write changes RAM but does not mark the EEPROM block for saving.
  The value lasts past a restart only when something else saves that block first.
- **HR63 to 70 and HR71 to 78:** these two sets act on the opposite settings fields from A922
  (`settings.h`, `grid_load_country_limits`).
- **HR4109 to 4114:** new writes that set the battery energy counters.
- **HR48 and HR49:** the limit is 0x11, and a write no longer swaps the day-start counters.
  0xAA starts the automatic direction check again.
- **HR110 and HR114 on the DSP link:** they are in each other's place on pages 0 and 4
  (`dsp_link.c`).
- **HR50 changes HR121:** a write of HR50 also sets HR121 to 0, by function 6 and function 16. HR121
  matters only for grid code 4, where 0 leaves only the outer frequency limits active in D187.
- **HR129:** at 1, the default, writes of HR51, HR52, HR122 and HR130 to HR137 are saved. At 0 they
  stay in RAM.

### Settings that do nothing in D187

A187 takes these registers and sends them, or keeps them, but D187 does not act on them
(`../d187/src/app/comm/`):

- **HR33, HR128 and HR177:** D187 skips the bytes. HR311 is never sent.
- **HR312:** D187 stores it and never reads it.
- **HR317 (EPS enable):** D187 reads the bit and then decides by its own checks alone.
- **HR130, HR132, HR134 and HR136:** the loads of the four power factor points are skipped. The power
  factors in HR131, HR133, HR135 and HR137 are used.
- **The calibration offsets (HR4354 to HR4378) and the gain in HR4106:** D187 uses only the other
  eight gains.

D187 never sends fault codes 25, 30 and 31 (in D452 they mean grid lost, grid voltage and grid
frequency), so the wait for them in `scheduler_periodic_update` never runs with it.

### Control

- **Energy counters:** saved every 43,200 passes (6 hours), not every 2,400. A new day only marks
  the block for saving. The grid energy comes from the CT power.
- **Demand response (`drm_mode_eval`):** the limits are 2, 48 and 73 %, with a ramp of 3 % a call for
  DRM4 and of 1 % a call below 4 %. It runs for grid codes 3 and 8, but the DSP link uses the limit
  for code 3 only.
- **HR53:** the output is off whenever HR53 is 0 (`inv_output_enable_ctrl`).
- **Battery type (HR58):** `batt_auto_judge_type` is called here, so the automatic choice works.
- **Calibration release:** HR175 clears after 300 page 4 frames with `batt_voltage` above 540 and
  `batt_current` above 1000. A922 tests for 48.00 V. In the 0.01 V unit used elsewhere, 540 is only
  5.40 V, so in effect the current decides.
- **Pack records (`bms_poll`):** cleared after 2,000 passes without a BMS. A negative pack current is
  not stored, and IR95, the current of a pack, always reads 0.
- **Battery limits:** the BMS limits from DSP page 5 are used only while that page is valid.
- **Factory reset:** the save finishes and is not repeated. The endless save read from A922's source
  is not possible here (`task_monitor`).
- **Line resistance check:** `batt_line_resistance_check` is new, but nothing calls it.

### USB stick updates (`usb/usbh_usr.c`)

- A DSP or ARM image is taken whenever its version differs. A922 also wants the same hundreds, so it
  refuses an image for another inverter generation. **A187 does not refuse one.**
- A battery image is relayed without looking at HR46.
- With `MSN.txt` on the stick, each image file that is not taken is deleted by itself.

## Rebuilding

The firmware is not in `firmware/manifest.toml`, so there is nothing to fetch. Put your own copy of
the file at `firmware/gen1/A187_ARMStore.bin` with the image's Intel HEX form beside it as
`A187.hex`. `docs/rebuild.json` has the hash of the bin.

```
python3 tools/check_map.py
python3 tools/gate.py
python3 tools/gate.py --whole
```

Run these from this directory with a Python that has Exhume's dependencies. The settings are the
same as A922's: see `toolchain.example.toml` and the
[toolchain page](../../../docs/development/toolchains.md). `--whole` needs a licensed MDK and says
SKIPPED without one. `docs/rebuild.json` records the hashes of the last proof.

`tools/gate.py` differs from A922's in two places. The RAM blocks are linked with 4-byte alignment,
because the C library's work area is at 0x20007064 here. A piece that would pass MDK-Lite's limit
is cut once more.

`map/functions.tsv` and `map/data.tsv` list every function and global with its address.
`map/names.tsv` records where each name comes from, at A187's addresses; its `old` column keeps the
placeholder name from the first extraction, which for most rows was A316's. `map/filenames.tsv`
does the same for the files.

## Names

The settings and link fields that only the DSP explains are named after D187's use of them, and
`settings.h` keeps the register number beside each. These still have a neutral name because neither
half shows a meaning:

- `hr31` (HR31 and HR32), `hr128`, `hr167`, `hr177`, `hr311`, `hr312`, `f74`, `fA7`, and `gain_hr4106`
  with `offset_hr4363`.
- Seven link fields, `dsp_p1_b21`, `dsp_p2_w12`, `dsp_p2_w14`, `dsp_p3_w03`, `dsp_p3_w05`, `dsp_p3_w07`
  and `dsp_p3_b19`, and the words `dsp_fault_data1` and `dsp_fault_data2`: D187 always sends 0.
- The 15 globals that have an address for a name. The firmware never uses them, or only clears them.
- The grid codes other than 4 (Italy, from D187's CEI 0-21 test) and the fault codes 25, 30 and 31.
