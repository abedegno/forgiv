/* runtime.c: armcc's run-time results where GCC's libgcc gives different ones.

   Division by zero. libgcc's division helpers branch to __aeabi_idiv0 (32-bit) or
   __aeabi_ldiv0 (64-bit) when the divisor is zero, with a saturated quotient in r0 (and r1).
   On Linux libgcc's own versions raise SIGFPE. armcc's library returns 0, and the firmware
   relies on that, so mine return 0. The quotient comes back in r0 (r0 and r1 for 64 bits) and
   the remainder of the divmod helpers in r1 (r2 and r3), so I clear all of them. They are
   assembly because a C function may leave r1 to r3 as they were. */
__asm__(
    "    .text\n"
    "    .global __aeabi_idiv0\n"
    "    .type __aeabi_idiv0, %function\n"
    "__aeabi_idiv0:\n"
    "    mov r0, #0\n"
    "    mov r1, #0\n"
    "    bx lr\n"
    "    .size __aeabi_idiv0, . - __aeabi_idiv0\n"
    "    .global __aeabi_ldiv0\n"
    "    .type __aeabi_ldiv0, %function\n"
    "__aeabi_ldiv0:\n"
    "    mov r0, #0\n"
    "    mov r1, #0\n"
    "    mov r2, #0\n"
    "    mov r3, #0\n"
    "    bx lr\n"
    "    .size __aeabi_ldiv0, . - __aeabi_ldiv0\n");
