# Hybrid Gen1 inverter

Three versions of the Gen1 inverter's firmware, each with an ARM half (settings, schedules, Modbus) and a
DSP half (power stage, grid protection, battery link).

| Version | Source | Units, by GivEnergy's release notes |
| --- | --- | --- |
| 187 | [A187](a187/README.md), [D187](d187/README.md) | later units, made after week 10 of 2022 |
| 451/452 | [A451](a451/README.md), [D452](d452/README.md) | the 4xx series, for the older units |
| 453/452 | [A453](a453/README.md), [D452](d452/README.md) | the 4xx series again: 451 with Real Time Control (HR166) |

## Do not flash any of this

**187 and the 4xx series are for different hardware and cannot be swapped.** GivEnergy did not offer the 1xx
firmware on older units unless the transformer was confirmed to be compatible. The two DSP programs
are written differently and have different PV current and voltage limits. The wrong firmware could damage the
inverter or leave it unable to start.

A USB update does not protect against this: A187, A451 and A453 do not refuse an image for another inverter
generation. D452's file also holds no boot loader, so it cannot start on an erased chip.

The source is here to be read. I have rebuilt the original images to prove that it is right, and have
flashed nothing. The behaviour in the READMEs is read from the source and has not been seen on an inverter.

## Firmware images

No images are included, and `tools/fetch_firmware.py` does not fetch these. To run a gate you need your
own copy of the file, at this path from the repository root:

| File | sha256 |
| --- | --- |
| `firmware/gen1/A187_ARMStore.bin` | `ab5754b473bf744dd0b63716f1298f2563c2d36776c95da5e17d069358fdd346` |
| `firmware/gen1/D187_DSPStore.bin` | `aaba43e385c88d1874a16920558770e9961a3e8283b364258d6685c261590035` |
| `firmware/gen1/A451_ARMStore.bin` | `b22d2c5c345705c4bc7a3bb9d28f292e5ac459a4a30987705238647a3750a903` |
| `firmware/gen1/A453_ARMStore.bin` | `342bb72d2cf0072097e4192c4161e12ab94a1918e097e9c891594a8c866b61fc` |
| `firmware/gen1/D452_DSPStore.bin` | `5ac3c3f6d5b23b19f61fcbfd96dcd8ac12df6a66a2073cdeb904599a694027e6` |

The first word of each file is its version. Check it, because packages are not always named after what
they hold. The ARM gates also need the Intel HEX form: see each ARM README.
