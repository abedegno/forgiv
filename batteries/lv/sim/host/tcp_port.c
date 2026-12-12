/* tcp_port.c: the inverter port (USART3) on a raw TCP socket, so that an outside Modbus master
   (a bench poller, a native build of a Battery-Emulator battery module, or later a real bridge
   through a TCP to RS485 adapter) can talk to the simulated battery.

   The socket carries the bytes of the RS485 line both ways and nothing else. One client at a
   time: while one is connected, a second waits in the listen queue. A client that leaves
   leaves the battery running, and the next one may connect.

   Bytes from the client go on the line to the battery with sim_inverter_send at the battery
   time they are read, so they keep 9600 baud spacing (1.0417 ms a byte) however the TCP reads
   split them, and bytes still on the line from an earlier read go first. While more than a
   second of bytes is waiting on the line I read no more, so a client that sends faster than
   9600 baud is held back by TCP rather than overflowing the model's queue.

   Bytes the battery sends go to the client once their stop bit has ended in battery time
   (sim_inverter_recv), at every step of the run. A client that has just connected gets nothing
   of a frame that was already going out: I pass bytes on from the first byte that starts after
   at least 4 ms of silence on the battery's side, so its first reply is whole.

   Time. With realtime, battery time follows CLOCK_MONOTONIC and is never ahead of it: the run
   moves on 1 ms at a time, and once it has caught up it waits on the sockets until the wall
   clock reaches the next millisecond, so bytes go both ways within about a millisecond of
   their battery time. Without it (lockstep), battery time stands still until the first client
   connects, and then moves on in steps that end on 50 ms boundaries. Before each step I wait
   for the client: the step starts only after 20 ms of wall time in which no byte came in (each
   read starts the 20 ms again; --tcp-idle-ms, opt.idle_ms, sets another length). The bytes the
   battery sent in a step go to the client at the end of the step, before that wait. So a
   client that sends a request and waits always gets the reply, and a client that sends nothing
   lets battery time run on. The same bytes at the same battery times give the same replies at
   the same times, as the simulator reads no wall clock in lockstep but to wait.

   With log on, each read from the client writes "bmssim: tcp rx N bytes at T ms, last ends at
   U us", each write to it "bmssim: tcp tx N bytes, first starts at U us, last ends at U us",
   and each lockstep wait "bmssim: tcp wait T": battery times, on stderr, so a test can time
   the bytes without anything added to them. */
#define _GNU_SOURCE
#include "tcp_port.h"
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>
#include "sim.h"

#define STEP_MS 50          /* lockstep: steps end on these boundaries */
#define IDLE_MS 20          /* lockstep: the default wall time with no byte in before a step */
#define BACKLOG_US 1000000  /* read no more while this much is waiting on the line */
#define FRAME_GAP_US 4000   /* silence before a byte that starts a frame for a new client */
#define BYTE_US_X3 3125     /* a byte at 9600 baud, 1041.67 us, times 3 */

static struct tcp_port_options opt;
static int listen_fd = -1, client_fd = -1;
static volatile sig_atomic_t stop_requested;
static struct tcp_port_stats stats;
static int started;                 /* lockstep: the first client has come */
static uint64_t next_step;          /* lockstep: the next 50 ms boundary */
static uint64_t wall_base_battery;  /* realtime: battery time at wall_base */
static struct timespec wall_base;
static uint64_t last_tx_end_us;     /* the end of the battery's last byte */
static int skip_frame;              /* a new client: drop bytes until a frame starts */

void tcp_port_stop(void) { stop_requested = 1; }

const struct tcp_port_stats *tcp_port_stats(void) { return &stats; }

int tcp_port_open(const struct tcp_port_options *o) {
    opt = *o;
    if (opt.idle_ms <= 0)
        opt.idle_ms = IDLE_MS;
    const char *addr = opt.bind ? opt.bind : "127.0.0.1";
    struct sockaddr_in sa;
    memset(&sa, 0, sizeof sa);
    sa.sin_family = AF_INET;
    sa.sin_port = htons((uint16_t)opt.port);
    if (inet_pton(AF_INET, addr, &sa.sin_addr) != 1) {
        fprintf(stderr, "bmssim: --bind %s is not an IPv4 address\n", addr);
        return -1;
    }
    listen_fd = socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0);
    int one = 1;
    if (listen_fd < 0 || setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one) ||
        bind(listen_fd, (struct sockaddr *)&sa, sizeof sa) || listen(listen_fd, 4)) {
        fprintf(stderr, "bmssim: cannot listen on %s:%d: %s\n", addr, opt.port, strerror(errno));
        return -1;
    }
    socklen_t len = sizeof sa;
    getsockname(listen_fd, (struct sockaddr *)&sa, &len);
    fprintf(stderr, "bmssim: tcp listening on %s:%u\n", addr, (unsigned)ntohs(sa.sin_port));
    return 0;
}

void tcp_port_close(void) {
    if (client_fd >= 0)
        close(client_fd);
    if (listen_fd >= 0)
        close(listen_fd);
    client_fd = listen_fd = -1;
}

static void drop_client(const char *why) {
    close(client_fd);
    client_fd = -1;
    fprintf(stderr, "bmssim: tcp client left at %llu ms (%s)\n",
            (unsigned long long)sim_now_ms(), why);
}

static void take_client(void) {
    int fd = accept4(listen_fd, NULL, NULL, SOCK_CLOEXEC | SOCK_NONBLOCK);
    if (fd < 0)
        return;
    int one = 1;
    setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof one);
    client_fd = fd;
    skip_frame = 1;
    stats.clients++;
    fprintf(stderr, "bmssim: tcp client connected at %llu ms\n", (unsigned long long)sim_now_ms());
}

/* The battery's bytes whose stop bit has ended, to the client if there is one. */
static void forward_tx(void) {
    uint8_t buf[512], out[512];
    uint64_t start_us[512];
    size_t n;
    while ((n = sim_usart_recv(3, buf, sizeof buf, start_us)) > 0) {
        size_t m = 0;
        uint64_t first_us = 0, end_us = 0;
        for (size_t i = 0; i < n; i++) {
            uint64_t gap_from = last_tx_end_us;
            last_tx_end_us = (start_us[i] * 3 + BYTE_US_X3) / 3;
            if (skip_frame && start_us[i] < gap_from + FRAME_GAP_US)
                continue;
            skip_frame = 0;
            if (!m)
                first_us = start_us[i];
            end_us = last_tx_end_us;
            out[m++] = buf[i];
        }
        if (client_fd < 0 || !m)
            continue;
        ssize_t sent = send(client_fd, out, m, MSG_NOSIGNAL);
        if (sent != (ssize_t)m) {
            drop_client(sent < 0 && errno != EAGAIN ? strerror(errno) : "not reading");
            continue;
        }
        stats.bytes_out += m;
        if (opt.log)
            fprintf(stderr, "bmssim: tcp tx %zu bytes, first starts at %llu us, last ends at %llu us\n",
                    m, (unsigned long long)first_us, (unsigned long long)end_us);
    }
}

static int line_backlogged(void) {
    return sim_inverter_line_free_us() >= sim_now_ms() * 1000 + BACKLOG_US;
}

/* The client's bytes, onto the line from now. Returns 1 if any came. */
static int read_client(void) {
    uint8_t buf[256];
    ssize_t n = recv(client_fd, buf, sizeof buf, 0);
    if (n == 0) {
        drop_client("closed");
        return 1;
    }
    if (n < 0) {
        if (errno == EAGAIN || errno == EINTR)
            return 0;
        drop_client(strerror(errno));
        return 1;
    }
    sim_inverter_send(buf, (size_t)n);
    stats.bytes_in += (uint64_t)n;
    if (opt.log)
        fprintf(stderr, "bmssim: tcp rx %zd bytes at %llu ms, last ends at %llu us\n", n,
                (unsigned long long)sim_now_ms(),
                (unsigned long long)sim_inverter_line_free_us());
    return 1;
}

/* Waits up to timeout (NULL for ever) for a client or its bytes, and takes what came. Returns
   1 if anything came (a client, bytes, or a client leaving), 0 if the time ran out or a stop
   was asked for. */
static int wait_sockets(const struct timespec *timeout) {
    struct pollfd p;
    if (client_fd >= 0) {
        p.fd = client_fd;
        p.events = line_backlogged() ? 0 : POLLIN;
    } else {
        p.fd = listen_fd;
        p.events = POLLIN;
    }
    p.revents = 0;
    if (stop_requested)
        return 0;
    int r = ppoll(&p, 1, timeout, NULL);
    if (r <= 0)
        return 0;
    if (client_fd < 0) {
        take_client();
        return 1;
    }
    if (p.revents & (POLLIN | POLLHUP | POLLERR))
        return read_client();
    return 0;
}

static uint64_t lockstep_step(uint64_t now) {
    if (!started) {
        while (client_fd < 0 && !stop_requested)
            wait_sockets(NULL);
        started = 1;
        next_step = now;
    }
    if (now >= next_step) {
        if (opt.log)
            fprintf(stderr, "bmssim: tcp wait %llu\n", (unsigned long long)now);
        const struct timespec idle = {opt.idle_ms / 1000, (opt.idle_ms % 1000) * 1000000L};
        while (wait_sockets(&idle))
            ;
        while (next_step <= now)
            next_step += STEP_MS;
    }
    return next_step;
}

static uint64_t wall_ns(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)(t.tv_sec - wall_base.tv_sec) * 1000000000ull + (uint64_t)t.tv_nsec -
           (uint64_t)wall_base.tv_nsec;
}

static uint64_t realtime_step(uint64_t now) {
    if (!started) {
        clock_gettime(CLOCK_MONOTONIC, &wall_base);
        wall_base_battery = now;
        started = 1;
    }
    /* the next millisecond may start once the wall clock has reached it */
    uint64_t due_ns = (now + 1 - wall_base_battery) * 1000000ull;
    for (;;) {
        uint64_t t = wall_ns();
        if (stop_requested || t >= due_ns) {
            /* behind or on time: take what has come without waiting */
            const struct timespec zero = {0, 0};
            while (!stop_requested && wait_sockets(&zero))
                ;
            break;
        }
        struct timespec left = {(time_t)((due_ns - t) / 1000000000ull),
                                (long)((due_ns - t) % 1000000000ull)};
        wait_sockets(&left);
    }
    return now + 1;
}

uint64_t tcp_port_step(uint64_t now, void *user) {
    (void)user;
    forward_tx();
    uint64_t next = opt.realtime ? realtime_step(now) : lockstep_step(now);
    return stop_requested ? 0 : next;
}
