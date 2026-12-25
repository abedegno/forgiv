// cflags: -Ooff
// clang-format off
/* A block of constants: 0x1000 and the IQ30 values 1/6 and 1/12. Nothing else in the image reads
   them (dead data). */
// clang-format on
#include "util.h"

// clang-format off
/* ebss-begin */
unsigned int iq_count;
unsigned int iq_flag = 0;
struct iq_consts_t iq_consts;
/* ebss-end */
// clang-format on

/* Writes the constants (0x0AAA0000 = 1/6 and 0x05550000 = 1/12 in IQ30, rounded down) and clears
   the count. */
void iq_consts_init(void) {
    iq_consts.k1000h = 0x1000;
    iq_consts.zero = 0;
    iq_consts.one_sixth = 0x0AAA0000;
    iq_consts.one_twelfth = 0x05550000;
    iq_count = 0;
}
