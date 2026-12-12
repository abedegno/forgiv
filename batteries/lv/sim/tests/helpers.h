/* helpers.h: shared helpers for the C tests. */
#ifndef HELPERS_H
#define HELPERS_H

/* The firmware version the test binary is built for, 3020 or 3022. */
#ifndef SIM_FW_VERSION
#error "build each test binary with -DSIM_FW_VERSION=3020 or 3022"
#endif

#endif
