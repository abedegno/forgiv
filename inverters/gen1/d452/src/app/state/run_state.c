// cflags: -Ooff
/* run_state.c: task0: run_mode 0 waiting, 1 running, 3 fault, 4 update; and the start sequences of the relays. */
#include "globals.h"

// ebss-begin
unsigned int unused_B0B8;
unsigned int power_down_cnt = 0;
unsigned int run_batt_ok_last = 0;
unsigned int bms_present_copy = 0;
unsigned int relay_fail_cnt = 0;
unsigned int run_grid_last = 10;
unsigned int run_pv_ok_last = 0;
// ebss-end

/* every pass: conditions to run, then the run_mode functions */
void task0(void)
{
    while (arm_pages_seen != 127) {
        os_wait(0);
    }
    set_run_mode(0);
    ups_clear();
    for (;;) {
        os_wait(0);
        if (grid_connected != (long)run_grid_last || trip_timer >= 4) {
            if (grid_connected == 1) {
                trip_setup_grid();
            } else {
                trip_setup_grid();
                trip_setup_eps();
            }
            trip_timer = 0;
        }
        if ((((batt_ok != (long)run_batt_ok_last || pv_ok != (long)run_pv_ok_last) && run_mode != 1) || grid_connected != (long)run_grid_last) && ups.active == 0 && ups.active != 1) {
            set_run_mode(0);
            set_batt_mode(0);
            stop_trace |= 64;
            if (grid_connected != (long)run_grid_last) {
                stop_trace |= 0x1000;
            }
            if (batt_ok != (long)run_batt_ok_last) {
                stop_trace |= 0x2000;
            }
            if (pv_ok != (long)run_pv_ok_last) {
                stop_trace |= 0x4000;
            }
        }
        run_batt_ok_last = batt_ok;
        run_grid_last = grid_connected;
        run_pv_ok_last = pv_ok;
        bms_present_copy = bms_present;
        if (((pv_ok == 1 && run_mode <= 1 && grid_connected == 1) || (batt_ok == 1 && batt_mode != 0 && batt_mode <= 5 && run_mode <= 1) || (pv_ok == 1 && run_mode == 1 && grid_connected == 0 && batt_ok == 1) || ups.active == 1) && (unused_mode_byte == 1 || unused_mode_byte == 2) && inverter_on == 1 && adc_zero_ready == 1) {
            run_enable = 1;
        } else if (ups.active != 1) {
            run_enable = 0;
            set_run_mode(0);
            set_batt_mode(0);
            stop_trace |= 128;
        }
        if (bms_update_pending != 0) {
            set_run_mode(0);
            set_batt_mode(0);
        }
        switch (run_mode) {
        case 0:
            run_mode0_wait();
            break;
        case 1:
            run_mode1_run();
            break;
        case 3:
            run_mode3_fault();
            break;
        default:
            run_mode3_fault();
            break;
        }
        if (hr176 == 1) {
            stop_trace = 0;
            overload_trace = 0;
        }
    }
}

/* run_mode 0 */
void run_mode0_wait(void)
{
    if (fault_any() != 0) {
        set_run_mode(3);
        if (warning_any() == 0) {
            set_batt_mode(0);
        }
    }
    if (pv_bus_mode != (long)pv_bus_mode_now) {
        pv_bus_mode_now = pv_bus_mode;
    }
}

void pv1_loop_clear(void)
{
    pv1_v_err = 0;
    pv1_v_err_last = 0;
    pv1_i_ref = 0;
    pv1_i_ref_rem = 0;
    pv1_i_ref_last = 0;
    pv1_i_err = 0;
    pv1_i_err_last = 0;
    pv1_i_ref_use = 0;
    pv1_duty_out = 0;
    pv1_duty_rem = 0;
    pv1_duty = 0;
    pv1_duty_last = 0;
    pv1_share_trim = 0;
}

void pv2_loop_clear(void)
{
    pv2_v_err = 0;
    pv2_v_err_last = 0;
    pv2_i_ref = 0;
    pv2_i_ref_rem = 0;
    pv2_i_ref_last = 0;
    pv2_i_err = 0;
    pv2_i_err_last = 0;
    pv2_i_ref_use = 0;
    pv2_duty_out = 0;
    pv2_duty_rem = 0;
    pv2_duty = 0;
    pv2_duty_last = 0;
    pv2_share_trim = 0;
}

void bus_loop_clear(void)
{
    bus_v_err = 0;
    bus_v_err_last = 0;
    inv_i_peak = 0;
    inv_i_peak_rem = 0;
    inv_i_peak_last = 0;
}

void eps_loop_clear(void)
{
    eps_v_err = 0;
    eps_v_err_last = 0;
    eps_i_ref = 0;
    eps_i_ref_rem = 0;
    eps_i_ref_last = 0;
}

void current_loop_clear(void)
{
    inv_i_err = 0;
    inv_i_err_last = 0;
    inv_i_err_last2 = 0;
    inv_i_out = 0;
    inv_i_out_last = 0;
    inv_i_out_last2 = 0;
    inv_duty_rem = 0;
    inv_duty = 0;
    inv_i_active = 0;
    inv_i_react = 0;
    inv_i_ref = 0;
    react_peak = 0;
    react_peak_last = 0;
}

/* stops the PV converters */
void pv_stage_stop(void)
{
    pv_ctrl_clear();
    mppt_state = 1;
    pv_stage_on = 0;
    precharge_on = 0;
    pv1_backoff = 0;
    pv2_backoff = 0;
    power_backoff = 0;
}

/* stops the inverter and drops the relays */
void inv_stage_stop(void)
{
    inv_ctrl_clear();
    reactive_on = 0;
    output_permitted = 0;
    output_relay_en = 0;
    eps_relay_a_set(0);
    eps_relay_b_set(0);
}

/* clears loops for a new start */
void pv_stage_restart(void)
{
    if (grid_connected == 1 && dcdc_running == 0) {
        inv_ctrl_clear();
    }
    pv_ctrl_clear();
}

/* run_mode 1 */
void run_mode1_run(void)
{
    if (fault_any() != 0) {
        set_run_mode(3);
        if (warning_any() == 0) {
            set_batt_mode(0);
        }
    } else if (pv_bus_mode != (long)pv_bus_mode_now) {
        mppt_state = 1;
        dcdc_reset = 1;
        pv_bus_mode_now = pv_bus_mode;
    }
    if ((unsigned long)fabs((float)inv_p_now) > (unsigned long)(1200 * rated_power) >> 10) {
        mppt_state = 1;
        dcdc_reset = 1;
    }
}

/* stops everything and enters a mode */
void set_run_mode(unsigned int mode)
{
    run_mode = mode;
    connect_restart();
    pv_stage_stop();
    inv_stage_stop();
    pv1_boost_idle = 0;
    pv2_boost_idle = 0;
    pf_x1000 = 1000;
    limit_freq = rated_power;
    limit_temp = limit_freq;
    limit_ramp = limit_temp;
    limit_current = limit_ramp;
    limit_bus_v = limit_current;
    limit_grid_v = limit_bus_v;
    limit_export = limit_grid_v;
    limit_active_rate = limit_export;
    limit_phase = limit_active_rate;
    limit_pf = limit_phase;
    grid_v_derate_start = 2300;
    var_A7A9 = 0;
    clock_trim = 1024;
    if (run_mode == 3) {
        reconnect_ramp = 2;
    }
}

/* run_mode 3 */
void run_mode3_fault(void)
{
    if (fault_any() == 0) {
        set_run_mode(0);
        set_batt_mode(0);
    }
}

/* stops, then calls the boot loader at 0x3F5000 */
void enter_update(void)
{
    unsigned long s2;
    s2 = 0;
    while (s2 < 100000) {
        set_run_mode(0);
        set_batt_mode(0);
        s2 = 1 + s2;
    }
    DINT;
    sub_3F5000();
    EINT;
}

/* resets when PV, bus and battery are all gone */
void power_down_check(void)
{
    if (pv1_v < pv_v_off && pv2_v < pv_v_off && bus_v < pv_v_off && batt_v < 2000 && grid_present == 0) {
        if (power_down_cnt > 2) {
            restart_pin_set(1);
        } else {
            power_down_cnt++;
        }
    } else {
        power_down_cnt = 0;
    }
}

/* relay sequence on grid */
void connect_grid_step(unsigned int step)
{
    if (connect_step != 0 && connect_step < 30) {
        connect_step++;
    }
    eps_relay_a_set(0);
    eps_relay_b_set(0);
    if (batt_cal_request == 1 && step >= 6) {
        step = 30;
    }
    switch (step) {
    case 2:
        relay_weld_check(0);
        output_permitted = 1;
        return;
    case 4:
        relay_weld_check(0);
        output_relay_en = 1;
        return;
    case 6:
        relay_weld_check(1);
        output_relay_en = 0;
        return;
    case 28:
        relay_weld_check(0);
        output_relay_en = 1;
        return;
    case 30:
        if (batt_cal_request == 0) {
            relay_weld_check(1);
            if (bus_v_min_ref > bus_v + 200) {
                set_run_mode(0);
                set_batt_mode(0);
                stop_trace |= 1024;
                return;
            }
        }
        run_start();
        return;
    }
}

/* run_mode 1 */
void run_start(void)
{
    run_mode = 1;
    connect_step = 0;
    relay_fail_cnt = 0;
    power_limit = rated_power;
    fault_code = 0;
    has_run = 1;
    if (reconnect_ramp < 2) {
        reconnect_ramp++;
    }
    charge_i_ref = 0;
    discharge_i_ref = 0;
    pv_stage_stop();
    inv_ctrl_clear();
}

/* relay sequence off grid */
void connect_eps_step(unsigned int step)
{
    if (connect_step != 0 && connect_step < 30) {
        connect_step++;
    }
    output_relay_en = 0;
    output_permitted = 0;
    switch (step) {
    case 2:
        eps_relay_a_set(1);
        return;
    case 3:
        eps_relay_b_set(1);
        return;
    case 4:
        if (bus_v_min_ref > bus_v + 200) {
            set_run_mode(0);
            set_batt_mode(0);
            return;
        }
        run_start();
        dcdc_i_max = 1900;
        discharge_i_ref = dcdc_i_max;
        return;
    }
}
