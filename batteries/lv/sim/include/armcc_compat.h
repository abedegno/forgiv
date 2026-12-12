/* armcc_compat.h: forced into every firmware unit with -include, so GCC accepts the armcc
   keywords and intrinsics in the unchanged source.

   __packed is not a macro. Every use in the built units is "typedef __packed struct" or
   "typedef __packed union", and GCC ignores an attribute in that place (it packs only with the
   attribute after the keyword). The Makefile therefore rewrites "__packed struct" to
   "struct __attribute__((packed))" in the preprocessed unit before compiling it. Any other use
   of __packed is left as an unknown word, so it fails to compile rather than going unpacked.

   __inline is already a GCC keyword. __nop does nothing on the host. The interrupt masks
   (__disable_irq, __enable_irq, __disable_fiq) are left undeclared: the host glue provides
   them, because what masking means depends on the simulator's interrupt model. */
#ifndef ARMCC_COMPAT_H
#define ARMCC_COMPAT_H

#define __forceinline __inline__ __attribute__((always_inline))
#define __nop() ((void)0)
/* A DSB is where a write to SCB AIRCR takes effect, so the simulator checks for a reset
   request there (host/clock.c). */
void sim_dsb(void);
#define __dsb(x) sim_dsb()

#endif
