/* tcp_port.h: the inverter port on a TCP socket, for an outside Modbus master (tcp_port.c).
   bmssim's --tcp; the README's "The TCP port" says how the two modes keep time. */
#ifndef SIM_TCP_PORT_H
#define SIM_TCP_PORT_H
#include <stdint.h>

struct tcp_port_options {
    const char *bind; /* IPv4 address to listen on; 127.0.0.1 if NULL */
    int port;         /* 0 lets the system choose one */
    int realtime;     /* 1: paced to wall time; 0: lockstep */
    int log;          /* 1: a stderr line for each read, each write and each lockstep wait */
    int idle_ms;      /* lockstep: wall time with no byte in before a step; 0 gives 20 */
};

/* Listens, and writes "bmssim: tcp listening on ADDR:PORT" to stderr. Returns 0, or -1 with
   a message on stderr. */
int tcp_port_open(const struct tcp_port_options *opt);

/* The scenario runner's port_step (scenario.h). */
uint64_t tcp_port_step(uint64_t now, void *user);

/* Ends the run at the next step; safe in a signal handler. */
void tcp_port_stop(void);

struct tcp_port_stats {
    uint64_t bytes_in, bytes_out;
    unsigned clients;
};
const struct tcp_port_stats *tcp_port_stats(void);

void tcp_port_close(void);

#endif
