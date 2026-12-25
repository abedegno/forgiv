// cflags: -Ooff
#include "os.h"
#include "util.h"

/* CPU timer 2: the RTOS tick. */
interrupt void timer2_isr(void)
{
    os_tick();
}
