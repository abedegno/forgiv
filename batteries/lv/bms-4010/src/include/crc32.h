/* crc32.h: the CRC-32 start value and bit reversal in util/crc32_helpers.c. */
#ifndef CRC32_H
#define CRC32_H

#include "ghidra_types.h"

uint bit_reflect(uint value, int bit_count);
void crc32_init(undefined4 *crc);

#endif
