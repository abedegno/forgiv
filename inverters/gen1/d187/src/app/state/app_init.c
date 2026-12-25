// cflags: -Ooff
#include "state.h"

/* Start-up before the RTOS: inverter off, relay test off, variables, settings defaults, rating
   defaults, RCMU. */
void app_init(void)
{
    inv_off();
    relay_test_abort();
    app_vars_init();
    settings_defaults();
    init_defaults();
    rcmu_init();
}
