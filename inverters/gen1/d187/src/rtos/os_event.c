// cflags: -Ooff
/* The RTOS events: os_wait blocks the running task until an event bit it waits for is set,
   os_post and os_post_isr set one. */
#include "os.h"
#include "util.h"

/* Waits for any event bit of the running task that is not in mask, returns those bits and clears
   them. With none pending it clears the task's ready bit and calls os_sched. */
unsigned long os_wait(unsigned long mask)
{
    unsigned long ev;
    DINT;
    os_cur_tcb->mask = mask;
    ev = os_cur_tcb->events;
    if ((ev & ~mask) == 0) {
        os_ready &= ~(1 << os_cur);
        EINT;
        os_sched();
        DINT;
        ev = os_cur_tcb->events;
        os_cur_tcb->events &= mask;
        EINT;
        return ev & ~mask;
    }
    os_cur_tcb->events &= mask;
    EINT;
    return ev & ~mask;
}

/* Returns all of the running task's events and clears them, without waiting. No callers. */
unsigned long os_take_events(void)
{
    unsigned long ev;
    DINT;
    ev = os_cur_tcb->events;
    os_cur_tcb->events = 0;
    EINT;
    return ev;
}

/* Posts event ev to task id from task code (interrupts off around it): sets the bit and makes
   the task ready when the bit is one it waits for. It does not switch tasks. */
void os_post(unsigned int id, unsigned int ev)
{
    OS_TCB *t;
    DINT;
    t = &os_tcb[id];
    t->events |= 1 << ev;
    if (t->events & ~t->mask)
        os_ready = os_ready | (1 << id);
    EINT;
}

/* Sets event bit ev of task id without making it ready. No callers. */
void os_post_flag(unsigned int id, unsigned int ev)
{
    OS_TCB *t;
    DINT;
    t = &os_tcb[id];
    t->events |= 1 << ev;
    EINT;
}

/* os_post for interrupt code, without DINT/EINT. */
void os_post_isr(unsigned int id, unsigned int ev)
{
    OS_TCB *t;
    t = &os_tcb[id];
    t->events |= 1 << ev;
    if (t->events & ~t->mask)
        os_ready = os_ready | (1 << id);
}
