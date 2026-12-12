# LV battery BMS simulator

This folder will hold a simulator that runs the decompiled BMS firmware of the GivEnergy LV
battery (versions 3020 and 3022) on a computer. It compiles the unchanged C source in
`../bms-3020/src` and `../bms-3022/src` with GCC for 32-bit ARM Linux with the soft-float calling
convention (Debian armel), and runs it under qemu in Docker. RAM and the peripheral registers sit
at their real addresses, so the firmware's names and pointer arithmetic work as on the battery.

At this stage the build compiles every firmware unit, writes the RAM layout and links, and lists
what the host side still has to provide. `host/memory.c` does the chip's start-up copy of the
`initial_ram_*` arrays into RAM, and `host/runtime.c` makes a division by zero give 0, as armcc's
library does. GCC's own float to integer conversions already saturate as armcc's do (NaN gives
0), so I do not replace them. Nothing in `src/` is ever changed: `make check` fails if
it is.

## Running it

I run everything through `run.sh`, which starts the `bmssim-armel` container (built from the
`Dockerfile` on first use) with the forgiv tree mounted read-only and only `build/` writable:

    ./run.sh make VERSION=3020 build    # gives build/3020/bmssim and build/3020/unresolved.txt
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
