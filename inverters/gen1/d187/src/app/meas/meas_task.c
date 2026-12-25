// cflags: -Ooff
#include "app.h"

/* 3EB9DF */
void task3_measure(void)
{
    unsigned long loc0;
    meas_init();
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x2) {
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
                var_D601.bit.b5 = 1;
            } else if (dsp_settings.iso_check_enable == 1 && dsp_settings.run_mode_req == 5) {
                pv_iso_check();
            }
            pv_mppt_step();
            bus_voltage_filter();
            pv_boost_select();
            pv_power_limit_update();
            eps_bus_voltage_check();
        }
        if (loc0 & 0x1) {
            iso_fault_clear();
            if (has_stop_fault() == 1) {
                os_post(0, 1);
            }
            if (has_grid_fault() == 1) {
                if (fault_words.fault_grid1.bit.b12 == 1 || fault_words.fault_grid1.bit.b15 == 1) {
                    var_D601.bit.b2 = 1;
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
                mppt_flags.flags.bit.b6 = 1;
                mppt_flags.flags.bit.b4 = 0;
                mppt_flags.flags.bit.b5 = 0;
                mppt.rescan = 2;
            } else if (mppt.rescan == 2) {
                var_CFCD++;
                if (var_CFCD > 50) {
                    var_CFCD = 0;
                    if (dc_meas.bus_v + 250.0f > dc_meas.bus_v_ref) {
                        mppt.rescan = 0;
                        fault_words.fault_grid1.all &= 0xff00;
                        if (var_CF90 == 6) {
                            if (var_D18C == 1 && grid_pll.locked == 1) {
                                var_CF8F.bit.b13 = 1;
                            }
                        } else if (var_CF90 == 8) {
                            var_CF8F.bit.b12 = 1;
                        }
                    }
                }
            }
        }
    }
}
