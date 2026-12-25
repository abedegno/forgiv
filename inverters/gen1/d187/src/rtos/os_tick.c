// cflags: -Ooff
/* The RTOS tick. */
#include "os.h"
#include "util.h"

/* Counts each task's ticks; when a task with a period reaches it, the count restarts and the
   task gets EV_TICK. Runs in timer2_isr; it never switches tasks. */
void os_tick(void)
{
    unsigned int i;
    OS_TCB *t, *last;
    i = 0;
    last = &os_tcb[7];
    for (t = os_tcb; t <= last;) {
        if (t->period != 0) {
            t->count++;
            if (t->count >= t->period) {
                t->count = 0;
                os_post_isr(i, EV_TICK);
            }
        }
        t++;
        i++;
    }
}

/* Waits once for task id's tick after ticks ticks, then gives it period as its new tick
   period. No callers. */
void os_sleep(unsigned int id, unsigned int ticks, unsigned int period)
{
    os_tcb[id].count = 0, os_tcb[id].period = ticks;
    os_wait(0);
    os_tcb[id].count = 0, os_tcb[id].period = period;
}
