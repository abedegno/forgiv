# Gen 1 hybrid inverter: DSP firmware D187

D187 is the DSP half of the Gen 1 hybrid inverter's firmware 187, for a TI C2000 F2806x. The ARM half
is [A187](../a187/README.md). D187 rebuilds word for word from C, a few assembly support files and TI's
runtime library. No original words are used as blobs. Nothing has been flashed, and everything below
is read from the source: none of it has been seen on an inverter.

| Supplied by | Words |
| --- | ---: |
| Proved source | 48,984 |
| Runtime library | 939 |
| Linker initialization terminator | 2 |
| Erased-flash fill | 15,611 |
| Original-word blobs | 0 |

The structure is that of the Gen 2 inverter's [D922](../../gen2-lv/d922/README.md): the same tasks,
state machine, control library and files. Much of the application code differs in detail, so check
anything specific against this source.

## What differs from D922

### Build

- **Flags:** only the control library (`ac_ctrl`, `current_ctrl`, `island_detect`, `pi_ctrl`, `pid_inc`,
  `pid_pos`, `pll`) is built with plain `-O1`. Every other C file adds `-Ooff`. In D922 nearly
  everything is `-O1`. The compiler (16.9.6) and the library (15.12.3) are the same.
- **Files:** in D922 a few functions of the control loop have files of their own. Here the control loop
  is one file, `converter_ctrl.c`.

### Power stage

- **Isolated DC/DC stage:** the PWM period is 1666 counts (27 kHz) and the full duty 766. D922 has 2143
  and 965.
- **Ratings:** the battery rating (`rated_power`) is 2500 W in the presets of 3 kW and more. D922 has 3600 W
  from 3.6 kW up.
- **PV:** 13.5 A per input against 13 A. The over-voltage limit is 570 V against 545 V, and derating
  starts at 520 V against 480 V. The bus over-voltage limit is 580 V against 585 V.

### Grid

- **Grid codes:** 0 to 17, against 0 to 28.
- **Battery response to frequency and voltage:** `freq_response_it` works for grid code 4 only. D922's
  separate storage responses for other codes are not there.
- **Q(U) curve:** one limit (43.8 %) for every grid code. D922 has other limits for codes 3 and 19.
- **`grid_reconnect_check`, `grid_v_check` and `avg_win_step` of D922** have no equal here. `grid_in_range`
  compares the present voltage and frequency with the connect limits, for ten grid codes.

### Battery

- **BMS register 15:** `batt_power_setpoint` does not take a forced charge or discharge from it, and
  `bms_link.c` has no edge detection on it. D922 does both.
- **SoC floor:** when HR19 bit 12 or 13 comes on, `soc_floor` keeps the SoC of that moment as the floor
  until both bits are off. D922 does not.
- **Discharge block (`batt_blocks.no_discharge`):** sets on the first pass. D922 waits for 250.
- **Aging test:** none of D922's aging test modes.

## What changed from D189

The last DSP before D187 is D189, which shipped with ARM 193. The two DSP images were compared function by
function, with addresses masked; D189 itself is not rebuilt. 18 application functions differ. The changes
that alter behaviour:

- **Grid import current limit, new:** `grid_import_current_limit` (`grid/grid_support.c`) limits what the
  inverter draws from the grid, so that the inverter and the house together stay under HR101 amps (40 to 200,
  default 100). HR102 = 1 turns it on; the default is off. Settings page 7 of A187 brings both; ARM 193 has neither.
- **Battery calibration:** in a calibration the BMS limits are kept at 800 or more, and the target SoC and
  minimum SoC no longer stop the battery.
- **SoC margin:** the forced charge threshold is the SoC reserve less 3, not less 4.
- **BMS HR4:** `task6_bms_link` can write 1 to it, for HR201.

The battery's response to the meter did not change: the half step to each new meter value in
`batt_power_setpoint` is the same in D189, and the meter polling is the same in ARM 193. On the ARM side
A187 adds HR166: at 1, many settings writes stay in RAM and are not saved to the EEPROM. GivEnergy's release
notes call this Real Time Control Logic (RTCL) and also list the import limit and a BMS restart (the HR4
write) for 187. They give the faster response, compared with the 4xx series, to an earlier 1xx release.

## Things worth knowing

- **NTC check:** `ntc_temp_check` (`meas/dc_measure.c`) cannot trip, because it compares a constant, not a reading.
- **EPS DC offset:** `eps_dc_offset_trim` (`meas/ac_measure.c`) works out a correction but gives the
  controller 0.
- **Discharge command:** `batt_power_setpoint` (`power/power_limits.c`) limits the ARM's discharge
  command by the charge rating. The discharge rating, 300 W higher after settings page 7, is used
  for a forced discharge.
- **BMS limits in the short poll:** above BMS version 3010, `bms_parse_hr` (`battery/bms_link.c`) takes the
  current limits from HR26 and HR27. The short poll stops at HR25, so with `bms_full_poll` 0 those
  words would be the CRC and old buffer content. The version itself is only read in the full poll.
- **Relay C on ARM power:** `arm_power_check` (`meas/ac_measure.c`) switches relay C when the EPS power that
  the ARM measures is too high, switches it back twice after 1500 passes (30 s), then only after 180,000 (1 hour).
- **Q(U) curve:** in `q_of_u_curve` (`grid/grid_support.c`) the lower limit is the negative of an unsigned
  int, so it is 65098 and not -438. `limitf` applies it last, and every value of the active curve becomes 65098.
  The reactive current then goes to its cap, 0.8 of `grid_current_max`, always with the same sign. D922 negates a
  float and does not have this.
- **Grid code 4 (Italy):** between the inner and the outer high voltage limit, `grid_volt_protect` clears its count
  on every pass outside the auto test. In normal running only the ten minute mean trips there.
- **Residual current self test:** after two failures `rcmu_selftest` stays failed until a restart, and
  `state0_idle` starts no grid mode while the monitor is enabled.
- **Insulation test:** `pv_iso_check` faults on the fourth low result and never resets the count, so after a fault
  one more low result is enough until the next restart.
- **Off grid on the battery alone:** needs `eps_cfg.eps_allowed`, which settings page 7 sets unless a battery
  calibration, the EPS lock-out (`run_status.eps_locked_out`) or the low battery latch (`soc_flags.low_batt_latch`) is on.
- **No callers:** `volt_watt_limit_old`, `has_fast_fault` and some of the control library.
- **Memory read-back:** every answer to the ARM carries one word of DSP memory. The ARM picks its
  address on settings page 3, from 0xC000 to 0xE000.

## Rebuilding

```
python3 tools/coverage.py
python3 tools/gate.py --native
python3 tools/gate.py
```

Run these from this directory, with the image at `../../../firmware/gen1/D187_DSPStore.bin`. The settings
are in `toolchain.toml`; see `toolchain.example.toml` for local paths. `docs/rebuild.json` records the
hashes of the last proof. `map/functions.tsv` and `map/data.tsv` list every function and global with its
address, and `map/names.tsv` says what each name rests on. The names are descriptive, not GivEnergy's.
Struct members called `xNN` (NN is the offset) or `unusedN`, and bits called `bN`, have no use in this image, or
none that tells what they are; [HANDOFF.md](HANDOFF.md) lists them.

Before changing a file, read [HANDOFF.md](HANDOFF.md): the order of the variables depends on the
declarations.
