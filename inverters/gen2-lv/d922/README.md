# Gen 2 hybrid inverter: DSP firmware D922

D922 is the DSP half of the Gen 2 hybrid inverter's firmware 922 (2 September 2025). It rebuilds
word for word from C, six assembly support files and TI's runtime library, with the native
lnk2000 18.12.8 and with the original 16.9.6 linker. No original words are used as blobs. Nothing
has been flashed.

| Supplied by | Words |
| --- | ---: |
| Proved source | 48,427 |
| Runtime library | 1,240 |
| Linker initialization terminator | 2 |
| Erased-flash fill | 15,867 |
| Original-word blobs | 0 |

The source started from the Gen 3 LV inverter's [D319](../../gen3-lv/d319/README.md), which is a
close relative: the compiler, library, flags, file layout and most of the code are the same. The
[Gen 3 LV pages](../../gen3-lv/README.md) describe the subsystems, but check anything specific
against this source.

## What differs from D319

- **BMS link:** `bms_link.c` needed no change. The polls, the reply parsing and the current limit
  tapers are the same code.
- **Loss of grid:** the running grid states (5 and 6) stop and go to idle, and backup power starts
  from there. D319 switches the running bridge straight to backup.
- **Leaving backup power:** states 7 and 8 do not clear relay c themselves when the run mode ends.
- **SoC floor latch:** it sets on the first pass with a force charge or no discharge block. D319
  waits for more than 50 passes.
- **Battery power target:** settings page 4 has no separate target in bytes 29 and 30. The import
  current limit uses the header setpoint.
- **Isolated DC-DC stage:** PWM period 2143 counts (21 kHz) against 2343 (19.2 kHz), full duty 965
  against 1054.
- **PV current:** 13 A per input against 15 A; the PV power limiter works from 16 A against 18 A.
- **Temperature limits:** heatsink 88 and 82 degrees against 93 and 87. The charger has the same
  88 and 82 in the 5 kW preset, and 80 and 75 in the smaller ones.
- **Grid voltage window check:** `avg_win_step` has no 2 second settling time and does not restart
  after a failed check.
- **Telemetry page 1:** the grid voltage and frequency fields do not look at the relay c
  flag (`eps_active`, 0xC036), only at the state and the grid fault bit.

## Rebuilding

```
python3 ../../../tools/fetch_firmware.py --only gen2-lv-922
python3 tools/coverage.py
python3 tools/gate.py --native
python3 tools/gate.py
```

Run these from this directory. The settings are the same as D319's: see `toolchain.example.toml`
and the [toolchain page](../../../docs/development/toolchains.md). `docs/rebuild.json` records the
hashes of the last proof. `map/functions.tsv` and `map/data.tsv` list every
function and global with its address. `map/names.tsv` records where each name comes from, at D922's
addresses; its `old` column keeps the placeholder name from the first extraction, which was a Gen 3
one. `map/filenames.tsv` does the same for the files.
