// cflags: -Ooff
#include "app.h"

/* 3EFCBC */
void app_vars_init(void)
{
    ring_reset(0, 150);
    ring_reset(1, 150);
    var_C012 = 0;
    var_C013 = 0;
    var_C014 = 0;
    dsp_settings.battery_type = 0;
    dsp_settings.pv_input_mode = 0;
    bms.hr19_status.all &= 65532;
    dcdc_ref.soft_duty = 1;
    dc_meas.bus_v_ref_prev = 3800.0f;
}

/* 3EFD75 */
void app_init(void)
{
    inv_off();
    relay_test_abort();
    app_vars_init();
    settings_defaults();
    init_defaults();
    rcmu_init();
}

/* 3F016B */
void arm_run_mode_set(unsigned int a1)
{
    dsp_settings.arm_run_mode = a1;
}

/* 3F0172 */
unsigned int run_mode_req_get(void)
{
    return dsp_settings.run_mode_req;
}
