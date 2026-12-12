"""The TCP port of bmssim (host/tcp_port.c): an outside Modbus master on the inverter port.

make test-tcp runs it in the container, with BMSSIM set to the build's bmssim and
BMSSIM_VERSION to its firmware. Each test starts bmssim as a child with --tcp 0, reads the
port it listens on from its stderr, and stops that child (by its pid) at the end; a timer
kills it if a test hangs.

No test prints a reply's bytes: HR5 to HR9 hold the serial number.
"""
import os
import queue
import re
import signal
import socket
import subprocess
import threading
import time

import pytest

BMSSIM = os.environ.get("BMSSIM")
VERSION = os.environ.get("BMSSIM_VERSION")
CHILD_LIMIT_S = 300  # wall seconds a child may live

pytestmark = pytest.mark.skipif(not BMSSIM or not VERSION,
                                reason="set BMSSIM and BMSSIM_VERSION (make test-tcp does)")


def crc16(data):
    crc = 0xFFFF
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0xA001 if crc & 1 else crc >> 1
    return bytes([crc & 0xFF, crc >> 8])


def crc_ok(frame):
    return len(frame) >= 3 and crc16(frame[:-2]) == frame[-2:]


FC3 = bytes.fromhex("01030000001C")  # FC3 HR0 count 28
FC3_FRAME = FC3 + crc16(FC3)
FC3_REPLY = 3 + 2 * 28 + 2  # 61


class Sim:
    """bmssim as a child, with its stderr lines in a queue."""

    def __init__(self, *args):
        self.proc = subprocess.Popen(
            [BMSSIM, "--version", VERSION, "--tcp", "0", *args],
            stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE,
            text=True, bufsize=1)
        self.killer = threading.Timer(CHILD_LIMIT_S, self._kill)
        self.killer.daemon = True
        self.killer.start()
        try:
            self.lines = queue.Queue()
            self.log = []
            threading.Thread(target=self._read, daemon=True).start()
            self.ready = False
            self.port = None
            line = self.expect(r"bmssim: tcp listening on 127\.0\.0\.1:(\d+)", 60)
            self.port = int(re.search(r":(\d+)$", line).group(1))
        except BaseException:
            self.close()  # the child never outlives a failed start
            raise

    def _read(self):
        for line in self.proc.stderr:
            self.lines.put(line.rstrip("\n"))
        self.lines.put(None)

    def _kill(self):
        if self.proc.poll() is None:
            self.proc.kill()

    def next_line(self, timeout):
        line = self.lines.get(timeout=timeout)
        if line is None:
            raise AssertionError("bmssim ended: " + " | ".join(self.log[-5:]))
        self.log.append(line)
        return line

    def expect(self, pattern, timeout):
        end = time.monotonic() + timeout
        while True:
            line = self.next_line(max(0.01, end - time.monotonic()))
            if re.search(pattern, line):
                return line

    def connect(self):
        s = socket.create_connection(("127.0.0.1", self.port), timeout=10)
        s.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
        return s

    def close(self):
        self.killer.cancel()
        if self.proc.poll() is None:
            self.proc.send_signal(signal.SIGTERM)
            try:
                self.proc.wait(timeout=20)
            except subprocess.TimeoutExpired:
                self.proc.kill()
                self.proc.wait()


def read_frame(s, n, timeout):
    """Up to n bytes, or what came in timeout wall seconds."""
    end = time.monotonic() + timeout
    got = b""
    while len(got) < n:
        left = end - time.monotonic()
        if left <= 0:
            break
        s.settimeout(left)
        try:
            chunk = s.recv(n - len(got))
        except socket.timeout:
            break
        if not chunk:
            break
        got += chunk
    return got


def wait_ready(sim, s):
    """Polls until the firmware answers (about 14.2 s of battery time after the boot with a
    blank EEPROM, tests/test_inverter_port.c READY_MS)."""
    end = time.monotonic() + 120
    while time.monotonic() < end:
        s.sendall(FC3_FRAME)
        reply = read_frame(s, FC3_REPLY, 0.5)
        if len(reply) == FC3_REPLY and crc_ok(reply):
            sim.ready = True
            read_frame(s, 1000, 0.3)  # anything after it
            return reply
    raise AssertionError("no reply from the battery in 120 s")


@pytest.fixture(scope="module")
def sim_process():
    sim = Sim("--realtime")
    try:
        yield sim
    finally:
        sim.close()


# A failed assert shows the values inside it, and pytest's traceback shows the arguments of
# every function on it. So no assert sees a frame (HR5 to HR9 are the serial number), and no
# function that asserts takes one: fc3_reply_problem returns a message, and the test function
# asserts on that.
def fc3_reply_problem(reply):
    """None if reply is a good answer to FC3 HR0 count 28, else what is wrong with it."""
    if len(reply) != FC3_REPLY:
        return "the reply is %d bytes, not %d" % (len(reply), FC3_REPLY)
    if reply[:3] != b"\x01\x03\x38":
        return "the reply's address, function or byte count is wrong"
    if reply[3:5] != b"\x00\x65":
        return "HR0 is not 0x0065"
    if not crc_ok(reply):
        return "the reply's CRC is wrong"
    return None


def test_fc3_over_tcp(sim_process):
    s = sim_process.connect()
    try:
        wait_ready(sim_process, s)
        s.sendall(FC3_FRAME)
        problem = fc3_reply_problem(read_frame(s, FC3_REPLY, timeout=2.0))
        assert problem is None, problem
    finally:
        s.close()


def test_reconnect_gets_a_clean_reply(sim_process):
    s = sim_process.connect()
    if not sim_process.ready:
        wait_ready(sim_process, s)
    # gone in the middle of a reply
    s.sendall(FC3_FRAME)
    got = len(read_frame(s, 10, timeout=2.0))
    assert got == 10, "fewer than 10 bytes of the reply came"
    s.close()
    # back at once: the rest of the old reply is not passed on, and the next request is
    # answered once the 125 ms of silence have reset the firmware's parser (the old reply
    # takes about 100 ms of that silence too)
    s = sim_process.connect()
    try:
        time.sleep(0.3)
        s.sendall(FC3_FRAME)
        problem = fc3_reply_problem(read_frame(s, FC3_REPLY, timeout=2.0))
        assert problem is None, problem
        extra = len(read_frame(s, 100, timeout=0.3))
        assert extra == 0, "bytes came after the reply"
    finally:
        s.close()
    # gone in the middle of a request
    s = sim_process.connect()
    s.sendall(FC3_FRAME[:4])
    s.close()
    s = sim_process.connect()
    try:
        time.sleep(0.3)
        s.sendall(FC3_FRAME)
        problem = fc3_reply_problem(read_frame(s, FC3_REPLY, timeout=2.0))
        assert problem is None, problem
    finally:
        s.close()


RX = re.compile(r"bmssim: tcp rx (\d+) bytes at (\d+) ms, last ends at (\d+) us")
TX = re.compile(r"bmssim: tcp tx (\d+) bytes, first starts at (\d+) us, last ends at (\d+) us")
WAIT = re.compile(r"bmssim: tcp wait (\d+)")


# The lockstep client reads each wait line through a pipe and a thread, and must send within
# the idle window after it for its request to start at that line's battery time. 20 ms, the
# default, is too short on a loaded machine; 200 ms leaves room.
IDLE_MS = "200"


def lockstep_poll(until_ms, period_ms=250):
    """A master on the lockstep port that sends FC3 HR0 count 28 when battery time (the wait
    lines of --tcp-log) is a multiple of period_ms and the last reply is in, or 500 ms have
    passed since the last request. The grid is fixed in battery time, so a request that misses
    its idle window and goes a step late leaves the next one on the grid. Returns [(request time ms, request end us, reply end us, reply)] for each request
    answered in full, the wall seconds of the run and the battery milliseconds it covered."""
    sim = Sim("--tcp-log", "--tcp-idle-ms", IDLE_MS)
    try:
        s = sim.connect()
        s.setblocking(False)
        t0 = time.monotonic()
        requests = []  # dicts: at, end_us, tx (bytes the log counts), reply_end_us, reply
        got = b""
        pending = False  # sent, and its rx line not seen yet
        first_ms = now = None
        while now is None or now < until_ms:
            line = sim.next_line(30)
            m = RX.search(line)
            if m:
                pending = False
                requests.append({"at": int(m.group(2)), "end_us": int(m.group(3)), "tx": 0,
                                 "reply_end_us": None, "reply": b""})
                continue
            m = TX.search(line)
            if m:
                if requests and requests[-1]["reply_end_us"] is None:
                    r = requests[-1]
                    r["tx"] += int(m.group(1))
                    if r["tx"] >= FC3_REPLY:
                        r["reply_end_us"] = int(m.group(3))
                continue
            m = WAIT.search(line)
            if not m:
                continue
            now = int(m.group(1))
            if first_ms is None:
                first_ms = now
            # the step's bytes were sent before its wait line
            try:
                while True:
                    chunk = s.recv(4096)
                    if not chunk:
                        break
                    got += chunk
            except BlockingIOError:
                pass
            last = requests[-1] if requests else None
            if last and last["reply_end_us"] is not None and not last["reply"]:
                last["reply"] = got
            done = not requests or last["reply_end_us"] is not None or \
                now >= last["at"] + 500
            if not pending and done and now % period_ms == 0:
                pending = True
                got = b""
                s.sendall(FC3_FRAME)
        wall = time.monotonic() - t0
        s.close()
        answered = [(r["at"], r["end_us"], r["reply_end_us"], r["reply"]) for r in requests
                    if r["reply_end_us"] is not None]
        return answered, wall, now - first_ms
    finally:
        sim.close()


def two_lockstep_polls(until_ms):
    """lockstep_poll twice, in two children at once: most of a lockstep run is the idle
    wait, so two side by side take the wall time of one."""
    results = [None, None]

    def run(n):
        try:
            results[n] = lockstep_poll(until_ms)
        except BaseException as e:  # raised again below, in the test's thread
            results[n] = e

    threads = [threading.Thread(target=run, args=(n,)) for n in (0, 1)]
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    for r in results:
        if isinstance(r, BaseException):
            raise r
    return results


def test_lockstep_turnaround_and_determinism():
    (first, wall, battery_ms), (second, _, _) = two_lockstep_polls(17500)
    answered = len(first)  # first holds frames, so only its length reaches an assert
    assert answered >= 6, "fewer than 6 replies in 17.5 s of battery time"
    # the first answered request came while the firmware's poll was starting (about 14.2 s
    # after the boot), so its reply is late; time the rest
    for at, req_end, reply_end, reply in first[1:]:
        problem = fc3_reply_problem(reply)
        assert problem is None, problem
        assert 97000 <= reply_end - req_end <= 105000, \
            "request at %d ms: %d us end to end" % (at, reply_end - req_end)
    # the same bytes at the same battery times give the same replies at the same times. The
    # replies are keyed by their request's battery time, so a request one run sent a step later
    # than the other (a missed idle window) leaves out only that pair and cannot fail the test.
    a = {r[0]: r for r in first}
    b = {r[0]: r for r in second}
    both = sorted(set(a) & set(b))
    common = len(both)
    assert common >= 3, "the two runs sent fewer than 3 requests at the same battery times"
    for at in both:
        same = bool(a[at][1:3] == b[at][1:3] and a[at][3] == b[at][3])
        assert same, "request at %d ms: the two runs differ" % at
