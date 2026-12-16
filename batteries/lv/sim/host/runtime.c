/* runtime.c: armcc's run-time results where GCC's libgcc gives different ones.

   Division by zero. libgcc's division helpers branch to __aeabi_idiv0 (32-bit) or
   __aeabi_ldiv0 (64-bit) when the divisor is zero, with a saturated quotient in r0 (and r1).
   On Linux libgcc's own versions raise SIGFPE. armcc's library returns 0, and the firmware
   relies on that, so mine return 0. The quotient comes back in r0 (r0 and r1 for 64 bits) and
   the remainder of the divmod helpers in r1 (r2 and r3), so I clear all of them. They are
   assembly because a C function may leave r1 to r3 as they were.

   The native 32-bit x86 build (ARCH=native32) gets the same results another way, below. */
#if defined(__arm__)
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
#elif defined(__i386__)
/* The native 32-bit x86 build. What the armel build gets from ARM's run-time library and its
   division helpers:

   - The ARM helpers the firmware calls by name (calibration.c): __aeabi_memcpy, and the float
     to integer conversions __aeabi_f2iz and __aeabi_f2uiz with libgcc's results, which
     saturate out of range, give 0 for a NaN and give 0 for any negative value to unsigned.
   - 32-bit division by zero. The x86 divide instruction faults (SIGFPE) where ARM's helper
     returns 0 with a remainder of 0. The handler below decodes the faulting div or idiv,
     sets the quotient and remainder registers to 0 and steps over it. INT_MIN / -1, which
     also faults on x86, gives INT_MIN and a remainder of 0, as ARM's helper does.
   - 64-bit division by zero: libgcc's i386 helpers are wrapped (the Makefile's ARCH_WRAPS)
     to give 0 and a remainder of 0, as __aeabi_ldiv0 does above.

   Each division by zero is counted, and the count goes to stderr at exit if there were any. */
#define _GNU_SOURCE
#include <limits.h>
#include <math.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>
#include <unistd.h>

void __aeabi_memcpy(void *dest, const void *src, size_t n);
int __aeabi_f2iz(float f);
unsigned __aeabi_f2uiz(float f);

void __aeabi_memcpy(void *dest, const void *src, size_t n) { memcpy(dest, src, n); }

int __aeabi_f2iz(float f) {
    if (f != f)
        return 0;
    if (f >= 2147483648.0f)
        return INT_MAX;
    if (f < -2147483648.0f)
        return INT_MIN;
    return (int)f;
}

unsigned __aeabi_f2uiz(float f) {
    if (f != f || signbit(f))
        return 0;
    if (f >= 4294967296.0f)
        return UINT_MAX;
    return (unsigned)f;
}

static volatile unsigned long long divisions_by_zero, division_overflows;

static void runtime_die(const char *what) {
    static const char prefix[] = "runtime: ";
    if (write(2, prefix, sizeof prefix - 1) < 0 || write(2, what, strlen(what)) < 0 ||
        write(2, "\n", 1) < 0) {
        /* nothing more to do */
    }
    abort();
}

/* The gregs index of each x86 register number: eax, ecx, edx, ebx, esp, ebp, esi, edi. */
static const int reg_index[8] = {REG_EAX, REG_ECX, REG_EDX, REG_EBX,
                                 REG_UESP, REG_EBP, REG_ESI, REG_EDI};

static void on_sigfpe(int sig, siginfo_t *info, void *ctx) {
    (void)sig;
    (void)info;
    ucontext_t *uc = ctx;
    greg_t *g = uc->uc_mcontext.gregs;
    const uint8_t *p = (const uint8_t *)(uintptr_t)g[REG_EIP];
    const uint8_t *start = p;
    int size16 = 0;
    for (;; p++) {
        if (*p == 0x66)
            size16 = 1;
        else if (*p != 0x2E && *p != 0x3E && *p != 0x26 && *p != 0x36)
            break; /* the segment overrides here all have a zero base */
        if (p - start > 4)
            runtime_die("SIGFPE: too many prefixes");
    }
    const int opcode = *p++;
    if (opcode != 0xF6 && opcode != 0xF7)
        runtime_die("SIGFPE not at a div or idiv");
    const int modrm = *p++;
    const int mod = modrm >> 6, op = (modrm >> 3) & 7, rm = modrm & 7;
    if (op != 6 && op != 7)
        runtime_die("SIGFPE not at a div or idiv");
    uint32_t divisor;
    if (mod == 3) {
        const uint32_t r = (uint32_t)g[reg_index[rm]];
        if (opcode == 0xF6) /* al, cl, dl, bl, then ah, ch, dh, bh */
            divisor = rm < 4 ? (r & 0xFF) : ((uint32_t)g[reg_index[rm - 4]] >> 8) & 0xFF;
        else
            divisor = size16 ? (r & 0xFFFF) : r;
    } else {
        uint32_t addr = 0;
        int32_t d;
        if (rm == 4) {
            const int sib = *p++;
            const int scale = sib >> 6, index = (sib >> 3) & 7, base = sib & 7;
            if (index != 4)
                addr += (uint32_t)g[reg_index[index]] << scale;
            if (base == 5 && mod == 0) {
                memcpy(&d, p, 4);
                p += 4;
                addr += (uint32_t)d;
            } else {
                addr += (uint32_t)g[reg_index[base]];
            }
        } else if (rm == 5 && mod == 0) {
            memcpy(&d, p, 4);
            p += 4;
            addr += (uint32_t)d;
        } else {
            addr += (uint32_t)g[reg_index[rm]];
        }
        if (mod == 1) {
            addr += (uint32_t)(int32_t)(int8_t)*p;
            p += 1;
        } else if (mod == 2) {
            memcpy(&d, p, 4);
            p += 4;
            addr += (uint32_t)d;
        }
        if (opcode == 0xF6)
            divisor = *(const uint8_t *)(uintptr_t)addr;
        else if (size16)
            divisor = *(const uint16_t *)(uintptr_t)addr;
        else
            divisor = *(const uint32_t *)(uintptr_t)addr;
    }
    uint32_t eax = (uint32_t)g[REG_EAX], edx = (uint32_t)g[REG_EDX];
    if (divisor == 0) {
        divisions_by_zero++;
        if (opcode == 0xF6) {
            eax &= 0xFFFF0000u; /* al and ah: the quotient and the remainder */
        } else if (size16) {
            eax &= 0xFFFF0000u;
            edx &= 0xFFFF0000u;
        } else {
            eax = 0;
            edx = 0;
        }
    } else if (op == 7 && opcode == 0xF7 && !size16 && divisor == 0xFFFFFFFFu &&
               eax == 0x80000000u && edx == 0xFFFFFFFFu) {
        division_overflows++;
        edx = 0; /* INT_MIN / -1 is INT_MIN (eax as it is), with a remainder of 0 */
    } else {
        runtime_die("SIGFPE from a divide that ARM's helpers would not fault on");
    }
    g[REG_EAX] = (greg_t)eax;
    g[REG_EDX] = (greg_t)edx;
    g[REG_EIP] = (greg_t)(uintptr_t)p;
}

/* libgcc's 64-bit division helpers, wrapped: 0, with a remainder of 0, for a zero divisor. */
long long __real___divdi3(long long, long long);
unsigned long long __real___udivdi3(unsigned long long, unsigned long long);
long long __real___moddi3(long long, long long);
unsigned long long __real___umoddi3(unsigned long long, unsigned long long);
long long __real___divmoddi4(long long, long long, long long *);
unsigned long long __real___udivmoddi4(unsigned long long, unsigned long long,
                                       unsigned long long *);
long long __wrap___divdi3(long long, long long);
unsigned long long __wrap___udivdi3(unsigned long long, unsigned long long);
long long __wrap___moddi3(long long, long long);
unsigned long long __wrap___umoddi3(unsigned long long, unsigned long long);
long long __wrap___divmoddi4(long long, long long, long long *);
unsigned long long __wrap___udivmoddi4(unsigned long long, unsigned long long,
                                       unsigned long long *);

long long __wrap___divdi3(long long a, long long b) {
    if (b == 0) {
        divisions_by_zero++;
        return 0;
    }
    return __real___divdi3(a, b);
}

unsigned long long __wrap___udivdi3(unsigned long long a, unsigned long long b) {
    if (b == 0) {
        divisions_by_zero++;
        return 0;
    }
    return __real___udivdi3(a, b);
}

long long __wrap___moddi3(long long a, long long b) {
    if (b == 0) {
        divisions_by_zero++;
        return 0;
    }
    return __real___moddi3(a, b);
}

unsigned long long __wrap___umoddi3(unsigned long long a, unsigned long long b) {
    if (b == 0) {
        divisions_by_zero++;
        return 0;
    }
    return __real___umoddi3(a, b);
}

long long __wrap___divmoddi4(long long a, long long b, long long *rem) {
    if (b == 0) {
        divisions_by_zero++;
        if (rem)
            *rem = 0;
        return 0;
    }
    return __real___divmoddi4(a, b, rem);
}

unsigned long long __wrap___udivmoddi4(unsigned long long a, unsigned long long b,
                                       unsigned long long *rem) {
    if (b == 0) {
        divisions_by_zero++;
        if (rem)
            *rem = 0;
        return 0;
    }
    return __real___udivmoddi4(a, b, rem);
}

static void report(void) {
    if (divisions_by_zero || division_overflows)
        fprintf(stderr, "runtime: %llu divisions by zero (each gave 0) and %llu of INT_MIN by -1\n",
                divisions_by_zero, division_overflows);
}

/* Before main, so that every process of the native build has the handler, a run that resumes
   from a checkpoint included. */
__attribute__((constructor)) static void runtime_init(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = on_sigfpe;
    sa.sa_flags = SA_SIGINFO | SA_NODEFER;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGFPE, &sa, NULL) != 0)
        runtime_die("cannot install the SIGFPE handler");
    atexit(report);
}
#else
#error "runtime.c is for the armel and the native 32-bit x86 builds"
#endif
