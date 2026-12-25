// clang-format off
/* at: sys_delay_loops 0x080142FC */
/* opts: --cpu Cortex-M3 -O0 --loose_implicit_cast */
// clang-format on
/* delay.c: one dead delay helper that sits between main's literal pool and stm32f10x_it.c.

   Entry points: sys_delay_loops (no caller, no pointer). Data: none.
   Neighbours: application_startup.c before, stm32f10x_it.c after.

   match: keep this file separate. One armcc object has one literal pool at its end, and main's
   pool comes before this function.
   name: descriptive, the name A319 uses (map/filenames.tsv). */
#include "../../include/firmware_types.h"
#include "../../include/stdperiph_types.h"
#include "../../include/sys.h"

/* Dead. Busy-waits n x 5 empty loop passes. */
void sys_delay_loops(uint loops) {
    uint i = 0;
    uchar j = 0;

    for (i = 0; i < loops; i = i + 1) {
        for (j = 0; j < 5; j = j + 1) {
        }
    }
    return;
}
