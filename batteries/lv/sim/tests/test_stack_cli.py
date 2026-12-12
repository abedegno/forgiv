"""bmssim --packs: a stack from the command line (host/stack.c, README "Stacks").

make test-tcp runs it in the container, with BMSSIM set to the build's bmssim and
BMSSIM_VERSION to its firmware.
"""
import os
import struct
import subprocess

import pytest

BMSSIM = os.environ.get("BMSSIM")
VERSION = os.environ.get("BMSSIM_VERSION")

pytestmark = pytest.mark.skipif(not BMSSIM or not VERSION,
                                reason="set BMSSIM and BMSSIM_VERSION (make test-tcp does)")


def bmssim(*args):
    return subprocess.run([BMSSIM, "--version", VERSION, *args], capture_output=True, text=True,
                          timeout=300)


def test_each_pack_has_its_own_eeprom_file(tmp_path):
    scenario = tmp_path / "stack.scn"
    scenario.write_text("0 poll gen3\n20s stop\n")
    eeprom = tmp_path / "eeprom.bin"
    trace = tmp_path / "trace.csv"
    run = bmssim("--scenario", str(scenario), "--packs", "2", "--eeprom", str(eeprom),
                 "--trace", str(trace))
    assert run.returncode == 0, run.stderr
    assert not eeprom.exists()
    for n in (0, 1):
        image = (tmp_path / f"eeprom.bin.{n}").read_bytes()
        assert len(image) == 0x8000
        # each pack's firmware wrote its defaults, starting with the settings marker
        assert struct.unpack_from(">H", image, 0x7800)[0] == 0x9876
    assert len(trace.read_text().splitlines()) == 1 + 21
    assert "0 resets" in run.stderr


def test_six_packs_are_refused(tmp_path):
    scenario = tmp_path / "stack.scn"
    scenario.write_text("0 poll gen3\n1s stop\n")
    run = bmssim("--scenario", str(scenario), "--packs", "6")
    assert run.returncode == 2
    assert "PB12 to PB15" in run.stderr
