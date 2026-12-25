// cflags: -Ooff
#include "app.h"

/* 3F3461 */
void rcmu_fast_check(void)
{
    float *loc0;
    loc0 = rcmu.c.src;
    if (rcmu.c.en == 1 && rcmu.c.jump_check_on == 1 && rcmu.c.arm == 1 && rcmu.c.settle >= 1100 && fabsf(loc0[2] - rcmu.c.filt1) > 0.135f) {
        rcmu.c.fast_trip.all = 1;
    }
    fault_words.fault_stop2.bit.b6 = rcmu.c.trip.bit.b0 | rcmu.c.fast_trip.bit.b0;
}
