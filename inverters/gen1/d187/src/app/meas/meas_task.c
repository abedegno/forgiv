// cflags: -Ooff
#include "app.h"

/* The DC measurement task: EV3_DC_SUMS runs the measurements and checks on a new set of sums; the
   tick (10 ms) turns fault words into state machine events and runs the MPPT rescan. */
void task3_measure(void)
{
    unsigned long ev;
    meas_init();
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM3_DC_SUMS) {
            if (dc_acc.n != 0) {
                dc_acc.inv_n = 1.0f / (float)dc_acc.n;
            }
            meas_pv();
            meas_pv_power();
            meas_bus_voltage();
            meas_leak_mean();
            pv_iso_offset();
            ntc_temp_check();
            pv_input_detect_run();
            pv_ref_max_update();
            pv_voltage_check();
            pv_power_limit_flags();
            pv_short_check();
            bus_voltage_check();
            temp_check();
            meas_batt_dcdc();
            if (cfg.pv_bus_mode != 0 && dc_meas.pv1_v < 3000.0f) {
                run_status.bit.iso_test_done = 1;
            } else if (dsp_settings.iso_check_enable == 1 && dsp_settings.run_mode_req == OP_GRID_PV) {
                pv_iso_check();
            }
            pv_mppt_step();
            bus_voltage_filter();
            pv_boost_select();
            pv_power_limit_update();
            eps_bus_voltage_check();
        }
        if (ev & EVM_TICK) {
            iso_fault_clear();
            if (has_stop_fault() == 1) {
                os_post(TASK_STATE, EV0_STOP_FAULT);
            }
            if (has_grid_fault() == 1) {
                if (fault_words.fault_grid1.bit.grid_volt == 1 || fault_words.fault_grid1.bit.grid_freq == 1) {
                    run_status.bit.grid_tripped = 1;
                }
                set_grid_fault_flag(1);
                os_post(TASK_STATE, EV0_GRID_FAULT);
            } else {
                set_grid_fault_flag(0);
            }
            if (has_pv_fault() == 1) {
                set_pv_fault_flag(1);
                os_post(TASK_STATE, EV0_PV_FAULT);
            } else {
                set_pv_fault_flag(0);
            }
            if (has_eps_fault() == 1) {
                os_post(TASK_STATE, EV0_EPS_FAULT);
            }
            if (mppt.rescan == RESCAN_REQUEST) {
                DINT;
                pv_ctrl_reset();
                EINT;
                DSP28x_usDelay(1798);
                mppt_flags.flags.bit.restart = 1;
                mppt_flags.flags.bit.pv1_tracking = 0;
                mppt_flags.flags.bit.pv2_tracking = 0;
                mppt.rescan = RESCAN_WAIT;
            } else if (mppt.rescan == RESCAN_WAIT) {
                rescan_settle_count++;
                if (rescan_settle_count > 50) {
                    rescan_settle_count = 0;
                    if (dc_meas.bus_v + 250.0f > dc_meas.bus_v_ref) {
                        mppt.rescan = RESCAN_NO;
                        fault_words.fault_grid1.all &= 0xff00;
                        if (op_state == OP_GRID_BATT) {
                            if (grid_freq_detected == 1 && grid_pll.locked == 1) {
                                state_flags.bit.bridge_start_grid = 1;
                            }
                        } else if (op_state == OP_EPS_BATT) {
                            state_flags.bit.bridge_start_eps = 1;
                        }
                    }
                }
            }
        }
    }
}
