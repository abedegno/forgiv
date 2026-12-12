/* Maps RAM, the peripherals and the Cortex-M system control space at their real addresses,
   then writes and reads one word in each. Exit status 0 if all three work.
   Linked with a layout.ld, the binary already holds the three ranges, so MAP_FIXED_NOREPLACE
   finds them in use and the probe maps fresh pages over its own range with MAP_FIXED. Linked
   without one, under qemu-user, 0x40000000 is qemu's guest stack and the probe fails there. */
#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>

#ifndef HELD_BY_BINARY
#define HELD_BY_BINARY 0 /* 1 when linked with a layout.ld */
#endif

static const struct { unsigned long addr, size; } regions[] = {
    {0x20000000, 0x10000}, {0x40000000, 0x30000}, {0xE000E000, 0x1000}};

int main(void) {
    int failed = 0;
    for (unsigned i = 0; i < sizeof regions / sizeof regions[0]; i++) {
        void *want = (void *)regions[i].addr;
        int prot = PROT_READ | PROT_WRITE, flags = MAP_PRIVATE | MAP_ANONYMOUS;
        void *p = mmap(want, regions[i].size, prot, flags | MAP_FIXED_NOREPLACE, -1, 0);
        int err = errno;
        printf("0x%08lX +0x%lX: MAP_FIXED_NOREPLACE %s", regions[i].addr, regions[i].size,
               p == want ? "ok" : strerror(err));
        if (p != want && err == EEXIST && HELD_BY_BINARY) {
            p = mmap(want, regions[i].size, prot, flags | MAP_FIXED, -1, 0);
            printf(", held by the binary, MAP_FIXED %s", p == want ? "ok" : strerror(errno));
        }
        volatile unsigned *word = (volatile unsigned *)p + 1;
        int ok = p == want;
        if (ok) {
            *word = 0x12345678u ^ i;
            ok = *word == (0x12345678u ^ i);
        }
        printf(", write and read %s\n", ok ? "ok" : "FAILED");
        failed |= !ok;
    }
    return failed;
}
