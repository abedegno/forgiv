// cflags: -Ooff
#include "app.h"

/* In RAM: the sudden rise check on the fastest reading, and stop fault b6. */
void rcmu_fast_check(void)
{
    float *src;
    src = rcmu.c.src;
    if (rcmu.c.en == 1 && rcmu.c.jump_check_on == 1 && rcmu.c.arm == 1 && rcmu.c.settle >= 1100 && fabsf(src[2] - rcmu.c.filt1) > 0.135f) {
        rcmu.c.fast_trip.all = 1;
    }
    fault_words.fault_stop2.bit.residual_current = rcmu.c.trip.bit.b0 | rcmu.c.fast_trip.bit.b0;
}
