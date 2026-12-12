/* fw_readers.h: what the firmware itself has measured, read from its named globals.

   The names resolve through the link, so the addresses are the ones the at comments give
   (build/<version>/layout.ld); nothing here works an address out from a name. For tests and
   for the later scenario code. */
#ifndef SIM_FW_READERS_H
#define SIM_FW_READERS_H
/* The readers (fw_cell_mV and the rest) are declared in sim.h. */
#include "sim.h"
#endif
