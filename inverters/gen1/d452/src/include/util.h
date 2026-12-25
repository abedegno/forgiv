/* Small shared types and helpers: the bit view of a 16-bit word used for every flag and fault
   word, the IQ constants block, and the helpers of util.c (clamps, min/max, median, division),
   rate_limit.c, crc16.c and iq_consts.c. The run-time library's float functions (expf, fabs,
   sinf, sqrtf) are declared here too. */
#ifndef UTIL_H
#define UTIL_H

#include "F2806x_Device.h"

/* a word read bit by bit, as TI's headers declare registers: x.all, x.bit.b3, x.byte.lo */
struct bits16 {
    Uint16 b0 : 1;
    Uint16 b1 : 1;
    Uint16 b2 : 1;
    Uint16 b3 : 1;
    Uint16 b4 : 1;
    Uint16 b5 : 1;
    Uint16 b6 : 1;
    Uint16 b7 : 1;
    Uint16 b8 : 1;
    Uint16 b9 : 1;
    Uint16 b10 : 1;
    Uint16 b11 : 1;
    Uint16 b12 : 1;
    Uint16 b13 : 1;
    Uint16 b14 : 1;
    Uint16 b15 : 1;
};
/* the two halves of a word */
struct word_bytes {
    Uint16 lo : 8;
    Uint16 hi : 8;
};
union bits16_u {
    Uint16 all;
    struct bits16 bit;
    struct word_bytes byte;
};


/* match: the image has a jump over nothing here, which this compiler writes for a disabled
 * statement; what the statement was is not known */
#define DISABLED_STEP if (0) { var_A6DE = 1; }

#endif
