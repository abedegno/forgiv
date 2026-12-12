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

/* Calls of a firmware function since the last sim_boot. Only the functions the test link wraps
   (TEST_WRAPS in the Makefile) are counted; any other name aborts. */
long long count_calls(const char *name);

#endif
