// cflags: -Ooff
#include "app.h"

/* Rating code 5. */
void preset_5kw(void)
{
    rating_params.rated_ac_power = 50000.0f;
    rating_params.grid_power_max_pv = 50000.0f;
    rating_params.grid_v_ref = 2300.0f;
    rating_params.rated_power = 25000.0f;
    rating_params.rated_current = rating_params.rated_power * 10.0f / 2300.0f;
    rating_params.grid_current_max = 500000.0f / rating_params.grid_v_ref;
    pv_phase[0].i_max = 1350.0f;
    pv_phase[1].i_max = 1350.0f;
    rating_params.pv_power_rated = 7500000.0f;
    rating_params.pv_power_limit = rating_params.pv_power_rated;
    rating_params.x20 = 3400.0f;
    rating_params.pv_ov_limit = 5700.0f;
    dsp_settings.bus_ov_limit = 5800.0f;
    rating_params.pv_derate_voltage = 5200.0f;
    rating_params.heatsink_temp_limit = 880.0f;
    rating_params.heatsink_temp_clear = 820.0f;
    rating_params.charger_temp_limit = 880.0f;
    rating_params.charger_temp_derate = 820.0f;
    rating_params.batt_temp_limit = 1000.0f;
    rating_params.batt_temp_clear = 950.0f;
    rating_params.grid_low_voltage_derate_threshold = 2200.0f;
}

/* Rating code 4. */
void preset_4k6w(void)
{
    rating_params.rated_ac_power = 46000.0f;
    rating_params.grid_power_max_pv = 46000.0f;
    rating_params.grid_v_ref = 2300.0f;
    rating_params.rated_power = 25000.0f;
    rating_params.rated_current = rating_params.rated_power * 10.0f / 2300.0f;
    rating_params.grid_current_max = 460000.0f / rating_params.grid_v_ref;
    pv_phase[0].i_max = 1350.0f;
    pv_phase[1].i_max = 1350.0f;
    rating_params.pv_power_rated = 6900000.0f;
    rating_params.pv_power_limit = rating_params.pv_power_rated;
    rating_params.x20 = 3400.0f;
    rating_params.pv_ov_limit = 5700.0f;
    dsp_settings.bus_ov_limit = 5800.0f;
    rating_params.pv_derate_voltage = 5200.0f;
    rating_params.heatsink_temp_limit = 880.0f;
    rating_params.heatsink_temp_clear = 820.0f;
    rating_params.charger_temp_limit = 800.0f;
    rating_params.charger_temp_derate = 750.0f;
    rating_params.batt_temp_limit = 1000.0f;
    rating_params.batt_temp_clear = 950.0f;
    rating_params.grid_low_voltage_derate_threshold = 2200.0f;
}

/* Rating code 3. */
void preset_3k6w(void)
{
    rating_params.rated_ac_power = 36000.0f;
    rating_params.grid_power_max_pv = 36000.0f;
    rating_params.grid_v_ref = 2300.0f;
    rating_params.rated_power = 25000.0f;
    rating_params.rated_current = rating_params.rated_power * 10.0f / 2300.0f;
    rating_params.grid_current_max = 360000.0f / rating_params.grid_v_ref;
    pv_phase[0].i_max = 1350.0f;
    pv_phase[1].i_max = 1350.0f;
    rating_params.pv_power_rated = 5400000.0f;
    rating_params.pv_power_limit = rating_params.pv_power_rated;
    rating_params.x20 = 3400.0f;
    rating_params.pv_ov_limit = 5700.0f;
    dsp_settings.bus_ov_limit = 5800.0f;
    rating_params.pv_derate_voltage = 5200.0f;
    rating_params.heatsink_temp_limit = 880.0f;
    rating_params.heatsink_temp_clear = 820.0f;
    rating_params.charger_temp_limit = 800.0f;
    rating_params.charger_temp_derate = 750.0f;
    rating_params.batt_temp_limit = 1000.0f;
    rating_params.batt_temp_clear = 950.0f;
    rating_params.grid_low_voltage_derate_threshold = 2200.0f;
}

/* Rating code 2. */
void preset_3kw(void)
{
    rating_params.rated_ac_power = 30000.0f;
    rating_params.grid_power_max_pv = 30000.0f;
    rating_params.grid_v_ref = 2300.0f;
    rating_params.rated_power = 25000.0f;
    rating_params.rated_current = rating_params.rated_power * 10.0f / 2300.0f;
    rating_params.grid_current_max = 300000.0f / rating_params.grid_v_ref;
    pv_phase[0].i_max = 1350.0f;
    pv_phase[1].i_max = 1350.0f;
    rating_params.pv_power_rated = 2300000.0f;
    rating_params.pv_power_limit = rating_params.pv_power_rated;
    rating_params.x20 = 3400.0f;
    rating_params.pv_ov_limit = 5700.0f;
    dsp_settings.bus_ov_limit = 5800.0f;
    rating_params.pv_derate_voltage = 5200.0f;
    rating_params.heatsink_temp_limit = 880.0f;
    rating_params.heatsink_temp_clear = 820.0f;
    rating_params.charger_temp_limit = 800.0f;
    rating_params.charger_temp_derate = 750.0f;
    rating_params.batt_temp_limit = 1000.0f;
    rating_params.batt_temp_clear = 950.0f;
    rating_params.grid_low_voltage_derate_threshold = 2200.0f;
}

/* Rating code 1. */
void preset_2kw(void)
{
    rating_params.rated_ac_power = 20000.0f;
    rating_params.grid_power_max_pv = 20000.0f;
    rating_params.grid_v_ref = 2300.0f;
    rating_params.rated_power = 20000.0f;
    rating_params.rated_current = rating_params.rated_power * 10.0f / 2300.0f;
    rating_params.grid_current_max = 200000.0f / rating_params.grid_v_ref;
    pv_phase[0].i_max = 1350.0f;
    pv_phase[1].i_max = 1350.0f;
    rating_params.pv_power_rated = 3000000.0f;
    rating_params.pv_power_limit = rating_params.pv_power_rated;
    rating_params.x20 = 3400.0f;
    rating_params.pv_ov_limit = 5700.0f;
    dsp_settings.bus_ov_limit = 5800.0f;
    rating_params.pv_derate_voltage = 5200.0f;
    rating_params.heatsink_temp_limit = 880.0f;
    rating_params.heatsink_temp_clear = 820.0f;
    rating_params.charger_temp_limit = 800.0f;
    rating_params.charger_temp_derate = 750.0f;
    rating_params.batt_temp_limit = 1000.0f;
    rating_params.batt_temp_clear = 950.0f;
    rating_params.grid_low_voltage_derate_threshold = 2200.0f;
}

/* A code with no rating. */
void preset_none(void)
{

}

/* The ratings and battery limits before the ARM has sent any. */
void init_defaults(void)
{
    rating_params.rated_ac_power = 50000.0f;
    rating_params.grid_power_max_pv = 50000.0f;
    rating_params.grid_v_ref = 2300.0f;
    rating_params.rated_power = 25000.0f;
    rating_params.grid_f_nominal = 5000.0f;
    rating_params.grid_omega_step = 6.2831855f * rating_params.grid_f_nominal / 19200.0f / 100.0f;
    rating_params.grid_v_nominal = 2300.0f;
    rating_params.grid_voltage_90_percent = rating_params.grid_v_nominal * 0.9f;
    rating_params.grid_voltage_87_percent = rating_params.grid_v_nominal * 0.87f;
    rating_params.rated_current = rating_params.rated_power * 10.0f / rating_params.grid_v_nominal;
    rating_params.pv_power_rated = 7500000.0f;
    rating_params.pv_power_limit = rating_params.pv_power_rated;
    rating_params.x20 = 3400.0f;
    rating_params.pv_ov_limit = 5700.0f;
    dsp_settings.bus_ov_limit = 5800.0f;
    rating_params.pv_derate_voltage = 5200.0f;
    rating_params.grid_current_max = rating_params.rated_ac_power * 10.0f / rating_params.grid_v_ref;
    pv_phase[0].i_max = 1350.0f;
    pv_phase[1].i_max = 1350.0f;
    rating_params.heatsink_temp_limit = 880.0f;
    rating_params.heatsink_temp_clear = 820.0f;
    rating_params.charger_temp_limit = 800.0f;
    rating_params.charger_temp_derate = 750.0f;
    rating_params.batt_temp_limit = 1000.0f;
    rating_params.batt_temp_clear = 950.0f;
    eps_cfg.bit.eps_allowed = 1;
    dsp_settings.grid_60hz = 0;
    rating_params.grid_low_voltage_derate_threshold = 2200.0f;
    dsp_settings.charge_target_soc_now = 100;
    dsp_settings.discharge_min_soc = 4;
    dsp_settings.batt_discharge_limit_pct = 50;
    dsp_settings.batt_charge_limit_pct = 50;
    dsp_settings.hr312 = 10;
    dsp_settings.batt_force_mode = BATT_FOLLOW;
    dsp_settings.batt_capacity_ah = 120;
    dsp_settings.batt_min_voltage = 420;
    dsp_settings.batt_max_voltage = 560;
    rating_params.batt_chg_power_max = 25000.0f;
    rating_params.batt_dis_power_max = 25000.0f;
    grid_freq_setup(dsp_settings.grid_60hz);
}
