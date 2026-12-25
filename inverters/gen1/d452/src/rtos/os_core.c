// cflags: -Ooff
/* The scheduler: the ready table, the switch to the highest ready task, and the set-up of the
   stack allocator, the state and the control blocks. */
#include "os.h"
#include "globals.h"

/* the lowest set bit of a 4-bit group of os_ready (0xFF: none) */
unsigned int os_unmap_tbl[16] = {0xFF, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0};

/* Returns the ready task with the lowest number, looking at 4 bits of os_ready at a time
   through os_unmap_tbl. With no task ready it returns 0, task 0. */
unsigned int os_highest(void)
{
    if (os_ready & 0xF)
        return os_unmap_tbl[os_ready & 0xF];
    if (os_ready & 0xF0)
        return os_unmap_tbl[(os_ready >> 4) & 0xF] + 4;
    if (os_ready & 0xF00)
        return os_unmap_tbl[(os_ready >> 8) & 0xF] + 8;
    if (os_ready & 0xF000)
        return os_unmap_tbl[(os_ready >> 12) & 0xF] + 12;
    return 0;
}

/* Switches to the highest ready task: TRAP #31 enters os_ctx_sw_isr (os_cpu_a.asm), which saves
   this task's context and restores the next one's. Called only by os_wait. */
void os_sched(void)
{
    DINT;
    os_next = os_highest();
    os_cur = os_next;
    os_next_tcb = &os_tcb[os_next];
    asm(" TRAP #31");
    EINT;
}

/* Starts the stack allocator at os_stack (os_task_create takes each task's stack from it). */
void os_init_stack(void)
{
    os_stack_free = os_stack;
}

/* Clears the scheduler's state: no task ready, task 0 current, no TCB pointers. */
void os_init_vars(void)
{
    os_ready = 0;
    os_cur = 0;
    os_next = 0;
    os_next_tcb = 0;
    os_cur_tcb = 0;
}

/* Clears the 8 task control blocks; the mask 0xFFFFFFFF means the task waits for nothing yet. */
void os_init_tcbs(void)
{
    OS_TCB *t;
    unsigned int i;
    t = os_tcb;
    for (i = 0; i < 8; i++) {
        t->sp = 0;
        t->period = 0;
        t->count = 0;
        t->events = 0;
        t->mask = 0xFFFFFFFF;
        t++;
    }
}
