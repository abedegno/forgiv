// cflags: -Ooff
#include "app.h"

/* Clears the receive rings, the relay flags and the settings that must start at zero. */
void app_vars_init(void)
{
    ring_reset(0, 150);
    ring_reset(1, 150);
    pv1_boost_on = 0;
    pv2_boost_on = 0;
    ecap_valid_count = 0;
    dsp_settings.battery_type = BATT_NO_BMS;
    dsp_settings.pv_input_mode = PV_IN_NONE;
    bms.hr19_status.all &= 65532; /* clear the two HR19_REPORTS_M bits */
    dcdc_ref.soft_duty = 1;
    dc_meas.bus_v_ref_prev = 3800.0f;
}

/* What main runs before the tasks: outputs off, defaults, RCMU state. */
void app_init(void)
{
    inv_off();
    relay_test_abort();
    app_vars_init();
    settings_defaults();
    init_defaults();
    rcmu_init();
}

/* Keeps the run command of the ARM. */
void arm_run_mode_set(unsigned int mode)
{
    dsp_settings.arm_run_mode = mode;
}

/* The run mode the state machine is asked for. */
unsigned int run_mode_req_get(void)
{
    return dsp_settings.run_mode_req;
}
