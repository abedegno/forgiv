// cflags: -Ooff
/* The first stack frame of a task (os_cpu_a.asm restores it). */
#include "os.h"
#include "util.h"

/* Builds a new task's first frame at stk, the frame os_ctx_sw_isr and os_start_high restore,
   and returns the task's saved SP:
     0..13   the interrupt frame IRET pops: ST0, T, AL, AH, PL, PH, AR0, AR1 = 0; ST1 = 0x0A0A
             (DBGM, VMAP, OBJMODE, M0M1MAP; INTM clear, so interrupts are on); DP = 0;
             IER = the current IER with INT14 (the tick) on; DBGSTAT = 0; the return address =
             the task's entry
     14..33  what os_ctx_sw_isr pushes after it: DP:ST1 (ST1 0x0A0A again), AR1H:AR0H,
             XAR2..XAR7, XT and RPC, all 0
   The returned SP is stk + 35. */
unsigned int *os_stack_init(void (*task)(void), unsigned int *stk)
{
    unsigned int *sp;
    sp = stk;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0x0A0A;
    *sp++ = 0;
    *sp++ = IER | 0x2000;
    *sp++ = 0;
    *sp++ = (unsigned int)task;
    *sp++ = (unsigned long)task >> 16;
    *sp++ = 0x0A0A;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    *sp++ = 0;
    sp += 1;
    return sp;
}
