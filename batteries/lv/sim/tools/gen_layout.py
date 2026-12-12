#!/usr/bin/env python3
"""Writes the simulator's RAM layout from the /* at: name 0xADDR, ... */ comments in the source.

    gen_layout.py <src-dir> <out-dir> [objects...]

The comments are the only source of addresses. A name is never read as an address: g_20000144
lives wherever its comment says. Outputs, in <out-dir>:

  layout.ld           one "name = 0x2000xxxx;" line per RAM (or peripheral) name that no object
                      defines, then a NOLOAD section .sim_ram that covers RAM 0x20000000 to
                      0x2000FFFF and puts each RAM global that an object does define at its
                      address. Link it with -T layout.ld; it inserts itself after .bss.
                      SUBALIGN(1) keeps GCC's wider alignment of arrays (a uchar[10] gets 4)
                      from moving a global off the address its comment gives. Two more NOLOAD
                      sections hold the peripherals (0x40000000, 0x30000 bytes) and the system
                      control space (0xE000E000, 4 KB). Holding all three ranges in the binary
                      keeps qemu-user's guest stack, which it otherwise puts at 0x40000000, and
                      the shared libraries out of them; the simulator may map over them again
                      with MAP_FIXED.
  code_addresses.tsv  code address and name, one per line, for names in flash (0x08xxxxxx).

The objects (compiled with -fdata-sections -fno-common) say which names C defines, and their
relocations say which undefined names are used as data. Exit status 2, with the reasons on
stderr, if a name has two addresses, two defined globals overlap, or an object uses as data a
name that is neither defined nor given an address.

The initial_ram_* arrays are the start-up copy sources: their comment gives where the start-up
code copies them to, not where they live, so they keep their ordinary placement.
"""
import re
import subprocess
import sys
from pathlib import Path

RAM = (0x20000000, 0x20010000)
RESERVED = [(".sim_periph", 0x40000000, 0x30000), (".sim_scs", 0xE000E000, 0x1000)]
CODE = (0x08000000, 0x08100000)
PERIPHERAL = [(0x40000000, 0x60000000), (0xE0000000, 0xE0100000)]
COPY_SOURCE_PREFIX = "initial_ram_"
SOURCE_SUFFIXES = {".c", ".h", ".s"}
CALL_RELOCATIONS = {"R_ARM_CALL", "R_ARM_JUMP24", "R_ARM_PC24", "R_ARM_PLT32",
                    "R_ARM_THM_CALL", "R_ARM_THM_JUMP24", "R_ARM_V4BX"}

AT_COMMENT = re.compile(r"/\*\s*at:(.*?)\*/", re.S)
ENTRY = re.compile(r"([A-Za-z_]\w*)\s+(0x[0-9A-Fa-f]+)")


def in_range(addr, span):
    return span[0] <= addr < span[1]


def parse_at_comments(src):
    """Returns {name: {address: [where, ...]}} for every name in every at comment."""
    found = {}
    for path in sorted(p for p in Path(src).rglob("*") if p.suffix in SOURCE_SUFFIXES):
        text = path.read_text(encoding="latin-1")
        for comment in AT_COMMENT.finditer(text):
            line = text.count("\n", 0, comment.start()) + 1
            for item in comment.group(1).split(","):
                # Entries that are not "name address" (an expression in one comment) name
                # nothing new and are skipped.
                match = ENTRY.fullmatch(item.strip())
                if match:
                    name, addr = match.group(1), int(match.group(2), 16)
                    found.setdefault(name, {}).setdefault(addr, []).append(f"{path}:{line}")
    return found


def read_objects(objects):
    """Returns (defined data {name: [(object, size)]}, names used as data, all undefined)."""
    defined, data_refs, undefined = {}, set(), set()
    for obj in objects:
        nm = subprocess.run(["nm", "-S", obj], capture_output=True, text=True, check=True).stdout
        for line in nm.splitlines():
            fields = line.split()
            if len(fields) == 2 and fields[0] == "U":
                undefined.add(fields[1])
            elif len(fields) == 4 and fields[2] in "bBdD":
                defined.setdefault(fields[3], []).append((obj, int(fields[1], 16)))
            elif len(fields) == 3 and fields[1] in "bBdD":
                defined.setdefault(fields[2], []).append((obj, 0))
        relocs = subprocess.run(["readelf", "-rW", obj], capture_output=True, text=True,
                                check=True).stdout
        for line in relocs.splitlines():
            fields = line.split()
            if len(fields) >= 5 and fields[2].startswith("R_ARM_"):
                if fields[2] not in CALL_RELOCATIONS:
                    data_refs.add(fields[4])
    return defined, data_refs, undefined


def generate(src, out, objects):
    errors = []
    at = parse_at_comments(src)
    for name, addrs in sorted(at.items()):
        if len(addrs) > 1:
            where = "; ".join(f"0x{a:08X} at {', '.join(w)}" for a, w in sorted(addrs.items()))
            errors.append(f"{name} has {len(addrs)} addresses: {where}")
    address = {name: min(addrs) for name, addrs in at.items()}

    defined, data_refs, undefined = read_objects(objects)

    symbols, placed, code = [], [], []
    for name, addr in sorted(address.items(), key=lambda item: (item[1], item[0])):
        if name.startswith(COPY_SOURCE_PREFIX):
            continue
        if in_range(addr, CODE):
            code.append((addr, name))
        elif in_range(addr, RAM) or any(in_range(addr, span) for span in PERIPHERAL):
            if name not in defined:
                symbols.append((addr, name))
            elif not in_range(addr, RAM):
                errors.append(f"{name} is defined in C but its address 0x{addr:08X} is not RAM")
            elif len(defined[name]) > 1:
                errors.append(f"{name} is defined in more than one object: "
                              + ", ".join(obj for obj, _ in defined[name]))
            else:
                placed.append((addr, name, defined[name][0][1]))
        else:
            errors.append(f"{name} at 0x{addr:08X} is neither code, RAM nor a peripheral")

    end, last = RAM[0], None
    for addr, name, size in placed:
        if addr < end:
            errors.append(f"{name} at 0x{addr:08X} overlaps {last}, which ends at 0x{end:08X}")
        end, last = max(end, addr + max(size, 1)), name

    missing = sorted(n for n in undefined & data_refs if n not in address and n not in defined)
    for name in missing:
        errors.append(f"{name} is used as data but has no address in any at comment")

    if errors:
        print("gen_layout: " + "\ngen_layout: ".join(errors), file=sys.stderr)
        return 2

    out = Path(out)
    out.mkdir(parents=True, exist_ok=True)
    lines = ["/* Written by gen_layout.py using the at comments. Do not edit. */",
             "/* Names that only the at comments place. */"]
    lines += [f"{name} = 0x{addr:08X};" for addr, name in symbols]
    lines += ["", "/* RAM, with each C global at its own address. */",
              "SECTIONS", "{", f"  .sim_ram 0x{RAM[0]:08X} (NOLOAD) : SUBALIGN(1)", "  {"]
    lines += [f"    . = 0x{addr - RAM[0]:04X}; *(.data.{name} .bss.{name})"
              for addr, name, _ in placed]
    lines += [f"    . = 0x{RAM[1] - RAM[0]:X};", "  }"]
    for section, base, size in RESERVED:
        lines += [f"  {section} 0x{base:08X} (NOLOAD) : {{ . = 0x{size:X}; }}"]
    lines += ["}", "INSERT AFTER .bss;", ""]
    (out / "layout.ld").write_text("\n".join(lines))
    (out / "code_addresses.tsv").write_text("".join(f"0x{a:08X}\t{n}\n" for a, n in code))
    return 0


def main(argv):
    if len(argv) < 3:
        print(__doc__, file=sys.stderr)
        return 1
    return generate(argv[1], argv[2], argv[3:])


if __name__ == "__main__":
    sys.exit(main(sys.argv))
