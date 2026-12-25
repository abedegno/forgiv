# Gen 2 hybrid inverter: ARM firmware A922

A922 is the ARM half of the Gen 2 hybrid inverter's firmware 922 (2 September 2025); the DSP half
is [D922](../d922/README.md). It rebuilds byte for byte from C, two assembly files and Keil's own
C library, both piece by piece and in one armlink run. No original bytes are used as blobs.
Nothing has been flashed.

| Supplied by | Bytes |
| --- | ---: |
| Proved source | 124,738 |
| C library members | 1,208 |
| Region table and compressed initial RAM, made by armlink | 248 |
| Alignment padding | 10 |
| Original-byte blobs | 0 |

The file is `ARMStore.bin`: a 4-byte header (version 922, magic 0x5566), then an STM32 image at
0x08014000 with the stack pointer 0x2000A1F8 and the reset handler at 0x08028BFC.

The source started from the Gen 3 LV inverter's [A316](../../gen3-lv/a316/README.md), and the
compiler, library, flags, scheduler and most of the code are the same. Notes in the source that
name a file under `a316/docs` mean the
[A316 documents](../../gen3-lv/a316/docs/findings.md). They were written for A316, so check
anything specific against this source.

## What differs from A316

- **Settings storage:** the EEPROM holds four blocks: settings, gains with the fault log, the event
  log and the energy counters. A316's blocks 6 to 8 do not exist. The settings block is 0xD7 bytes.
- **Time slots:** one charge slot (HR94/95) and two discharge slots (HR56/57 and HR44/45), with no
  SoC target for each slot. The extra slots (HR230, HR240 to 299), the half-hour tables (HR322 to
  325, HR360 to 479) and HR180 to 186 and HR331 are refused on write and read as zero.
- **Slots of no length:** a slot whose start and end are equal is active for that one minute. A slot
  left at 00:00 to 00:00 is therefore active at 00:00 while its enable is set. A319 leaves such a
  slot out.
- **Battery mode sent to the DSP:** with HR110 = 100 % and HR27 = 1, the mode is 1 inside the
  discharge slots and 0 outside them. A 4 % stop SoC is worked out for those slots, but nothing
  reads it; the DSP is always sent HR110.
- **HR104:** a request flag for the BMS, sent to the DSP as bit 11 of HR102 and cleared by the DSP's
  answer. A319 has it too, and A316 does not.
- **Saving after a grid code change or factory reset:** the ARM still marks A316's block 6 for saving,
  and nothing clears that mark here. From the source, it writes the settings and energy blocks again
  and again until the DSP resets the board, about 15 seconds later. This has not been seen on an
  inverter.
- **HR124 and HR494:** kept in RAM only, so a restart clears them.
- **Pack records:** the current has no range check, two more fields are stored, and the DSP's
  battery fault bit clears all six records. While it is set, the two energy totals in the pack
  registers read as zero.
- **Calibration release:** HR175 clears when the battery voltage is above 48.00 V.
- **External device at 0x11:** the RS485 code for it, and its registers HR202 to 231, are absent.
- **Auxiliary MCU link:** the demand response inputs arrive only in the capture's last word, not in
  the page header.
- **HR51 and HR167:** a single write accepts HR51 up to 50, not 60, and HR167 can be written only by
  a single write. A multiple write does not check the range of HR168 or HR494.

## Rebuilding

```
python3 ../../../tools/fetch_firmware.py --only gen2-lv-922
python3 tools/check_map.py
python3 tools/gate.py
python3 tools/gate.py --whole
```

Run these from this directory with a Python that has Exhume's dependencies. The settings are the
same as A316's: see `toolchain.example.toml` and the
[toolchain page](../../../docs/development/toolchains.md). `--whole` needs a licensed MDK and says
SKIPPED without one. `docs/rebuild.json` records the hashes of the last proof. 
`map/functions.tsv` and `map/data.tsv` list every function and global with its address.
`map/names.tsv` records where each name comes from, at A922's addresses; its `old` column keeps
the placeholder name from the first extraction, which for most rows was A316's. `map/filenames.tsv`
does the same for the files. Eighteen globals still have an address for a name, because the
firmware only ever clears them.
