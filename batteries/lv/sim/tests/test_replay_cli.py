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


# A failed assert shows the values inside it, and pytest's traceback shows the arguments of
# every function on it. So no assert sees a frame (HR5 to HR9 are the serial number), and no
# function that asserts takes one: frame_problem returns a message, and the test asserts on it.
def frame_problem(frame):
    """None if frame, a replies log line split in words, is a whole FC3 reply, else what is
    wrong with it."""
    if len(frame) != 3:
        return "%d words, not 3" % len(frame)
    first_us, end_us, data = frame
    if len(data) != 2 * 61:
        return "%d hex digits, not %d" % (len(data), 2 * 61)
    if data[:6] != "010338":
        return "the address, function or byte count is wrong"
    if not int(first_us) < int(end_us):
        return "it ends before it starts"
    return None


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
    count = len(frames)  # frames holds the replies, so only its length reaches an assert
    assert count == 5
    for n, frame in enumerate(frames):
        problem = frame_problem(frame)
        assert problem is None, "frame %d: %s" % (n, problem)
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
