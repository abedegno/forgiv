// cflags: -Ooff
/* Task creation and the scheduler's state. */
#include "os.h"
#include "util.h"

/* ebss-begin */
volatile unsigned int os_cur;
unsigned int os_next;
volatile unsigned int os_ready;
OS_TCB *os_next_tcb;
unsigned int *os_stack_free;
OS_TCB *os_cur_tcb;
OS_TCB os_tcb[OS_TASKS];
/* ebss-end */

/* Sets up the RTOS before any task exists: the stack allocator, the state and the TCBs. */
void os_init(void)
{
    os_init_stack();
    os_init_vars();
    os_init_tcbs();
}

/* Starts the highest ready task (task 0, since all are ready after os_task_create) by
   restoring its first frame (os_start_high). Does not return. */
void os_start(void)
{
    os_next = os_highest();
    os_cur = os_next;
    os_next_tcb = &os_tcb[os_next];
    os_cur_tcb = os_next_tcb;
    os_start_high();
}

/* Creates task id: takes stk words from os_stack, builds the first frame there
   (os_stack_init) and marks the task ready. Its period and count are 0; main sets them
   afterwards. */
void os_task_create(unsigned int id, unsigned int stk, void (*task)(void))
{
    OS_TCB *t;
    unsigned int *sp, *top;
    top = os_stack_free;
    os_stack_free += stk;
    sp = os_stack_init(task, top);
    t = &os_tcb[id];
    t->sp = sp;
    t->period = 0;
    t->count = 0;
    t->events = 0;
    os_ready |= 1 << id;
}

/* The reschedule for the end of an interrupt: when a higher task is ready it switches to it
   through os_int_ctx_sw. No callers. */
void os_sched_isr(void)
{
    os_next = os_highest();
    if (os_next != os_cur) {
        os_cur = os_next;
        os_next_tcb = &os_tcb[os_next];
        os_int_ctx_sw();
    }
}
