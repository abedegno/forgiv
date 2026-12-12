/* helpers.h: shared helpers for the C tests. */
#ifndef HELPERS_H
#define HELPERS_H

/* The firmware version the test binary is built for, 3020 or 3022. */
#ifndef SIM_FW_VERSION
#error "build each test binary with -DSIM_FW_VERSION=3020 or 3022"
#endif

/* Runs fn in a child process and returns the signal that ended it, or 0. The child's messages
   and core file are thrown away. */
int sim_test_dies(void (*fn)(void));

#endif
