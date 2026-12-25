// cflags: -Ooff
#include <string.h>
#include "app.h"

/* ebss-begin */
unsigned int charger_temp_count = 0;
unsigned int pv1_plim_count = 0;
unsigned int heatsink_temp_count = 0;
unsigned int dc_unused;
unsigned int pv_low_count = 0;
unsigned int pv_detect_state = 0;
unsigned int iso_fail_count = 0;
unsigned int pv_detect_retry = 0;
unsigned int pv1_present;
unsigned int pv_low_wait_count = 0;
unsigned int pv_ov_count = 0;
unsigned int pv_restart_count = 0;
unsigned int pv_ov_clear_count = 0;
unsigned int pv2_present;
unsigned int pv_back_count = 0;
unsigned int bus_ov_count = 0;
unsigned int bus_low_count = 0;
unsigned int grid1b3_clear_count = 0;
unsigned int pv1_short_count = 0;
unsigned int pv2_plim_count = 0;
unsigned int iso_fault_timer = 0;
unsigned int ntc_count = 0;
unsigned int eps_bus_vs_hv_count = 0;
unsigned int pv2_short_count = 0;
unsigned int rescan_settle_count = 0;
unsigned int eps_bus_uv_slow_count = 0;
unsigned int iso_step = 0;
unsigned int eps_bus_uv_fast_count = 0;
unsigned int batt_temp_count = 0;
float bus_v_filt = 0;
float iso_bus_v;
float iso_avg_b = 0;
float iso_delta = 0;
float iso_sample = 0;
float iso_r_b = 0;
float iso_r_a = 0;
float iso_avg_a = 0;
float iso_ratio_a = 0;
float iso_resistance = 0;
float iso_ratio_b = 0;
float dc_spare_cfee = 0;
float iso_level;
float pv1_ref_max;
float pv2_ref_max;
struct mppt_flags_t mppt_flags;
struct dc_acc_t dc_acc_isr;
struct dc_acc_t dc_acc;
struct mppt_t mppt;
/* ebss-end */

/* Battery voltage, DC/DC current and voltage from the DMA sums, with the ARM's calibration words
   (CAL_UNITY is 1.0; values outside CAL_MIN to CAL_MAX are ignored). */
void meas_batt_dcdc(void)
{
    float k_v;
    float k_i;
    k_v = 0.0f;
    k_i = 0.0f;
    dc_meas.batt_v = dc_acc.batt_v * dc_acc.inv_n;
    dc_meas.hv_i = dc_acc.hv_i * dc_acc.inv_n;
    dc_meas.hv_v = dc_acc.hv_v * dc_acc.inv_n;
    dc_meas.batt_power = dc_meas.batt_power * 0.7f + dc_meas.hv_i * dc_meas.hv_v * 0.003f;
    if (cfg.cal_batt_v >= CAL_MIN && cfg.cal_batt_v <= CAL_MAX) {
        k_v = (float)cfg.cal_batt_v * 0.0009765625f;
    } else {
        k_v = 1.0f;
    }
    if (cfg.cal_hv_i >= CAL_MIN && cfg.cal_hv_i <= CAL_MAX) {
        k_i = (float)cfg.cal_hv_i * 0.0009765625f;
    } else {
        k_i = 1.0f;
    }
    if (dc_meas.batt_v < 0.0f) {
        dc_meas.batt_v = 0.0f;
    }
    dc_meas.batt_v = dc_meas.batt_v * k_v;
    dc_meas.hv_i = dc_meas.hv_i * k_i;
    DINT;
    meas_avg.batt_v_k = k_v;
    meas_avg.hv_i_k = k_i;
    EINT;
}

/* The MPPT voltage ceilings: open circuit voltage plus 2 V. */
void pv_ref_max_update(void)
{
    pv1_ref_max = mppt.pv1_voc + 20.0f;
    pv2_ref_max = mppt.pv2_voc + 20.0f;
}

/* The PV insulation test in OP_START. GPIO20 goes low at pass 150 and high at 350; the sense level
   is averaged over passes 250 to 349 and 450 to 574. At 575 GPIO20 goes low, two formulas give a
   resistance and the smaller is taken. Below the grid code's limit the test runs again; the fourth
   low result sets fault_stop1.insulation. iso_fail_count is never reset, so after three low
   results one more is enough until the next restart. iso_test_done is set at the end. The unit of
   the resistance is not visible here. */
void pv_iso_check(void)
{
    float den;
    unsigned int spare1; /* match: never used, the image keeps its place on the stack */
    float limit;
    den = 0.0f;
    limit = 550.0f;
    if (grid_code == 10 || grid_code == 14 || grid_code == 3) {
        if (dsp_settings.rcmu_step_check_off == 1) {
            limit = 100.0f;
        } else {
            limit = 110.0f;
        }
    } else if (dsp_settings.rcmu_step_check_off == 1) {
        limit = 500.0f;
    } else {
        limit = 550.0f;
    }
    iso_bus_v = dc_meas.bus_v * 0.1f;
    iso_sample = iso_level;
    if (0 == run_status.bit.iso_test_done && op_state == OP_START) {
        iso_step++;
        if (iso_step == 150) {
            GpioDataRegs.GPASET.bit.GPIO20 = 1;
            GpioDataRegs.GPACLEAR.bit.GPIO20 = 1;
        } else if (iso_step == 350) {
            GpioDataRegs.GPACLEAR.bit.GPIO20 = 1;
            GpioDataRegs.GPASET.bit.GPIO20 = 1;
        }
        if (iso_step >= 450 && iso_step < 575) {
            if (iso_step == 450) {
                iso_avg_b = iso_level;
            } else {
                iso_avg_b = iso_avg_b * 0.5f + iso_sample * 0.5f;
            }
        } else if (iso_step >= 250 && iso_step < 350) {
            if (iso_step == 250) {
                iso_avg_a = iso_sample;
            } else {
                iso_avg_a = iso_avg_a * 0.5f + iso_sample * 0.5f;
            }
        }
        if (iso_step == 575) {
            GpioDataRegs.GPACLEAR.bit.GPIO20 = 1;
            GpioDataRegs.GPACLEAR.bit.GPIO20 = 1;
            iso_delta = iso_avg_a - iso_avg_b;
            den = iso_avg_b * 0.25f - iso_avg_a * 0.125f;
            if (0.0f != den) {
                iso_ratio_a = iso_delta / den;
            } else {
                iso_ratio_a = 1.0f;
            }
            iso_r_a = fabsf(iso_ratio_a) * 1000.0f;
            if (0 == state_flags.bit.iso_offset_on) {
                den = iso_avg_b * 1000.0f - 1389.0f * iso_avg_a + 389.0f * iso_bus_v;
                if (0.0f != den) {
                    iso_ratio_b = 3112.0f * iso_delta / den;
                } else {
                    iso_ratio_b = 1.0f;
                }
            } else {
                den = iso_avg_b * 800.0f - 927.0f * iso_avg_a + iso_bus_v * 127.0f;
                if (0.0f != den) {
                    iso_ratio_b = iso_delta * 1016.0f / den;
                } else {
                    iso_ratio_b = 1.0f;
                }
            }
            iso_r_b = fabsf(iso_ratio_b) * 1000.0f;
            iso_resistance = iso_r_a > iso_r_b ? iso_r_b : iso_r_a;
            iso_step = 0;
            if (iso_resistance < limit) {
                if (iso_fail_count < 3) {
                    iso_fail_count++;
                    iso_step = 0;
                } else {
                    fault_words.fault_stop1.bit.insulation = 1;
                    run_status.bit.iso_test_done = 1;
                }
            } else {
                fault_words.fault_stop1.bit.insulation = 0;
                run_status.bit.iso_test_done = 1;
            }
        }
    } else {
        iso_step = 0;
        iso_sample = 0.0f;
    }
}

/* Which PV inputs are live (off at 90.0 V or less, on above 120.0 V), as pv_input_mode: one input,
   both on one source (pv_mode_cfg 1), both separate, or none. A change between one and two asks
   for a rescan. */
void pv_input_detect(void)
{
    if (dc_meas.pv1_v <= 900.0f) {
        pv1_present = 0;
    } else if (dc_meas.pv1_v > 1200.0f) {
        pv1_present = 1;
    }
    if (dc_meas.pv2_v <= 900.0f) {
        pv2_present = 0;
    } else if (dc_meas.pv2_v > 1200.0f) {
        pv2_present = 1;
    }
    if (pv1_present == 1 && pv2_present == 0) {
        if (dsp_settings.pv_input_mode >= 3) {
            mppt.rescan = RESCAN_REQUEST;
        }
        dsp_settings.pv_input_mode = PV_IN_ONE;
        pv_detect_state = PV_DETECTED;
        pv_detect_retry = 0;
    } else if (pv1_present == 0 && pv2_present == 1) {
        if (dsp_settings.pv_input_mode >= 3) {
            mppt.rescan = RESCAN_REQUEST;
        }
        dsp_settings.pv_input_mode = PV_IN_TWO;
        pv_detect_state = PV_DETECTED;
        pv_detect_retry = 0;
    } else if (pv1_present == 0 && pv2_present == 0) {
        mppt.rescan = RESCAN_REQUEST;
        dsp_settings.pv_input_mode = PV_IN_NONE;
        pv_detect_state = PV_DETECTED;
        pv_detect_retry = 0;
    } else {
        if (dsp_settings.pv_input_mode < 3) {
            if (op_state == OP_GRID_PV || op_state == OP_EPS_PV || mppt_flags.flags.bit.pv_trial == 1) {
                mppt.rescan = RESCAN_REQUEST;
            }
            pv_detect_retry++;
            if (pv_detect_retry < 3) {
                return;
            }
            pv_detect_retry = 0;
        }
        if (cfg.pv_mode_cfg == 1) {
            dsp_settings.pv_input_mode = PV_IN_PARALLEL;
            pv_detect_state = PV_DETECTED;
        } else {
            dsp_settings.pv_input_mode = PV_IN_SEPARATE;
            pv_detect_state = PV_DETECTED;
        }
    }
}

/* Runs the PV input detection in the PV run modes. */
void pv_input_detect_run(void)
{
    if (dsp_settings.run_mode_req == OP_GRID_PV || dsp_settings.run_mode_req == OP_EPS_PV || mppt_flags.flags.bit.pv_trial == 1) {
        pv_input_detect();
    }
}

/* Per PV input, boost on or off, and the bus voltage reference. A boost that is off stays off
   while the MPPT reference is within 20.0 V of the bus reference or above it. While one runs, the
   bus reference is kept 30.0 V above the MPPT reference. */
void pv_boost_select(void)
{
    float v_ref;
    unsigned int boost1;
    unsigned int boost2;
    v_ref = 0.0f;
    boost1 = 0;
    boost2 = 0;
    v_ref = dc_meas.bus_v_ref;
    if (op_state == OP_GRID_PV || op_state == OP_EPS_PV || mppt_flags.flags.bit.pv_trial == 1) {
        if (dsp_settings.pv_input_mode == PV_IN_ONE) {
            if (pv1_boost_on == 0) {
                if (mppt.pv1_ref >= dc_meas.bus_v_ref - 200.0f) {
                    v_ref = mppt.pv1_ref;
                    boost1 = 0;
                } else {
                    boost1 = 1;
                }
            } else if (mppt.pv1_ref < dc_meas.bus_v_ref) {
                if (v_ref < mppt.pv1_ref + 300.0f) {
                    v_ref = mppt.pv1_ref + 300.0f;
                }
                boost1 = 1;
            } else {
                v_ref = mppt.pv1_ref;
                boost1 = 0;
            }
            boost2 = 0;
        } else if (dsp_settings.pv_input_mode == PV_IN_TWO) {
            if (pv2_boost_on == 0) {
                if (mppt.pv2_ref >= dc_meas.bus_v_ref - 200.0f) {
                    boost2 = 0;
                    v_ref = mppt.pv2_ref;
                } else {
                    boost2 = 1;
                }
            } else if (mppt.pv2_ref < dc_meas.bus_v_ref) {
                if (v_ref < mppt.pv2_ref + 300.0f) {
                    v_ref = mppt.pv2_ref + 300.0f;
                }
                boost2 = 1;
            } else {
                v_ref = mppt.pv2_ref;
                boost2 = 0;
            }
            boost1 = 0;
        } else if (dsp_settings.pv_input_mode == PV_IN_PARALLEL) {
            if (pv1_boost_on == 0 && pv2_boost_on == 0) {
                if (mppt.pv1_ref >= dc_meas.bus_v_ref - 200.0f) {
                    v_ref = mppt.pv1_ref;
                    boost1 = 0;
                    boost2 = 0;
                } else {
                    boost1 = 1;
                    boost2 = 1;
                }
            } else if (mppt.pv1_ref < dc_meas.bus_v_ref) {
                if (v_ref < mppt.pv1_ref + 300.0f) {
                    v_ref = mppt.pv1_ref + 300.0f;
                }
                boost1 = 1;
                boost2 = 1;
            } else {
                v_ref = mppt.pv1_ref;
                boost1 = 0;
                boost2 = 0;
            }
        } else if (dsp_settings.pv_input_mode == PV_IN_SEPARATE && (pv_detect_state == PV_DETECTED || pv_detect_state == 2)) {
            if (pv1_boost_on == 0 && pv2_boost_on == 0) {
                if (mppt.pv1_ref >= mppt.pv2_ref) {
                    if (mppt.pv1_ref < dc_meas.bus_v_ref - 200.0f) {
                        boost1 = 1;
                    } else {
                        v_ref = mppt.pv1_ref;
                        boost1 = 0;
                    }
                    boost2 = 1;
                } else {
                    if (mppt.pv2_ref < dc_meas.bus_v_ref - 200.0f) {
                        boost2 = 1;
                    } else {
                        v_ref = mppt.pv2_ref;
                        boost2 = 0;
                    }
                    boost1 = 1;
                }
            } else if (mppt.pv1_ref >= mppt.pv2_ref) {
                if (mppt.pv1_ref < dc_meas.bus_v_ref - 200.0f) {
                    if (v_ref < mppt.pv1_ref + 300.0f) {
                        v_ref = mppt.pv1_ref + 300.0f;
                    }
                    boost1 = 1;
                } else {
                    v_ref = mppt.pv1_ref;
                    boost1 = 0;
                }
                boost2 = 1;
            } else {
                if (mppt.pv2_ref < dc_meas.bus_v_ref) {
                    if (v_ref < mppt.pv2_ref + 300.0f) {
                        v_ref = mppt.pv2_ref + 300.0f;
                    }
                    boost2 = 1;
                } else {
                    v_ref = mppt.pv2_ref;
                    boost2 = 0;
                }
                boost1 = 1;
            }
            if (op_state == OP_EPS_PV && 0.0f == ac.batt_max_charge_current) {
                boost1 = 0;
                boost2 = 0;
            }
        }
        pv1_boost_on = boost1;
        pv2_boost_on = boost2;
    } else if (dsp_settings.pv_input_mode == PV_IN_ONE) {
        if (mppt.pv1_ref >= v_ref) {
            v_ref = mppt.pv1_ref;
        }
    } else if (dsp_settings.pv_input_mode == PV_IN_TWO) {
        if (mppt.pv2_ref >= v_ref) {
            v_ref = mppt.pv2_ref;
        }
    } else if (dsp_settings.pv_input_mode == PV_IN_SEPARATE) {
        if (mppt.pv1_ref >= v_ref) {
            v_ref = mppt.pv1_ref;
        }
        if (mppt.pv2_ref >= v_ref) {
            v_ref = mppt.pv2_ref;
        }
    } else if (dsp_settings.pv_input_mode == PV_IN_PARALLEL) {
        if (mppt.pv1_ref >= v_ref) {
            v_ref = mppt.pv1_ref;
        }
    } else {
        v_ref = max3f(v_ref, mppt.pv1_ref, mppt.pv2_ref);
    }
    DINT;
    if (dsp_settings.run_mode_req == OP_GRID_PV || dsp_settings.run_mode_req == OP_EPS_PV) {
        grid_ictl_blk.bus_v_ref = v_ref;
    } else {
        grid_ictl_blk.bus_v_ref = dc_meas.bus_v_ref;
    }
    EINT;
}

/* PV over-voltage (fault_stop1.pv_ov) and PV present or absent (fault_pv.no_pv). In OP_GRID_BATT
   the PV first runs on trial (mppt_flags.pv_trial): after 3000 passes (1 minute) no_pv clears when
   an input gives 30 W or more; else the trial ends. */
void pv_voltage_check(void)
{
    unsigned int v_start;
    v_start = 1200;
    v_start = cfg.pv_start_voltage;
    dc_meas.pv_v_max = dc_meas.pv1_v > dc_meas.pv2_v ? dc_meas.pv1_v : dc_meas.pv2_v;
    if (0 == fault_words.fault_stop1.bit.pv_ov) {
        if (dc_meas.pv_v_max > rating_params.pv_ov_limit) {
            pv_ov_count++;
            if (pv_ov_count > 5) {
                pv_ov_count = 0;
                fault_words.fault_stop1.bit.pv_ov = 1;
            }
        } else {
            pv_ov_count = 0;
        }
    } else if (dc_meas.pv1_v + 150.0f < rating_params.pv_ov_limit && dc_meas.pv2_v + 150.0f < rating_params.pv_ov_limit) {
        pv_ov_clear_count++;
        if (pv_ov_clear_count >= 500) {
            fault_words.fault_stop1.bit.pv_ov = 0;
            pv_ov_clear_count = 0;
        }
    } else {
        pv_ov_clear_count = 0;
    }
    if (batt_cal_stage != 0 && dsp_settings.batt_force_mode == BATT_FORCE_DISCHARGE) {
        fault_words.fault_pv.bit.no_pv = 1;
    } else if (0 == fault_words.fault_pv.bit.no_pv) {
        if (op_state == OP_GRID_PV || op_state == OP_EPS_PV) {
            v_start = 1050;
        }
        if (dc_meas.pv1_v < (float)v_start && dc_meas.pv2_v < (float)v_start) {
            pv_low_count++;
            if (pv_low_count > 50) {
                fault_words.fault_pv.bit.no_pv = 1;
                pv_low_count = 0;
            }
        } else {
            pv_low_count = 0;
        }
    } else if (dc_meas.pv1_v > dc_meas.bus_v_ref - 100.0f || dc_meas.pv2_v > dc_meas.bus_v_ref - 100.0f) {
        pv_restart_count++;
        if (pv_restart_count > 50) {
            pv_restart_count = 0;
            mppt_flags.flags.bit.pv_trial = 0;
            fault_words.fault_pv.bit.no_pv = 0;
        }
    } else {
        pv_restart_count = 0;
        if (!(mppt_flags.flags.all & PV_TRIAL_M)) {
            if (dc_meas.pv1_v >= (float)cfg.pv_start_voltage || dc_meas.pv2_v >= (float)cfg.pv_start_voltage) {
                if (op_state == OP_GRID_BATT) {
                    pv_back_count++;
                    if (pv_back_count > 50) {
                        mppt_flags.flags.bit.restart = 1;
                        mppt_flags.flags.bit.pv_trial = 1;
                        pv_back_count = 0;
                    }
                } else {
                    pv_low_count++;
                    if (pv_low_count > 50) {
                        fault_words.fault_pv.bit.no_pv = 0;
                        pv_low_count = 0;
                    }
                }
            }
        } else if (op_state == OP_GRID_BATT) {
            if (dc_meas.pv1_v >= 1050.0f || dc_meas.pv2_v >= 1050.0f) {
                pv_low_wait_count++;
                if (pv_low_wait_count > 3000) {
                    pv_low_wait_count = 0;
                    if (dc_meas.pv1_p >= 30000.0f || dc_meas.pv2_p >= 30000.0f) {
                        mppt_flags.flags.bit.pv_trial = 0;
                        fault_words.fault_pv.bit.no_pv = 0;
                    } else {
                        mppt_flags.flags.bit.pv_trial = 0;
                    }
                }
            } else {
                pv_low_wait_count = 0;
                mppt_flags.flags.bit.pv_trial = 0;
                DINT;
                pv_stop_all();
                EINT;
            }
        } else {
            pv_low_wait_count = 0;
            mppt_flags.flags.bit.pv_trial = 0;
            fault_words.fault_pv.bit.no_pv = 1;
        }
    }
}

/* DC bus over-voltage (fault_stop1.bus_ov, 20.0 V over bus_ov_limit for 5 passes), and EV0_STOP to
   the state machine when the bus stays 30.0 V below its reference for 50 passes on the grid. */
void bus_voltage_check(void)
{
    if (op_state >= OP_GRID_PV) {
        if (dc_meas.bus_v > dsp_settings.bus_ov_limit + 200.0f) {
            bus_ov_count++;
            if (bus_ov_count >= 5) {
                bus_ov_count = 500;
                fault_words.fault_stop1.bit.bus_ov = 1;
            }
        } else {
            bus_ov_count = 0;
        }
    }
    if (fault_words.fault_stop1.bit.bus_ov == 1 && dc_meas.bus_v < dsp_settings.bus_ov_limit - 100.0f) {
        if (bus_ov_count != 0) {
            bus_ov_count--;
        } else {
            fault_words.fault_stop1.bit.bus_ov = 0;
        }
    }
    if (fault_words.fault_grid1.bit.b3 == 1) {
        grid1b3_clear_count++;
        if (grid1b3_clear_count > 500) {
            grid1b3_clear_count = 0;
            fault_words.fault_grid1.bit.b3 = 0;
        }
    }
    if (op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
        if (dc_meas.bus_v + 300.0f < dc_meas.bus_v_ref) {
            if (bus_low_count < 50) {
                bus_low_count++;
            } else {
                bus_low_count = 0;
                os_post(TASK_STATE, EV0_STOP);
            }
        } else {
            bus_low_count = 0;
        }
    } else {
        bus_low_count = 0;
    }
}

/* An NTC over-temperature check whose two readings are the constant 2437 here, so it never
   trips. */
void ntc_temp_check(void)
{
    unsigned int spare5; /* match: never used, the image keeps its place on the stack */
    float ntc1;
    unsigned int spare3; /* match: never used, the image keeps its place on the stack */
    float ntc2;
    float hottest;
    ntc1 = 0.0f;
    ntc2 = 0.0f;
    hottest = 0.0f;
    ntc1 = 2437.0f;
    ntc2 = 2437.0f;
    hottest = ntc1 > ntc2 ? ntc1 : ntc2;
    if (0 == fault_words.fault_stop1.bit.ntc_temp) {
        if (hottest > 3350.0f) {
            ntc_count++;
            if (ntc_count > 500) {
                ntc_count = 500;
                fault_words.fault_stop1.bit.ntc_temp = 1;
            }
        }
    } else if (ntc_count != 0) {
        ntc_count--;
        if (ntc_count == 0) {
            fault_words.fault_stop1.bit.ntc_temp = 0;
        }
    }
    ntc1 = ntc_to_temp(ntc1);
    ntc2 = ntc_to_temp(ntc2);
}

/* Over-temperature of the heatsink (fault_stop1.heatsink_ot) and of the charger (charger_ot), 50
   passes over the limit, back after 500 passes 10.0 degrees under it; the battery temperature only
   counts. */
void temp_check(void)
{
    if (0 == fault_words.fault_stop1.bit.heatsink_ot) {
        if (dc_meas.heatsink_temp > rating_params.heatsink_temp_limit) {
            heatsink_temp_count++;
            if (heatsink_temp_count >= 50) {
                heatsink_temp_count = 500;
                fault_words.fault_stop1.bit.heatsink_ot = 1;
            }
        }
    } else if (dc_meas.heatsink_temp < rating_params.heatsink_temp_limit - 100.0f) {
        heatsink_temp_count--;
        if (heatsink_temp_count == 0) {
            heatsink_temp_count = 0;
            fault_words.fault_stop1.bit.heatsink_ot = 0;
        }
    }
    if (0 == fault_words.fault_stop1.bit.charger_ot) {
        if (dc_meas.charger_temp > rating_params.charger_temp_limit) {
            charger_temp_count++;
            if (charger_temp_count >= 50) {
                charger_temp_count = 500;
                fault_words.fault_stop1.bit.charger_ot = 1;
            }
        }
    } else if (dc_meas.charger_temp < rating_params.charger_temp_limit - 100.0f) {
        charger_temp_count--;
        if (charger_temp_count == 0) {
            charger_temp_count = 0;
            fault_words.fault_stop1.bit.charger_ot = 0;
        }
    }
    if (dc_meas.batt_temp > rating_params.batt_temp_limit) {
        batt_temp_count++;
        if (batt_temp_count >= 50) {
            batt_temp_count = 500;
        }
    } else if (dc_meas.batt_temp < rating_params.batt_temp_limit - 50.0f) {
        batt_temp_count--;
        if (batt_temp_count == 0) {
            batt_temp_count = 0;
        }
    }
}

/* The PV power limit: the rating, less a derating when the PV voltage is above its limit,
   filtered. */
void pv_power_limit_update(void)
{
    float v[4];
    float derate;
    float limit;
    unsigned int i;
    i = 0;
    derate = 0.0f;
    limit = 0.0f;
    v[0] = rating_params.pv_power_rated;
    v[1] = v[0];
    v[2] = v[1];
    if (dc_meas.pv_v_max > rating_params.pv_derate_voltage) {
        if (dc_meas.pv_v_max > 5700.0f) {
            derate = 24.0f;
        } else if (dc_meas.pv_v_max > rating_params.pv_derate_voltage + 400.0f) {
            derate = (dc_meas.pv_v_max - rating_params.pv_derate_voltage) * 0.1f * 0.2f;
        } else if (dc_meas.pv_v_max > rating_params.pv_derate_voltage) {
            derate = (dc_meas.pv_v_max - rating_params.pv_derate_voltage) * 0.1f * 0.06f;
        }
        limitf(&derate, 70.0f, 0.0f);
        v[3] = rating_params.pv_power_rated - derate * rating_params.pv_power_rated * 0.01f;
    } else {
        v[3] = v[2];
    }
    limit = rating_params.pv_power_rated;
    for (i = 0; i < 4; i++) {
        if (limit > v[i]) {
            limit = v[i];
        }
    }
    rating_params.pv_power_limit = rating_params.pv_power_limit * 0.6f + limit * 0.4f;
    limitf(&rating_params.pv_power_limit, rating_params.pv_power_rated, rating_params.pv_power_rated * 0.1f);
}

/* The filtered bus voltage (300 V to 570 V) and from it the modulation gain of the two bridge
   controllers. */
void bus_voltage_filter(void)
{
    float gain;
    gain = 0.0f;
    bus_v_filt = bus_v_filt * 0.5f + dc_meas.bus_v * 0.5f;
    limitf(&bus_v_filt, 5700.0f, 3000.0f);
    gain = (float)(int)pwm_period / bus_v_filt;
    DINT;
    eps_vctl_blk.mod_gain = gain;
    grid_ictl_blk.mod_gain = eps_vctl_blk.mod_gain;
    EINT;
}

/* A PV input under 30.0 V that carries more than 3.00 A: fault_stop1.pv1_short and pv2_short. */
void pv_short_check(void)
{
    if (dc_meas.pv1_v < 300.0f && dc_meas.pv1_i_raw > 300.0f) {
        if (pv1_short_count < 5) {
            pv1_short_count++;
        } else {
            fault_words.fault_stop1.bit.pv1_short = 1;
            pv1_short_count = 0;
        }
    } else if (dc_meas.pv1_v > 1200.0f) {
        fault_words.fault_stop1.bit.pv1_short = 0;
        pv1_short_count = 0;
    }
    if (dc_meas.pv2_v < 300.0f && dc_meas.pv2_i_raw > 300.0f) {
        if (pv2_short_count < 5) {
            pv2_short_count++;
        } else {
            fault_words.fault_stop1.bit.pv2_short = 1;
            pv2_short_count = 0;
        }
    } else if (dc_meas.pv2_v > 1200.0f) {
        fault_words.fault_stop1.bit.pv2_short = 0;
        pv2_short_count = 0;
    }
}

/* Flags for the MPPT when the PV power is over its limit (mppt_flags.pv1_limited and pv2_limited).
   Both compare the sum of the two inputs, so they go together. */
void pv_power_limit_flags(void)
{
    if (op_state >= OP_GRID_PV) {
        if (0 == mppt_flags.flags.bit.pv1_limited) {
            if (dc_meas.pv_p > rating_params.pv_power_limit) {
                pv1_plim_count++;
                if (pv1_plim_count > 25) {
                    pv1_plim_count = 0;
                    mppt_flags.flags.bit.pv1_limited = 1;
                }
            }
        } else if (dc_meas.pv_p < rating_params.pv_power_limit) {
            mppt_flags.flags.bit.pv1_limited = 0;
        }
        if (0 == mppt_flags.flags.bit.pv2_limited) {
            if (dc_meas.pv_p > rating_params.pv_power_limit) {
                pv2_plim_count++;
                if (pv2_plim_count > 25) {
                    pv2_plim_count = 0;
                    mppt_flags.flags.bit.pv2_limited = 1;
                }
            }
        } else if (dc_meas.pv_p < rating_params.pv_power_limit) {
            mppt_flags.flags.bit.pv2_limited = 0;
        }
    } else {
        pv1_plim_count = 0;
        pv2_plim_count = 0;
    }
}

/* The insulation sense level, less a fixed offset while the grid is over 120.0 V. */
void pv_iso_offset(void)
{
    float v;
    v = dc_acc.iso * dc_acc.inv_n;
    if (ac.grid_v_cal > 1200.0f) {
        iso_level = v - 6.6226454f;
        if (iso_level < 0.0f) {
            iso_level = 0.0f;
        }
        state_flags.bit.iso_offset_on = 1;
    } else {
        iso_level = v;
        state_flags.bit.iso_offset_on = 0;
    }
}

/* The mean residual current in mA, also in A for the RCMU (ac.leak_mean_k). */
void meas_leak_mean(void)
{
    dc_meas.leak_mean = dc_acc.leak_i * dc_acc.inv_n;
    leak_mean_i = (int)dc_meas.leak_mean;
    ac.leak_mean_k = dc_meas.leak_mean * 0.001f;
}

/* PV voltages and currents from the DMA sums with their calibration words; small readings are
   set to zero. */
void meas_pv(void)
{
    float k1;
    float k2;
    k1 = 0.0f;
    k2 = 0.0f;
    dc_meas.pv1_v_raw = dc_acc.pv1_v * dc_acc.inv_n;
    dc_meas.pv2_v_raw = dc_acc.pv2_v * dc_acc.inv_n;
    if (cfg.cal_pv1_v >= CAL_MIN && cfg.cal_pv1_v <= CAL_MAX) {
        k1 = (float)cfg.cal_pv1_v * 0.0009765625f;
    } else {
        k1 = 1.0f;
    }
    if (cfg.cal_pv2_v >= CAL_MIN && cfg.cal_pv2_v <= CAL_MAX) {
        k2 = (float)cfg.cal_pv2_v * 0.0009765625f;
    } else {
        k2 = 1.0f;
    }
    dc_meas.pv1_v = dc_meas.pv1_v_raw * k1;
    dc_meas.pv2_v = dc_meas.pv2_v_raw * k2;
    DINT;
    meas_avg.pv1_v_k = k1;
    meas_avg.pv2_v_k = k2;
    EINT;
    dc_meas.pv_v_max = dc_meas.pv1_v > dc_meas.pv2_v ? dc_meas.pv1_v : dc_meas.pv2_v;
    dc_meas.pv_v_min = dc_meas.pv1_v > dc_meas.pv2_v ? dc_meas.pv2_v : dc_meas.pv1_v;
    dc_meas.pv1_i_raw = dc_acc.pv1_i * dc_acc.inv_n;
    dc_meas.pv2_i_raw = dc_acc.pv2_i * dc_acc.inv_n;
    limitu(&cfg.cal_pv1_i, CAL_MAX, CAL_MIN);
    dc_meas.pv1_i = (float)cfg.cal_pv1_i * dc_meas.pv1_i_raw * 0.0009765625f;
    limitu(&cfg.cal_pv2_i, CAL_MAX, CAL_MIN);
    dc_meas.pv2_i = (float)cfg.cal_pv2_i * dc_meas.pv2_i_raw * 0.0009765625f;
    if (dc_meas.pv1_i_raw < 0.0f) {
        dc_meas.pv1_i_raw = 0.0f;
    }
    if (dc_meas.pv2_i_raw < 0.0f) {
        dc_meas.pv2_i_raw = 0.0f;
    }
    if (dc_meas.pv1_i < 0.0f) {
        dc_meas.pv1_i = 0.0f;
    }
    if (dc_meas.pv2_i < 0.0f) {
        dc_meas.pv2_i = 0.0f;
    }
    if (dc_meas.pv1_v < 100.0f && dc_meas.pv1_i_raw < 30.0f) {
        dc_meas.pv1_v_raw = 0.0f;
        dc_meas.pv1_i_raw = 0.0f;
        dc_meas.pv1_v = 0.0f;
        dc_meas.pv1_i = 0.0f;
    }
    if (dc_meas.pv2_v < 100.0f && dc_meas.pv2_i_raw < 30.0f) {
        dc_meas.pv2_v_raw = 0.0f;
        dc_meas.pv2_i_raw = 0.0f;
        dc_meas.pv2_v = 0.0f;
        dc_meas.pv2_i = 0.0f;
    }
}

/* Filtered PV power of each input, with its calibration word, and the sum. */
void meas_pv_power(void)
{
    float p1_raw;
    float p2_raw;
    float p1;
    float p2;
    p1_raw = 0.0f;
    p2_raw = 0.0f;
    p1 = 0.0f;
    p2 = 0.0f;
    p1_raw = dc_meas.pv1_v * dc_meas.pv1_i_raw;
    p2_raw = dc_meas.pv2_v * dc_meas.pv2_i_raw;
    dc_meas.pv1_p_filt = dc_meas.pv1_p_filt * 0.6f + p1_raw * 0.4f;
    dc_meas.pv2_p_filt = dc_meas.pv2_p_filt * 0.6f + p2_raw * 0.4f;
    p1 = dc_meas.pv1_p_filt * 0.0009765625f;
    p2 = dc_meas.pv2_p_filt * 0.0009765625f;
    limitu(&cfg.cal_pv1_p, CAL_MAX, CAL_MIN);
    p1 = (float)cfg.cal_pv1_p * p1;
    limitu(&cfg.cal_pv2_p, CAL_MAX, CAL_MIN);
    p2 = (float)cfg.cal_pv2_p * p2;
    dc_meas.pv1_p = p1;
    dc_meas.pv2_p = p2;
    dc_meas.pv_p = p2 + dc_meas.pv1_p;
}

/* The DC bus voltage with its calibration word. */
void meas_bus_voltage(void)
{
    float v;
    float k;
    v = 0.0f;
    k = 0.0f;
    v = dc_acc.bus_v * dc_acc.inv_n;
    if (cfg.cal_bus_v >= CAL_MIN && cfg.cal_bus_v <= CAL_MAX) {
        k = (float)cfg.cal_bus_v * 0.0009765625f;
    } else {
        k = 1.0f;
    }
    dc_meas.bus_v = v * k;
    DINT;
    meas_avg.bus_v_k = k;
    EINT;
}

/* An NTC reading to 0.1 degree units, by straight lines. */
float ntc_to_temp(float x)
{
    float t;
    float adc;
    t = 0.0f;
    adc = x;
    if (adc < 408.0f) {
        t = 1451.0f - adc * 1.1098633f;
        return t;
    } else if (adc < 528.0f) {
        t = 1344.0f - adc * 0.84375f;
        return t;
    } else if (adc < 685.0f) {
        t = 1242.0f - adc * 0.6464844f;
        return t;
    } else if (adc < 885.0f) {
        t = 1146.0f - adc * 0.5053711f;
        return t;
    } else if (adc < 1134.0f) {
        t = 1059.0f - adc * 0.40600586f;
        return t;
    } else if (adc < 1429.0f) {
        t = 987.0f - adc * 0.3413086f;
        return t;
    } else if (adc < 1760.0f) {
        t = 933.0f - adc * 0.30273438f;
        return t;
    } else if (adc < 2106.0f) {
        t = 909.0f - adc * 0.2890625f;
        return t;
    } else if (adc < 2437.0f) {
        t = 933.0f - adc * 0.3005371f;
        return t;
    } else if (adc < 2959.0f) {
        t = 1133.0f - adc * 0.3828125f;
        return t;
    } else {
        return 0.0f;
    }
}

/* Clears the DC sums and the MPPT state and sets the MPPT step and thresholds. */
void meas_init(void)
{
    memset(&dc_acc_isr, 0, sizeof(dc_acc_isr));
    memset(&dc_acc, 0, sizeof(dc_acc));
    memset(&mppt, 0, sizeof(mppt));
    memset(&mppt_flags, 0, sizeof(mppt_flags));
    mppt.v_step = 30.0f;
    mppt.p_hyst = 30000.0f;
    mppt.pv1_sweep_steps = 50;
    mppt.pv2_sweep_steps = 50;
    mppt_flags.flags.bit.pv1_sweep = 1;
    mppt_flags.flags.bit.pv2_sweep = 1;
    mppt_flags.flags.bit.restart = 1;
    dc_acc.n = 384;
    dc_acc_isr.n = 384;
}

/* In EPS operation: fault_eps.eps_bus_low when the bus is under 79 % (150 passes) or 75 % (5
   passes) of the peak of the nominal voltage, or less than 20.0 V above hv_v (50 passes). */
void eps_bus_voltage_check(void)
{
    float v_peak;
    v_peak = 0.0f;
    if (op_state == OP_EPS_PV || op_state == OP_EPS_BATT) {
        v_peak = 1.4142135f * rating_params.grid_v_nominal;
        if (dc_meas.bus_v < v_peak * 0.79f) {
            eps_bus_uv_slow_count++;
            if (eps_bus_uv_slow_count >= 150) {
                eps_bus_uv_slow_count = 0;
                fault_words.fault_eps.bit.eps_bus_low = 1;
            }
        } else {
            eps_bus_uv_slow_count = 0;
        }
        if (dc_meas.bus_v < v_peak * 0.75f) {
            eps_bus_uv_fast_count++;
            if (eps_bus_uv_fast_count >= 5) {
                eps_bus_uv_fast_count = 0;
                fault_words.fault_eps.bit.eps_bus_low = 1;
            }
        } else {
            eps_bus_uv_fast_count = 0;
        }
        if (dc_meas.bus_v < dc_meas.hv_v + 200.0f) {
            eps_bus_vs_hv_count++;
            if (eps_bus_vs_hv_count >= 50) {
                eps_bus_vs_hv_count = 0;
                fault_words.fault_eps.bit.eps_bus_low = 1;
            }
        } else {
            eps_bus_vs_hv_count = 0;
        }
    } else {
        eps_bus_uv_fast_count = 0;
        eps_bus_uv_slow_count = 0;
        eps_bus_vs_hv_count = 0;
    }
}

/* Lets the insulation test run again 3000 ticks (30 s, task 3 ticks every 10 ms) after its fault.
   */
void iso_fault_clear(void)
{
    if (fault_words.fault_stop1.bit.insulation == 1) {
        iso_fault_timer++;
        if (iso_fault_timer > 3000) {
            iso_fault_timer = 0;
            run_status.bit.iso_test_done = 0;
            fault_words.fault_stop1.bit.insulation = 0;
        }
    }
}
