# GivEnergy Gen 3 LV battery BMS 4010

The reconstructed sources reproduce the shipped `BMS_ARM.bin` byte for byte.
The rebuilt HEX also matches the supplied HEX.

## Verification

The strict verification gate matched all 87 compilation units at their firmware
addresses with Keil armcc 5.06u3 (MDK 5.21) and armasm for Cortex-M3. The default
C optimisation level is `-O1`. Individual files record their compiler options.

C and assembly account for 157,176 of the 163,846 image bytes. The build links
the runtime library and generates the region table, compressed initial RAM,
padding, package marker and CRC. No original firmware bytes are copied into
the rebuild. The gate verifies `soc.c`, `measurement_protection.c` and `usbh_usr.c`
by placing their object sections at the original addresses.

| Package field | Value |
|---|---|
| BIN size | 163,850 bytes |
| Header | Version 4010, magic `0x5566` |
| Image load address | `0x08014000` |
| Initial stack pointer | `0x2000DF78` |
| Thumb reset entry | `0x08031895` |
| Final CRC bytes in file order | `900b2176` |
| BIN SHA-256 | `2b85dd52cb14fc93d0b5d4715a97d8eab689c5f75deef45cf525fcd642a7e688` |

## Source guide

- [Inverter protocols](src/app/comm/inverter_protocols.c) contains the inverter-facing
  ASCII responder, Modbus polling and CAN protocol selection. The 5,630-byte
  `inverter_ascii_command` responder is reconstructed in C.
- [Battery ASCII protocol](src/app/comm/ascii_protocol.c) handles battery commands.
  [Pack coordination](src/app/comm/pack_coordination.c) covers communication between packs.
- [Measurement and protection](src/app/measurement/measurement_protection.c) and
  [state of charge](src/app/control/soc.c) contain the measurement and control logic.
- [USB library notes](src/lib/usb_vendor/README.md) describe the library version,
  configuration and changes. See the [repository notice](../../../NOTICE.md) for attribution.

Like the [3022 tree](../bms-3022/README.md), this publication contains source and
documentation only. The verification tools, maps, firmware images and toolchains
are separate. The reconstructed names describe observed behaviour.
