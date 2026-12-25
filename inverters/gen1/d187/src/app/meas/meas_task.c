// cflags: -Ooff
#include "app.h"

/* The DC measurement task: event 1 runs the measurements and checks on a new set of sums, event
   0 turns fault words into state machine events and runs the MPPT rescan. */
void task3_measure(void)
{
    unsigned long ev;
    meas_init();
    for (;;) {
        ev = os_wait(0);
        if (ev & 0x2) {
            if (dc_acc.n != 0) {
                dc_acc.inv_n = 1.0f / (float)dc_acc.n;
            }
            meas_pv();
            meas_pv_power();
            meas_bus_voltage();
            meas_aux_f16();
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
            } else if (dsp_settings.iso_check_enable == 1 && dsp_settings.run_mode_req == 5) {
                pv_iso_check();
            }
            pv_mppt_step();
            bus_voltage_filter();
            pv_boost_select();
            pv_power_limit_update();
            eps_bus_voltage_check();
        }
        if (ev & 0x1) {
            iso_fault_clear();
            if (has_stop_fault() == 1) {
                os_post(0, 1);
            }
            if (has_grid_fault() == 1) {
                if (fault_words.fault_grid1.bit.grid_volt == 1 || fault_words.fault_grid1.bit.grid_freq == 1) {
                    run_status.bit.grid_tripped = 1;
                }
                set_grid_fault_flag(1);
                os_post(0, 2);
            } else {
                set_grid_fault_flag(0);
            }
            if (has_pv_fault() == 1) {
                set_pv_fault_flag(1);
                os_post(0, 3);
            } else {
                set_pv_fault_flag(0);
            }
            if (has_eps_fault() == 1) {
                os_post(0, 5);
            }
            if (mppt.rescan == 1) {
                DINT;
                pv_ctrl_reset();
                EINT;
                DSP28x_usDelay(1798);
                mppt_flags.flags.bit.restart = 1;
                mppt_flags.flags.bit.pv1_tracking = 0;
                mppt_flags.flags.bit.pv2_tracking = 0;
                mppt.rescan = 2;
            } else if (mppt.rescan == 2) {
                rescan_settle_count++;
                if (rescan_settle_count > 50) {
                    rescan_settle_count = 0;
                    if (dc_meas.bus_v + 250.0f > dc_meas.bus_v_ref) {
                        mppt.rescan = 0;
                        fault_words.fault_grid1.all &= 0xff00;
                        if (op_state == 6) {
                            if (grid_freq_detected == 1 && grid_pll.locked == 1) {
                                state_flags.bit.bridge_start_grid = 1;
                            }
                        } else if (op_state == 8) {
                            state_flags.bit.bridge_start_eps = 1;
                        }
                    }
                }
            }
        }
    }
}
