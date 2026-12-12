"""bmssim's command line: the EEPROM file, the end of a run on a signal, scenario warnings and
determinism across processes (host/main.c).

make test-tcp runs it in the container, with BMSSIM set to the build's bmssim and
BMSSIM_VERSION to its firmware. Each child is started here and stopped by its own pid. No test
prints a reply's bytes or an EEPROM image: they may hold a serial number.
"""
import os
import signal
import struct
import subprocess
import time

import pytest

BMSSIM = os.environ.get("BMSSIM")
VERSION = os.environ.get("BMSSIM_VERSION")
SIZE = 0x8000

pytestmark = pytest.mark.skipif(not BMSSIM or not VERSION,
                                reason="set BMSSIM and BMSSIM_VERSION (make test-tcp does)")


def bmssim(*args):
    return subprocess.run([BMSSIM, "--version", VERSION, *args], capture_output=True, text=True,
                          timeout=300)


def scenario(tmp_path, text, name="run.scn"):
    path = tmp_path / name
    path.write_text(text)
    return str(path)


def marker(path):
    return struct.unpack_from(">H", path.read_bytes(), 0x7800)[0]


def test_wrong_size_eeprom_is_refused_and_left_alone(tmp_path):
    eeprom = tmp_path / "eeprom.bin"
    eeprom.write_bytes(b"\x00" * 100)
    run = bmssim("--scenario", scenario(tmp_path, "0 soc 50\n20s stop\n"), "--eeprom",
                 str(eeprom))
    assert run.returncode == 2
    assert "32768" in run.stderr
    assert eeprom.read_bytes() == b"\x00" * 100


def test_unreadable_eeprom_is_refused(tmp_path):
    run = bmssim("--scenario", scenario(tmp_path, "0 soc 50\n20s stop\n"), "--eeprom",
                 str(tmp_path))
    assert run.returncode == 2
    assert "cannot read" in run.stderr
    if os.geteuid() != 0:  # root reads any file
        eeprom = tmp_path / "eeprom.bin"
        eeprom.write_bytes(b"\xff" * SIZE)
        eeprom.chmod(0)
        try:
            run = bmssim("--scenario", scenario(tmp_path, "0 soc 50\n20s stop\n"), "--eeprom",
                         str(eeprom))
        finally:
            eeprom.chmod(0o600)
        assert run.returncode == 2
        assert "cannot read" in run.stderr
        assert eeprom.read_bytes() == b"\xff" * SIZE


def test_missing_eeprom_starts_blank_and_is_written(tmp_path):
    eeprom = tmp_path / "eeprom.bin"
    run = bmssim("--scenario", scenario(tmp_path, "0 soc 50\n20s stop\n"), "--eeprom",
                 str(eeprom))
    assert run.returncode == 0, run.stderr
    assert sum("starts blank" in line for line in run.stderr.splitlines()) == 1
    assert eeprom.stat().st_size == SIZE
    assert marker(eeprom) == 0x9876
    assert sorted(p.name for p in tmp_path.iterdir()) == ["eeprom.bin", "run.scn"]


def test_full_size_garbage_is_taken_as_an_image(tmp_path):
    eeprom = tmp_path / "eeprom.bin"
    eeprom.write_bytes(bytes((7 * i + 3) & 0xFF for i in range(SIZE)))
    run = bmssim("--scenario", scenario(tmp_path, "0 soc 50\n20s stop\n"), "--eeprom",
                 str(eeprom))
    assert run.returncode == 0, run.stderr
    assert "starts blank" not in run.stderr
    assert marker(eeprom) == 0x9876  # the firmware found no settings and wrote its own


@pytest.mark.skipif(os.geteuid() == 0, reason="root writes in any directory")
def test_failed_flush_leaves_the_old_file_and_no_partial_one(tmp_path):
    folder = tmp_path / "eeprom"
    folder.mkdir()
    eeprom = folder / "eeprom.bin"
    eeprom.write_bytes(b"\xa5" * SIZE)
    scn = scenario(tmp_path, "0 soc 50\n20s stop\n")
    folder.chmod(0o500)
    try:
        run = bmssim("--scenario", scn, "--eeprom", str(eeprom))
    finally:
        folder.chmod(0o700)
    assert run.returncode == 1
    assert "eeprom.bin" in run.stderr
    assert eeprom.read_bytes() == b"\xa5" * SIZE
    assert [p.name for p in folder.iterdir()] == ["eeprom.bin"]


def test_two_processes_give_the_same_trace(tmp_path):
    scn = scenario(tmp_path, "0 soc 40\n0 poll gen3\n0 inverter cvl 56.8 ccl 30\n40s stop\n")
    traces = []
    for n in (1, 2):
        trace = tmp_path / f"trace{n}.csv"
        run = bmssim("--scenario", scn, "--trace", str(trace))
        assert run.returncode == 0, run.stderr
        traces.append(trace.read_bytes())
    assert len(traces[0].splitlines()) == 1 + 41
    assert traces[0] == traces[1], "the two runs' traces differ"


@pytest.mark.parametrize("sig", [signal.SIGINT, signal.SIGTERM])
def test_a_signal_ends_the_run_with_the_trace_and_eeprom_written(tmp_path, sig):
    eeprom = tmp_path / "eeprom.bin"
    trace = tmp_path / "trace.csv"
    scn = scenario(tmp_path, "0 poll gen3\n90d stop\n")
    proc = subprocess.Popen([BMSSIM, "--version", VERSION, "--scenario", scn, "--eeprom",
                             str(eeprom), "--trace", str(trace)],
                            stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                            stderr=subprocess.PIPE, text=True)
    try:
        time.sleep(3)  # well past the firmware's first 20 s of battery time
        proc.send_signal(sig)
        _, err = proc.communicate(timeout=60)
    finally:
        if proc.poll() is None:
            proc.kill()
            proc.wait()
    assert proc.returncode == 0, err
    rows = trace.read_text()
    assert rows.endswith("\n")
    lines = rows.splitlines()
    assert len(lines) > 21
    seconds = [int(line.split(",")[0]) for line in lines[1:]]
    assert seconds == list(range(len(seconds)))
    assert eeprom.stat().st_size == SIZE
    assert marker(eeprom) == 0x9876
    assert [p.name for p in tmp_path.iterdir() if p.name.startswith("eeprom")] == ["eeprom.bin"]


def test_lines_after_stop_are_warned_about(tmp_path):
    scn = scenario(tmp_path, "0 soc 50\n5s stop\n10s current 5\n")
    run = bmssim("--scenario", scn)
    assert run.returncode == 0, run.stderr
    warnings = [line for line in run.stderr.splitlines() if "after the stop" in line]
    assert len(warnings) == 1
    assert ":3:" in warnings[0]


def test_bad_tcp_idle_is_refused():
    for value in ("0", "-5", "x", "60001"):
        run = bmssim("--tcp", "0", "--tcp-idle-ms", value)
        assert run.returncode == 2, value
    run = bmssim("--scenario", "none.scn", "--tcp-idle-ms", "200")
    assert run.returncode == 2  # only with --tcp
