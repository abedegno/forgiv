#!/usr/bin/env python3
"""Writes the host's tables of firmware functions and variables (host/host_tables.h).

    gen_host_tables.py <out.c> <addresses.tsv>... -- <objects>...

Each addresses file holds "0xADDR<tab>name" lines (build/<version>/code_addresses.tsv from
gen_layout.py, and tools/code_addresses_extra.tsv). A name goes into the code table when one of
the objects defines it as a global function. Two names at one address are aliases of one
function, so the first one an object defines is used. main is left out: the test binaries
rename the firmware's main to fw_main, and its alias firmware_main has the same address.

usb_host_task is not built (src/app/usb), so its address is written out on its own, for the
simulator to recognise the task it replaces with its idle task.

The data table lists every global variable the objects define, with its size from nm.
"""
import subprocess
import sys


def read_addresses(paths):
    entries = []
    for path in paths:
        with open(path, encoding="ascii") as f:
            for line in f:
                line = line.split("#", 1)[0].strip()
                if line:
                    addr, name = line.split()
                    entries.append((int(addr, 16), name))
    return entries


def defined_symbols(objects):
    """Returns ({function names}, {data name: size}) for the objects' global definitions."""
    out = subprocess.run(["nm", "-S", "-g", "--defined-only", *objects], check=True,
                         capture_output=True, text=True).stdout
    functions, data = set(), {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 4 and parts[2] in ("D", "B"):
            data[parts[3]] = int(parts[1], 16)
        elif len(parts) >= 3 and parts[-2] in ("T", "W"):
            functions.add(parts[-1])
    return functions, data


def main(argv):
    split = argv.index("--")
    out, tables, objects = argv[1], argv[2:split], argv[split + 1:]
    functions, data = defined_symbols(objects)
    addresses = read_addresses(tables)
    chosen = {}
    for addr, name in addresses:
        if name != "main" and name in functions and addr not in chosen:
            chosen[addr] = name
    usb = {addr for addr, name in addresses if name == "usb_host_task"}
    if len(usb) != 1:
        sys.exit("gen_host_tables.py: no single address for usb_host_task")

    lines = ["/* Written by tools/gen_host_tables.py. */",
             '#include "host_tables.h"']
    lines += [f"extern void {name}(void);" for name in sorted(set(chosen.values()))]
    lines += [f"extern char {name}[];" for name in sorted(data)]
    lines.append("const struct sim_code_entry sim_code_table[] = {")
    lines += [f"    {{0x{addr:08X}u, (void *){chosen[addr]}}}," for addr in sorted(chosen)]
    lines.append("};")
    lines.append(f"const unsigned sim_code_table_count = {len(chosen)};")
    lines.append(f"const uint32_t sim_usb_host_task_addr = 0x{usb.pop():08X}u;")
    lines.append("const struct sim_data_entry sim_fw_data_table[] = {")
    lines += [f"    {{{name}, {data[name]}u}}," for name in sorted(data)]
    lines.append("};")
    lines.append(f"const unsigned sim_fw_data_table_count = {len(data)};")
    with open(out, "w", encoding="ascii") as f:
        f.write("\n".join(lines) + "\n")


if __name__ == "__main__":
    main(sys.argv)
