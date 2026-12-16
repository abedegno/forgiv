#!/usr/bin/env python3
"""Writes the simulator's RAM layout from the /* at: name 0xADDR, ... */ comments in the source.

    gen_layout.py <src-dir> <out-dir> [objects...]
    gen_layout.py --verify <src-dir> <binary>

The comments are the only source of addresses. A name is never read as an address: g_20000144
lives wherever its comment says. Outputs, in <out-dir>:

  layout.ld           one "name = 0x2000xxxx;" line per RAM (or peripheral) name that no object
                      defines, then a section .sim_ram that covers RAM 0x20000000 to
                      0x2000FFFF and puts each RAM global that an object does define at its
                      address, with its C initial value (the section is loaded, so a global
                      written "= 1" holds 1 when the program starts). Link it with
                      -T layout.ld; it inserts itself after .bss.
                      SUBALIGN(1) keeps GCC's wider alignment of arrays (a uchar[10] gets 4)
                      from moving a global off the address its comment gives. Two more NOLOAD
                      sections hold the peripherals (0x40000000, 0x30000 bytes) and the system
                      control space (0xE000E000, 4 KB). The three ranges are sections the
                      binary holds, so the loader maps them at those addresses with the program,
                      and qemu-user's guest stack, which it otherwise puts at 0x40000000, and
                      the shared libraries stay out of them. Nothing maps them at start-up; only
                      a stack (host/stack.c) maps a pack's copy over them when it selects that
                      pack.
  code_addresses.tsv  code address and name, one per line, for names in flash (0x08xxxxxx).
  misaligned.tsv      the defined RAM globals whose address is below the alignment GCC gave
                      them (its section alignment). GCC may access them with word or multi-word
                      instructions that assume that alignment.
  initial_ram.c       the start-up copy table for sim_memory_init (host/memory.h): each
                      initial_ram_* array, the RAM address its comment gives and its size from
                      the object, in address order.

With --verify, it checks a linked binary instead: every RAM name in the comments that the binary
has, defined in C or placed by a symbol line, must be at its comment address. Exit status 2,
listing the names that are not.

The objects (compiled with -fdata-sections -fno-common) say which names C defines, and their
relocations say which undefined names are used as data. Exit status 2, with the reasons on
stderr, if a name has two addresses, two defined globals overlap, an object uses as data a
name that is neither defined nor given an address, or an initial_ram_* array lacks either its
definition or its address.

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
                    "R_ARM_THM_CALL", "R_ARM_THM_JUMP24", "R_ARM_V4BX",
                    # the native 32-bit x86 build (ARCH=native32); its objects are not
                    # position independent, so a call is PC-relative and data is absolute
                    "R_386_PC32", "R_386_PLT32"}
RELOCATION_PREFIXES = ("R_ARM_", "R_386_")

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
    """Returns (defined data {name: [(object, size, section, alignment)]}, names used as data,
    all undefined names)."""
    defined, data_refs, undefined = {}, set(), set()
    for obj in objects:
        headers = subprocess.run(["readelf", "-SW", obj], capture_output=True, text=True,
                                 check=True).stdout
        alignment = {}
        for line in headers.splitlines():
            if "]" in line and line.lstrip().startswith("["):
                fields = line.split("]", 1)[1].split()
                if fields and fields[-1].isdigit():
                    alignment[fields[0]] = int(fields[-1])
        nm = subprocess.run(["nm", "-S", obj], capture_output=True, text=True, check=True).stdout
        for line in nm.splitlines():
            fields = line.split()
            if len(fields) == 2 and fields[0] == "U":
                undefined.add(fields[1])
            elif len(fields) in (3, 4) and fields[-2] in "bBdD":
                name, size = fields[-1], int(fields[1], 16) if len(fields) == 4 else 0
                kind = ".data." if fields[-2] in "dD" else ".bss."
                section = kind + name
                defined.setdefault(name, []).append((obj, size, section,
                                                     alignment.get(section, 1)))
        relocs = subprocess.run(["readelf", "-rW", obj], capture_output=True, text=True,
                                check=True).stdout
        for line in relocs.splitlines():
            fields = line.split()
            if len(fields) >= 5 and fields[2].startswith(RELOCATION_PREFIXES):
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
                              + ", ".join(obj for obj, *_ in defined[name]))
            else:
                placed.append((addr, name) + defined[name][0][1:])
        else:
            errors.append(f"{name} at 0x{addr:08X} is neither code, RAM nor a peripheral")

    end, last = RAM[0], None
    for addr, name, size, _, _ in placed:
        if addr < end:
            errors.append(f"{name} at 0x{addr:08X} overlaps {last}, which ends at 0x{end:08X}")
        end, last = max(end, addr + max(size, 1)), name

    copies = []
    for name in sorted(set(address) | set(defined)):
        if not name.startswith(COPY_SOURCE_PREFIX):
            continue
        if name not in address:
            errors.append(f"{name} has no address in any at comment")
        elif name not in defined:
            errors.append(f"{name} is not defined by any object")
        elif len(defined[name]) > 1:
            errors.append(f"{name} is defined in more than one object: "
                          + ", ".join(obj for obj, *_ in defined[name]))
        elif not in_range(address[name], RAM) or address[name] + defined[name][0][1] > RAM[1]:
            errors.append(f"{name} is copied to 0x{address[name]:08X}, outside RAM")
        else:
            copies.append((address[name], name, defined[name][0][1]))
    copies.sort()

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
              "SECTIONS", "{", f"  .sim_ram 0x{RAM[0]:08X} : SUBALIGN(1)", "  {"]
    lines += [f"    . = 0x{addr - RAM[0]:04X}; *(.data.{name} .bss.{name})"
              for addr, name, *_ in placed]
    lines += [f"    . = 0x{RAM[1] - RAM[0]:X};", "  }"]
    for section, base, size in RESERVED:
        lines += [f"  {section} 0x{base:08X} (NOLOAD) : {{ . = 0x{size:X}; }}"]
    lines += ["}", "INSERT AFTER .bss;", ""]
    (out / "layout.ld").write_text("\n".join(lines))
    (out / "code_addresses.tsv").write_text("".join(f"0x{a:08X}\t{n}\n" for a, n in code))
    rows = [f"0x{addr:08X}\t{name}\t{size}\t{align}\t{section}"
            for addr, name, size, section, align in placed if addr % align]
    table = ["/* Written by gen_layout.py using the at comments. Do not edit. */",
             '#include "memory.h"', ""]
    table += [f"extern unsigned char {name}[];" for _, name, _ in copies]
    table += ["", "const struct sim_copy sim_initial_ram[] = {"]
    table += [f"    {{{name}, 0x{addr:08X}, {size}}}," for addr, name, size in copies]
    table += ["};", f"const unsigned sim_initial_ram_count = {len(copies)};", ""]
    (out / "initial_ram.c").write_text("\n".join(table))
    (out / "misaligned.tsv").write_text("\n".join(["address\tname\tsize\talignment\tsection",
                                                   *rows]) + "\n")
    return 0


def verify(src, binary):
    """Checks that each RAM name in the comments sits at its comment address in the binary."""
    at = parse_at_comments(src)
    found = {}
    nm = subprocess.run(["nm", binary], capture_output=True, text=True, check=True).stdout
    for line in nm.splitlines():
        fields = line.split()
        if len(fields) == 3:
            found.setdefault(fields[2], set()).add(int(fields[0], 16))
    errors, checked = [], 0
    for name, addrs in sorted(at.items()):
        addr = min(addrs)
        if not in_range(addr, RAM) or name.startswith(COPY_SOURCE_PREFIX) or name not in found:
            continue
        checked += 1
        if found[name] != {addr}:
            got = ", ".join(f"0x{a:08X}" for a in sorted(found[name]))
            errors.append(f"{name} is at {got}, not 0x{addr:08X}")
    if errors:
        print("gen_layout: " + "\ngen_layout: ".join(errors), file=sys.stderr)
        return 2
    print(f"gen_layout: {checked} RAM names at their comment addresses in {binary}")
    return 0


def main(argv):
    if len(argv) == 4 and argv[1] == "--verify":
        return verify(argv[2], argv[3])
    if len(argv) < 3 or argv[1].startswith("-"):
        print(__doc__, file=sys.stderr)
        return 1
    return generate(argv[1], argv[2], argv[3:])


if __name__ == "__main__":
    sys.exit(main(sys.argv))
