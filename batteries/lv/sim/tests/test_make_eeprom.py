"""Tests for tools/make_eeprom.py, which writes a 32 KB EEPROM image with a battery's capacity
state. test_eeprom.c checks the image against the firmware itself.

Run inside the container: sim/run.sh python3 -m pytest sim/tests/test_make_eeprom.py -v
"""
import struct
import subprocess
import sys
from pathlib import Path

TOOL = Path(__file__).resolve().parent.parent / "tools" / "make_eeprom.py"
SETTINGS = 0x7800


def make(tmp_path, *args):
    out = tmp_path / "eeprom.bin"
    run = subprocess.run([sys.executable, str(TOOL), str(out), *args], capture_output=True,
                         text=True)
    return run, out


def word(image, offset):
    return struct.unpack_from(">H", image, SETTINGS + offset)[0]


def test_defaults(tmp_path):
    run, out = make(tmp_path)
    assert run.returncode == 0, run.stderr
    image = out.read_bytes()
    assert len(image) == 0x8000
    assert word(image, 0) == 0x9876
    assert word(image, 4) == 1
    assert word(image, 6) == 4550
    assert word(image, 8) == 16000
    assert word(image, 0xA) == 0
    assert word(image, 0xC) == 16000
    assert word(image, 0x32) == 16
    # the three calibration factors are 1.0f, low byte first
    for offset in (0x24, 0x28, 0x2C):
        assert struct.unpack_from("<f", image, SETTINGS + offset)[0] == 1.0
    # the event log and limit banks are left blank: the firmware writes its factory limits
    assert image[:SETTINGS] == b"\xff" * SETTINGS
    assert word(image, 0x80) == 0xFFFF


def test_values(tmp_path):
    run, out = make(tmp_path, "--remaining", "12345", "--full", "14766", "--rated", "16000",
                    "--cycles", "740", "--cells", "15", "--recorded", "0")
    assert run.returncode == 0, run.stderr
    image = out.read_bytes()
    assert (word(image, 4), word(image, 6), word(image, 8), word(image, 0xA), word(image, 0xC),
            word(image, 0x32)) == (0, 12345, 14766, 740, 16000, 15)


def test_bad_values_are_refused(tmp_path):
    for args in (["--cells", "7"], ["--cells", "17"], ["--remaining", "-1"],
                 ["--full", "65536"], ["--rated", "0"], ["--cycles", "x"]):
        run, out = make(tmp_path, *args)
        assert run.returncode != 0, args
        assert not out.exists()


def test_values_the_firmware_would_change_are_refused(tmp_path):
    # settings_load caps the calibrated capacity at the rated one for this model
    run, out = make(tmp_path, "--full", "16500", "--rated", "16000")
    assert run.returncode != 0
    assert "rated" in run.stderr


def model(image):
    return image[SETTINGS + 0x3C:SETTINGS + 0x50]


def test_model_default_is_the_firmware_string(tmp_path):
    run, out = make(tmp_path)
    assert run.returncode == 0, run.stderr
    assert model(out.read_bytes()) == b"1650-6341110-6370001"


def test_model_is_written_and_padded(tmp_path):
    run, out = make(tmp_path, "--model", "BY-generic-model")
    assert run.returncode == 0, run.stderr
    image = out.read_bytes()
    assert model(image) == b"BY-generic-model" + b"\x00" * 4
    assert word(image, 0x3C) == ord("B") << 8 | ord("Y")


def test_bad_models_are_refused(tmp_path):
    for bad in ("", "x" * 21, "BY-caf\u00e9", "BY\ttab"):
        run, out = make(tmp_path, "--model", bad)
        assert run.returncode != 0, repr(bad)
        assert not out.exists()
