/* at: __use_two_region_memory 0x0802C120, keil_heap_escrow_two_region 0x0802C122 */
/* at: keil_heap_expand_two_region 0x0802C124 */
/* opts: --cpu Cortex-M3 -O0 --loose_implicit_cast */
/* Keil C library member heapauxi.o from c_w.l: three empty functions (bx lr each).
   Library: ARM/Keil MDK C library (armcc 5). This file is a C stand-in for one library member,
   not ARM's source.
   Job in this firmware: the startup file IMPORTs __use_two_region_memory, which tells the
   library that the heap and the stack are two separate regions (startup_stm32f10x_cl.s
   defines HEAP and STACK and __user_initial_stackheap). The other two are the library's
   __rt_heap_escrow$2region and __rt_heap_expand$2region; the licensed link's symbol table shows
   both names for the same member in A319. The names here leave out the dollar sign.
   match: the gate links the member from the library and also proves this C file at the same
   addresses; both must give the same bytes (a316/docs/gate.md, section 4).
   name: original (map/filenames.tsv). Two old parts joined; the joined file compiles to the
   same bytes. */
#include "../include/firmware_types.h"
#include "../include/stdperiph_types.h"
#include "../include/clib.h"

/* Marker: the heap and stack are two regions. Empty. */
void __use_two_region_memory()
{

  return;
}

/* __rt_heap_escrow$2region: the empty two-region heap escrow hook. */
void keil_heap_escrow_two_region()
{

  return;
}

/* __rt_heap_expand$2region: the empty two-region heap expansion hook. */
void keil_heap_expand_two_region()
{

  return;
}
