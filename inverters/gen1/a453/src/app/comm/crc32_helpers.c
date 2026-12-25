// clang-format off
/* at: crc32_init 0x080206DC */
/* at: bit_reflect 0x080206E4 */
/* opts: --cpu Cortex-M3 -O0 --loose_implicit_cast */
// clang-format on
/* crc32_helpers.c: the first two CRC-32 helpers.

   Entry points: crc32_init (bms_fw_update_process), bit_reflect (crc32_table_init, which has no
   caller). Data: none.
   Neighbours: control/measure.c before, control/scheduler.c after (crc32_table_init and
   crc32_update are there).

   match: keep this file separate from scheduler.c. With bit_reflect earlier in the same file
   armcc saves r4-r7 in crc32_table_init, and the image saves r4-r8.
   name: descriptive, the name A319 uses (map/filenames.tsv). */
#include "../../include/firmware_types.h"
#include "../../include/stdperiph_types.h"
#include "../../include/schedule.h"

/* Starts a CRC-32: *crc = 0xFFFFFFFF. */
void crc32_init(uint *crc) {

    *crc = 0xffffffff;
    return;
}

/* Reverses the low bit_count bits of value. */
uint bit_reflect(uint value, int bit_count) {
    uint reversed;
    int bit_index;

    reversed = 0;
    for (bit_index = 0; bit_index < bit_count; bit_index = bit_index + 1) {
        if ((value & 1) != 0) {
            reversed = reversed | 1 << ((bit_count + -1) - bit_index & 0xffU);
        }
        value = value >> 1;
    }
    return reversed;
}
