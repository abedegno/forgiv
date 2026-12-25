#include "util.h"
// clang-format off
// cflags: -Ooff
/* The rate limiter, run from RAM. Compiled without optimisation, like util.c. */
// clang-format on
#pragma CODE_SECTION(rate_limit, "ramfuncs");
/* Rate limit: *x becomes ref + (*x - ref) limited to lo..up, so a new value may move at most up
 * above or -lo below the previous one (ref). The callers store the result as the next ref. */
void rate_limit(float *x, float ref, float up, float lo) {
    float delta;
    delta = *x - ref;
    if (delta > up)
        delta = up;
    if (delta < lo)
        delta = lo;
    *x = ref + delta;
}
