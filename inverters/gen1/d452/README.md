# Gen 1 hybrid inverter: DSP firmware D452

D452 is the DSP half of the Gen 1 hybrid inverter's stock firmware 451/452, for a TI C2000 F2806x. The
ARM half is [A451](../a451/README.md), or [A453](../a453/README.md), which came with the same DSP image. D452 rebuilds word for word from C, a few assembly support files
and TI's runtime library. No original words are used as blobs. Nothing has been flashed, and everything
below is read from the source: none of it has been seen on an inverter.

| Supplied by | Words |
| --- | ---: |
| Proved source | 43,096 |
| Runtime library | 643 |
| Linker initialization terminator | 2 |
| Erased-flash fill | 21,795 |
| Original-word blobs | 0 |

The boot loader is not in this image. Flash from 0x3F4000 to 0x3F7F7F is erased, while the reset vector
jumps to 0x3F52EA and an update to 0x3F5000, both inside it. The image therefore cannot start on an
erased chip. The boot loader's variables and their initial values are still there
(`src/boot/boot_vars.c`).

## What differs from D187

[D187](../d187/README.md) is for the later Gen 1 units and D452 for the older ones: the two must not be swapped
([why](../README.md)). It is another program. About 1,700 words of D187 are
found here: the scheduler, the serial drivers, TI's files and some helpers.

- **Arithmetic:** the control loops of D187 are floating point library calls (PI, PID, PLL). Here each
  loop is written out in integers in `control/converter_isr.c`, and the phase comes from counting 384
  PWM periods between zero crossings (ECAP1).
- **Battery power:** D187 takes in half of the meter's power at each new value from the ARM. For each new meter
  reading D452 moves the converter's current reference
  by a fixed step of 5, 10, 20 or 50 counts of about 0.01 A; the largest is for more than 500 W at the
  meter (`charge_i_ref_step` and `discharge_i_ref_step`, `battery/batt_task.c`). A large change of load
  therefore takes many readings.
- **BMS registers:** the short poll reads HR17 to HR25 in both. D187 can take current limits from HR26
  and HR27; D452 never uses them.
- **Settings:** pages 0 to 6, without D187's page 7. The word of DSP memory in each answer can come from
  0x8000 to 0xC000, not 0xC000 to 0xE000.
- **Ratings:** `model_limits_set` knows 3.6, 4.6 and 5 kW. Any other module code gets 3.6 kW.
- **PV:** 11 A per input against 13.5 A. The PV over-voltage limit is 580 V against 570 V, and derating
  by bus voltage starts at 550 V.
- **Build:** every C file has `-Ooff`, and the library is 16.9.6's own instead of 15.12.3's.

## Things worth knowing

- **Current limit from the BMS (HR25):** `task2` (`battery/batt_task.c`) applies it only to a lithium battery
  and only when HR109 is 1 or 2. With HR109 = 1 it limits charging only, with 2 also discharging.
  With HR109 = 0 it is read and not used. Other limits: capacity times HR111 or HR112, and 50 A. Outside
  discharge the limit is 10 A up to 48.00 V and from 56.50 V.
- **BMS silence:** after 60 s without a reply `task6` (`battery/bms_link.c`) sets `bms_present` to 0. The state
  of charge, HR25, the alarms and the count of good replies keep their last values, and `task2` goes on
  using them. With HR29 (`soc_force_adjust`) set, `bms_present` is not cleared either.
  With HR58 = 1, A451 answers `bms_present` 0 by switching the battery type to lead-acid (125 Ah, HR111 = 20);
  with HR58 = 0 nothing in either half reacts. D187 raises a battery fault instead.
- **Faults that stay until a restart:** the fifth overload with less than 10 minutes of running between them
  (`task2`); a leakage fault, because the code that clears it runs only while the inverter runs
  (`leak_check`, `grid/grid_ctrl.c`); a failed leakage self test; and the sensor fault, which three DC
  injection faults within 10 minutes also give (`dci_check`). The last three also clear when HR1
  switches the check off.
- **Over-frequency, grid code 7:** `freq_watt_update` derates from 50.20 to 51.50 Hz. Above 51.50 Hz it treats
  the frequency as back to normal and lets the limit rise again. Only the frequency trip then stops
  the inverter.
- **DC injection on grid:** `grid_period_isr` (`control/converter_isr.c`) sets `dci_done` to 0 instead of
  copying the sum. While grid periods are seen, `dci_mean` is therefore 0, and the running DC injection test
  (`dci_check`, `grid/grid_ctrl.c`), the DC trim and the value on telemetry page 3 have nothing to work with.
- **Overflow flags:** `grid_period_isr` and `ecap2_isr` read the capture overflow flag where they mean to
  clear it.
- **Ten-minute wait:** `connect_restart` (`util/util.c`) waits 600 s when `low_power_starts` is 3, but nothing in the
  image raises that counter.
- **Two versions:** telemetry page 1 sends 450 as a constant, page 3 sends the version word, 452.
- **HR201:** the request writes 1 to the BMS's HR4 (`battery/bms_link.c`). It does not set the length of the
  message, so the length of the request before it is used.
- **Lead-acid:** the BMS is still asked for HR0 to HR25, but only to set `bms_present`.
- **SoC calibration (HR29):** raises the charge voltage by 5 %, lowers the discharge limit to 86 % and
  holds the SoC between HR114 + 1 and 99 %. The over-voltage warning keeps the original limit.
- **Insulation test:** the two functions that would switch its relays are empty. The readings are still
  compared with the limits.
- **Off-grid change-over:** `ups_transfer` (`control/converter_isr.c`) moves to off-grid running when the
  grid voltage dips, if HR177 is 1. When the inverter already runs off grid and PV no longer holds the bus,
  the same path brings in the battery, whatever HR177 is (`ups_force`).
- **Disabled statements:** `converter_isr.c` has six `if (0)` blocks. The image has a jump over nothing at
  those places; the statement inside is a guess that gives the same words.

## Rebuilding

```
python3 tools/coverage.py
python3 tools/gate.py --native
python3 tools/gate.py
```

Run these from this directory, with the image at `../../../firmware/gen1/D452_DSPStore.bin`. The settings
are in `toolchain.toml`; see `toolchain.example.toml` for local paths. `docs/rebuild.json` records the
hashes of the last proof. `map/functions.tsv` and `map/data.tsv` list every function and global with its
address, and `map/names.tsv` says what each name rests on. The names are descriptive, not GivEnergy's.
Ten variables are still called `var_` and their address: the image writes them, or only clears them, and
nothing shows what they were for. Another 47 are called `unused_` and their address, because nothing in the
image refers to them.

The variables and constants are declared by subsystem in `src/include`: `settings.h` (what the ARM sends),
`faults.h`, `arm_link.h`, `bms_link.h`, `battery.h`, `converter.h`, `pv.h`, `grid.h`, `ups.h`, `meas.h`,
`run_state.h` and `util.h`. The comment after a variable is its evidence from `map/names.tsv`, and each
group of constants says where its meaning comes from. A comment that starts with `match:` marks code that
is only there to give the original words. All files include them through `globals.h`.

Before changing a file, read [HANDOFF.md](HANDOFF.md): the order of the variables depends on the
declarations.
