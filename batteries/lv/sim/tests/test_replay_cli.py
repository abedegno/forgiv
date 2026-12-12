"""bmssim's replay options: a scenario's "requests FILE" and --replies FILE.

make test-tcp runs it in the container, with BMSSIM set to the build's bmssim and
BMSSIM_VERSION to its firmware. No test prints a reply's bytes: HR5 to HR9 hold the serial
number.
"""
import os
import subprocess

import pytest

BMSSIM = os.environ.get("BMSSIM")
VERSION = os.environ.get("BMSSIM_VERSION")

pytestmark = pytest.mark.skipif(not BMSSIM or not VERSION,
                                reason="set BMSSIM and BMSSIM_VERSION (make test-tcp does)")

FC3_FRAME = "01030000001C4403"  # FC3 HR0 count 28, with its CRC


def bmssim(*args):
    return subprocess.run([BMSSIM, "--version", VERSION, *args], capture_output=True, text=True,
                          timeout=300)


def test_replies_log_holds_each_reply(tmp_path):
    requests = tmp_path / "poll.req"
    requests.write_text("".join(f"{20000 + 240 * i} {FC3_FRAME}\n" for i in range(5)))
    scenario = tmp_path / "replay.scn"
    scenario.write_text(f"0 requests {requests}\n")
    replies = tmp_path / "replies.txt"
    run = bmssim("--scenario", str(scenario), "--replies", str(replies))
    assert run.returncode == 0, run.stderr
    frames = [line.split() for line in replies.read_text().splitlines()
              if line and not line.startswith("#")]
    assert len(frames) == 5
    for first_us, end_us, data in frames:
        assert len(data) == 2 * 61
        assert data[:6] == "010338"
        assert int(first_us) < int(end_us)
    assert "5 requests, 5 replies, 0 timeouts" in run.stderr


def test_replies_refused_with_poll_gen3(tmp_path):
    scenario = tmp_path / "poll.scn"
    scenario.write_text("0 poll gen3\n30s stop\n")
    run = bmssim("--scenario", str(scenario), "--replies", str(tmp_path / "r.txt"))
    assert run.returncode == 2
    assert "poll gen3" in run.stderr
    assert not (tmp_path / "r.txt").exists()


def test_requests_refused_with_tcp(tmp_path):
    requests = tmp_path / "poll.req"
    requests.write_text(f"20000 {FC3_FRAME}\n")
    scenario = tmp_path / "replay.scn"
    scenario.write_text(f"0 requests {requests}\n")
    run = bmssim("--scenario", str(scenario), "--tcp", "0")
    assert run.returncode == 2
    assert "requests" in run.stderr


def test_replies_refused_with_tcp(tmp_path):
    run = bmssim("--tcp", "0", "--replies", str(tmp_path / "r.txt"))
    assert run.returncode == 2
    assert "--replies" in run.stderr
