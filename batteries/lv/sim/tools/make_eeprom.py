#!/usr/bin/env python3
"""Writes a 32 KB EEPROM image for bmssim --eeprom, so a run can start from a battery's state.

    python3 tools/make_eeprom.py OUT [--remaining N] [--full N] [--rated N] [--cycles N]
                                     [--cells N] [--recorded 0|1] [--model TEXT]

The capacities are in the firmware's own unit, 10 mAh (0.01 Ah, as FC4 block 2 reports them):
--remaining is the remaining capacity (settings word 6), --full the full or calibrated
capacity (word 8), --rated the rated or design capacity (word 0xC). --cycles is the cycle
count (word 0xA), --cells the number of cells (word 0x32) and --recorded the flag that a full
capacity has been recorded (word 4).

The firmware keeps its settings at 0x7800, one 16-bit word at 0x7800 + offset, high byte first
(eeprom_write_word, eeprom_log.c). The image holds the marker 0x9876 at offset 0, so
settings_initialize_defaults (settings_core.c) leaves the words alone, and every other word
settings_initialize_defaults would write on a blank part, with the values given here in place
of its defaults. I write those other words too because settings_load reads them all: a blank
word reads 0xFFFF, and the three calibration factors at 0x24, 0x28 and 0x2C would then be NaN,
which passes its range check. Without options the image is what the firmware writes on a blank
part (tests/test_eeprom.c checks that word for word). Everything else stays 0xFF, as on a
blank part: the event log, and the limit banks at 0x7880 and 0x7A00, which the firmware fills
with its factory limits at its first start.

settings_load replaces some values: a rated capacity of 0, a cell count outside 8 to 16, and a
full capacity above the rated one (for the model these words name). The tool refuses those, so
the firmware takes the image as given.

--model sets the model words at 0x3C to 0x4F, 20 bytes, two a word, first byte high. The
default is the string the firmware itself writes on a blank part. settings_load
(settings_core.c) reads all 20 bytes and takes any value; what it looks at is the first
character, the family, and the second, the variant, together with the rated capacity, to
choose the current limits: family B with variant G or Y, or family D with G, Y, W, X, Z or F,
at the right rated capacity, gets its own limits, and anything else gets the generic profile
(70 A at 160 Ah). The tool takes 1 to 20 printable ASCII characters and pads them with zero
bytes. Use a made-up model string, never one read from a battery's label.
"""
import argparse
import struct
import sys
from pathlib import Path

SIZE = 0x8000
SETTINGS = 0x7800
MARKER = 0x9876

# settings_initialize_defaults (settings_core.c:81-110) and settings_clear_counters
# (calibration.c:701-734), as offset: word.
DEFAULT_WORDS = {
    0x02: 0, 0x04: 1, 0x06: 0x11C6, 0x08: 16000, 0x0A: 0, 0x0C: 16000, 0x0E: 0, 0x10: 0,
    0x14: 0, 0x16: 0, 0x18: 0x60, 0x1A: 0, 0x1C: 0xCE4, 0x1E: 0xCE4, 0x30: 0, 0x32: 16,
    0x34: 0, 0x38: 0x10, 0x3A: 0,
    0x64: 0, 0x66: 0, 0x68: 0, 0x6A: 0, 0x6C: 0,
}
DEFAULT_WORDS.update({0x500 + 2 * i: 0 for i in range(13)})
# The three calibration factors, 1.0f each, written by eeprom_write_value32 low byte first.
FLOATS = (0x24, 0x28, 0x2C)
# The model words at 0x3C to 0x4E: the 20 bytes of the firmware's initial RAM at 0x20000077
# (data/initial_ram_2000003A.c, the same in 3020 and 3022), two bytes a word, first byte high.
MODEL_BYTES = b"1650-6341110-6370001"


def word_value(text, low, high):
    value = int(text, 10)
    if not low <= value <= high:
        raise argparse.ArgumentTypeError(f"{value} is not in {low} to {high}")
    return value


def model_value(text):
    if not 1 <= len(text) <= len(MODEL_BYTES):
        raise argparse.ArgumentTypeError(f"the model is 1 to {len(MODEL_BYTES)} characters")
    if any(not " " <= c <= "~" for c in text):
        raise argparse.ArgumentTypeError("the model is printable ASCII characters only")
    return text.encode("ascii").ljust(len(MODEL_BYTES), b"\0")


def arguments(argv):
    p = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    p.add_argument("out", type=Path)
    p.add_argument("--remaining", type=lambda t: word_value(t, 0, 0xFFFF), default=0x11C6,
                   help="remaining capacity, 10 mAh (default 4550)")
    p.add_argument("--full", type=lambda t: word_value(t, 0, 0xFFFF), default=16000,
                   help="full (calibrated) capacity, 10 mAh (default 16000)")
    p.add_argument("--rated", type=lambda t: word_value(t, 1, 0xFFFF), default=16000,
                   help="rated (design) capacity, 10 mAh (default 16000)")
    p.add_argument("--cycles", type=lambda t: word_value(t, 0, 0xFFFF), default=0,
                   help="cycle count (default 0)")
    p.add_argument("--cells", type=lambda t: word_value(t, 8, 16), default=16,
                   help="number of cells, 8 to 16 (default 16)")
    p.add_argument("--recorded", type=lambda t: word_value(t, 0, 1), default=1,
                   help="1 if a full capacity has been recorded (default 1)")
    p.add_argument("--model", type=model_value, default=MODEL_BYTES,
                   help="the model words, 1 to 20 printable ASCII characters; the first two "
                        "choose the current limit profile (default: the firmware's own)")
    a = p.parse_args(argv)
    if a.full > a.rated:
        p.error(f"--full {a.full} is above --rated {a.rated}; settings_load would set it to "
                "the rated capacity")
    return a


def image(a):
    data = bytearray(b"\xff" * SIZE)

    def put(offset, value):
        struct.pack_into(">H", data, SETTINGS + offset, value)

    for offset, value in DEFAULT_WORDS.items():
        put(offset, value)
    for offset in FLOATS:
        struct.pack_into("<f", data, SETTINGS + offset, 1.0)
    for i in range(0, len(a.model), 2):
        put(0x3C + i, a.model[i] << 8 | a.model[i + 1])
    put(0x04, a.recorded)
    put(0x06, a.remaining)
    put(0x08, a.full)
    put(0x0A, a.cycles)
    put(0x0C, a.rated)
    put(0x32, a.cells)
    put(0x00, MARKER)
    return bytes(data)


def main(argv):
    a = arguments(argv)
    a.out.write_bytes(image(a))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
