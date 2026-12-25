// cflags: -Ooff
#include "app.h"

/* In RAM: the sudden rise check (135 mA) on the fastest reading, and fault_stop2.residual_current
   from both trips. */
void rcmu_fast_check(void)
{
    float *src;
    src = rcmu.watch.src;
    if (rcmu.watch.en == 1 && rcmu.watch.jump_check_on == 1 && rcmu.watch.arm == 1 && rcmu.watch.settle >= 1100 && fabsf(src[2] - rcmu.watch.filt1) > 0.135f) {
        rcmu.watch.fast_trip.all = 1;
    }
    fault_words.fault_stop2.bit.residual_current = rcmu.watch.trip.bit.b0 | rcmu.watch.fast_trip.bit.b0;
}
