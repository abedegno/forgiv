/* Checks that RAM, the peripherals and the Cortex-M system control space are usable at their
   real addresses, by writing and reading one word in each. Exit status 0 if all three work.
   Linked with a layout.ld (HELD_BY_BINARY=1), the binary's own segments hold the three ranges:
   the probe writes and reads them as loaded, with no mmap, then checks that
   MAP_FIXED_NOREPLACE finds them in use and that MAP_FIXED can put fresh pages over them.
   Linked without one, it maps each range with MAP_FIXED_NOREPLACE; under qemu-user that fails
   at 0x40000000, which is qemu's guest stack. */
#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>

#ifndef HELD_BY_BINARY
#define HELD_BY_BINARY 0
#endif

static const struct { unsigned long addr, size; } regions[] = {
    {0x20000000, 0x10000}, {0x40000000, 0x30000}, {0xE000E000, 0x1000}};

/* Writes and reads the last word of the range, so the whole segment must be there. */
static int word_works(unsigned long addr, unsigned long size, unsigned value) {
    volatile unsigned *word = (volatile unsigned *)(addr + size - 4);
    *word = value;
    return *word == value;
}

int main(void) {
    int failed = 0;
    for (unsigned i = 0; i < sizeof regions / sizeof regions[0]; i++) {
        unsigned long addr = regions[i].addr, size = regions[i].size;
        void *want = (void *)addr;
        int ok = 1, prot = PROT_READ | PROT_WRITE, flags = MAP_PRIVATE | MAP_ANONYMOUS;
        printf("0x%08lX +0x%lX:", addr, size);
        if (HELD_BY_BINARY) {
            ok = word_works(addr, size, 0x12345678u ^ i);
            printf(" as loaded %s,", ok ? "ok" : "FAILED");
        }
        void *p = mmap(want, size, prot, flags | MAP_FIXED_NOREPLACE, -1, 0);
        int err = errno;
        printf(" MAP_FIXED_NOREPLACE %s", p == want ? "ok" : strerror(err));
        if (HELD_BY_BINARY) {
            ok &= p != want && err == EEXIST;
            p = mmap(want, size, prot, flags | MAP_FIXED, -1, 0);
            printf(", MAP_FIXED %s", p == want ? "ok" : strerror(errno));
        }
        ok &= p == want && word_works(addr, size, 0x9ABCDEF0u ^ i);
        printf(", write and read %s\n", ok ? "ok" : "FAILED");
        failed |= !ok;
    }
    return failed;
}
