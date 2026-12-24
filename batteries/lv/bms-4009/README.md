# GivEnergy Gen 3 LV battery BMS 4009

The reconstructed sources reproduce the shipped `BMS_ARM.bin` byte for byte.
The rebuilt HEX also matches the supplied HEX.

## Verification

The strict verification gate matched all 86 compilation units at their firmware
addresses with Keil armcc 5.06u3 (MDK 5.21) and armasm for Cortex-M3. The default
C optimisation level is `-O1`. Individual files record their compiler options.

C and assembly account for 150,264 of the 157,702 image bytes. The build links
the runtime library and generates the region table, compressed initial RAM,
padding, package marker and CRC. No original firmware bytes are copied into
the rebuild. The gate verifies `soc.c`, `measurement_protection.c`, `usbh_usr.c`
and `board_peripherals.c` by placing their object sections at the original addresses.

| Package field | Value |
|---|---|
| BIN size | 157,706 bytes |
| Header | Version 4009, magic `0x5566` |
| Image load address | `0x08014000` |
| Initial stack pointer | `0x2000AA00` |
| Thumb reset entry | `0x0802FED1` |
| Final CRC bytes in file order | `9700f5a4` |
| BIN SHA-256 | `8b22dedf2930c923bf89cde8669560bfd29fa97ff7578e8c5c7cb4be2d27c2e0` |

## Source guide

- [Battery ASCII protocol](src/app/comm/ascii_protocol.c) handles battery commands.
  Its 12,868-byte `ascii_dispatch_command` is reconstructed in C.
- [Register protocol](src/app/comm/register_protocol.c) and
  [pack coordination](src/app/comm/pack_coordination.c) cover the register interface
  and communication between packs.
- [Measurement and protection](src/app/measurement/measurement_protection.c) and
  [state of charge](src/app/control/soc.c) contain the measurement and control logic.
- [USB library notes](src/lib/usb_vendor/README.md) describe the library version,
  configuration and changes. See the [repository notice](../../../NOTICE.md) for attribution.

The [4010 tree](../bms-4010/README.md) has the `inverter_protocols.c` file, which 4009
does not. It does not have the ASCII command dispatcher.

Several spellings of the dispatcher give the same bytes, so its local variable names and
the exact text of the commands that do nothing are my choice.

Like the [3022 tree](../bms-3022/README.md), this publication contains source and
documentation only. The verification tools, maps, firmware images and toolchains
are separate. The reconstructed names describe observed behaviour.
