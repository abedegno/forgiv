// cflags: -Ooff
/* pv_task.c: task3, every half grid period: DC voltages, the insulation test before a start, bus and PV voltage
   protection, the precharge of the bus and the trackers of meas_mppt.c. */
#include "globals.h"

// ebss-begin
unsigned int iso_pv1_ratio = 0;
unsigned int iso_pv2_ratio = 0;
unsigned int iso_pv1_used = 0;
unsigned int iso_pv2_cnt = 0;
unsigned int pv_v_high = 0;
unsigned int iso_pv2_used = 0;
unsigned int iso_pv1_cnt = 0;
unsigned int iso_pv2_ok = 1;
unsigned int iso_pv1_low = 0;
unsigned int unused_B09B;
unsigned int iso_pv1_done = 0;
unsigned int precharge_duty = 0;
unsigned int iso_pv1_ok = 1;
unsigned int iso_pv2_low = 0;
unsigned int iso_mode_last = 0;
unsigned int pv_ov_clear_cnt = 0;
unsigned int iso_pv2_time = 0;
unsigned int iso_settle_cnt = 0;
unsigned int pv_ov_cnt = 0;
unsigned int iso_pv2_done = 0;
unsigned int bus_ov_cnt = 0;
unsigned int pv_ok_cnt = 0;
unsigned int pv_run_mode_last = 0;
unsigned int bus_ov_clear_cnt = 0;
unsigned int pv_check_wait = 0;
unsigned int iso_pv1_time = 0;
unsigned int bus_sag_cnt = 0;
unsigned int precharge_mode_last = 0;
// ebss-end

/* Empty in this version: nothing switches for the insulation test of PV1. */
void iso_relay1_set(unsigned int level)
{
}

/* Empty in this version: nothing switches for the insulation test of PV2. */
void iso_relay2_set(unsigned int level)
{
}

/* 1 when iso_adc is between iso_low and iso_high thousandths of the PV1 voltage. 5 bad readings in
   a row set FAULT_ISOLATION; 5 good ones, with slightly tighter limits, clear it. */
unsigned int iso_test_pv1(void)
{
    if (iso_pv1_cnt < 5) {
        if (iso_adc < (unsigned long)pv1_v * iso_low / 1000 || iso_adc > (unsigned long)pv1_v * iso_high / 1000) {
            if (iso_pv1_cnt < 5) {
                iso_pv1_cnt++;
            }
            if (iso_pv1_cnt == 5) {
                fault_set(FAULT_ISOLATION);
                iso_pv1_ok = 0;
                iso_at_fault = iso_adc;
            }
        } else {
            iso_pv1_cnt = 0;
        }
    } else if (iso_adc > pv1_v * ((unsigned long)iso_low + 1) / 1000 && iso_adc < pv1_v * ((unsigned long)iso_high - 4) / 1000) {
        if (iso_pv1_cnt < 10) {
            iso_pv1_cnt++;
        }
        if (iso_pv1_cnt == 10) {
            fault_clear(FAULT_ISOLATION);
            iso_pv1_ok = 1;
            iso_pv1_cnt = 0;
        }
    } else {
        iso_pv1_cnt = 5;
    }
    return iso_pv1_ok;
}

/* As iso_test_pv1, for PV2. */
unsigned int iso_test_pv2(void)
{
    if (iso_pv2_cnt < 5) {
        if (iso_adc < (unsigned long)pv2_v * iso_low / 1000 || iso_adc > (unsigned long)pv2_v * iso_high / 1000) {
            if (iso_pv2_cnt < 5) {
                iso_pv2_cnt++;
            }
            if (iso_pv2_cnt == 5) {
                fault_set(FAULT_ISOLATION);
                iso_pv2_ok = 0;
                iso_at_fault = iso_adc;
            }
        } else {
            iso_pv2_cnt = 0;
        }
    } else if (iso_adc > pv2_v * ((unsigned long)iso_low + 1) / 1000 && iso_adc < pv2_v * ((unsigned long)iso_high - 4) / 1000) {
        if (iso_pv2_cnt < 10) {
            iso_pv2_cnt++;
        }
        if (iso_pv2_cnt == 10) {
            fault_clear(FAULT_ISOLATION);
            iso_pv2_ok = 1;
            iso_pv2_cnt = 0;
        }
    } else {
        iso_pv2_cnt = 5;
    }
    return iso_pv2_ok;
}

/* The insulation test before a start: 200 passes to settle, then 600 for PV1 and 600 for PV2, of
   which the last 100 count. iso_low depends on the PV voltage and the grid, and adds both inputs'
   parts; iso_high is 390 on grid and 480 off. Skipped (iso_ok 1) with MODH_NO_ISO and when both
   inputs are in use more than 150.0 V apart. */
void iso_check(void)
{
    iso_pv1_ratio = (unsigned long)iso_adc * 1000 / pv1_v;
    iso_pv2_ratio = (unsigned long)iso_adc * 1000 / pv2_v;
    if ((module_h & MODH_NO_ISO) || iso_mode_last != (long)pv_input_mode || iso_ok == 1 || run_mode == RUN_ON || (pv_input_mode >= PV_IN_PARALLEL && (unsigned int)fabs((float)(int)(pv1_v - pv2_v)) > 1500)) {
        iso_relay1_set(0);
        iso_relay2_set(0);
        if ((module_h & MODH_NO_ISO) || (pv_input_mode >= PV_IN_PARALLEL && (unsigned int)fabs((float)(int)(pv1_v - pv2_v)) > 1500)) {
            iso_ok = 1;
        } else if (run_mode == RUN_ON || iso_mode_last != (long)pv_input_mode) {
            iso_ok = 0;
        }
        fault_clear(FAULT_ISOLATION);
        iso_pv1_cnt = 0;
        iso_pv2_cnt = 0;
        iso_pv1_used = 0;
        iso_pv2_used = 0;
        iso_pv1_done = 0;
        iso_pv2_done = 0;
        iso_pv1_time = 0;
        iso_pv2_time = 0;
        iso_mode_last = pv_input_mode;
        iso_settle_cnt = 0;
    } else {
        iso_mode_last = pv_input_mode;
        if (iso_pv1_done == 0 || iso_pv2_done == 0) {
            iso_ok = 0;
        }
        if (iso_settle_cnt < 200) {
            iso_settle_cnt++;
        } else {
            if (pv_input_mode == PV_IN_ONE || pv_input_mode >= PV_IN_PARALLEL) {
                iso_pv1_used = 1;
                if (pv_input_mode == PV_IN_ONE) {
                    iso_pv2_used = 0;
                    iso_pv2_done = 1;
                }
                if (pv1_v < 2000) {
                    if (grid_connected == 1) {
                        iso_pv1_low = 2;
                    } else {
                        iso_pv1_low = 12;
                    }
                } else if (pv1_v < 3000) {
                    if (grid_connected == 1) {
                        iso_pv1_low = 3;
                    } else {
                        iso_pv1_low = 13;
                    }
                } else if (grid_connected == 1) {
                    iso_pv1_low = 5;
                } else {
                    iso_pv1_low = 15;
                }
            } else {
                iso_pv1_used = 0;
                iso_pv1_done = 1;
                iso_pv1_low = 0;
            }
            if (pv_input_mode == PV_IN_TWO || pv_input_mode >= PV_IN_PARALLEL) {
                iso_pv2_used = 1;
                if (pv_input_mode == PV_IN_TWO) {
                    iso_pv1_used = 0;
                    iso_pv1_done = 1;
                }
                if (pv2_v < 2000) {
                    if (grid_connected == 1) {
                        iso_pv2_low = 2;
                    } else {
                        iso_pv2_low = 12;
                    }
                } else if (pv2_v < 3000) {
                    if (grid_connected == 1) {
                        iso_pv2_low = 3;
                    } else {
                        iso_pv2_low = 13;
                    }
                } else if (grid_connected == 1) {
                    iso_pv2_low = 5;
                } else {
                    iso_pv2_low = 15;
                }
            } else {
                iso_pv2_used = 0;
                iso_pv2_done = 1;
                iso_pv2_low = 0;
            }
            iso_low = iso_pv1_low + iso_pv2_low;
            if (grid_connected == 1) {
                iso_high = 390;
            } else {
                iso_high = 480;
            }
            if (iso_pv1_used == 0) {
                iso_relay1_set(0);
            }
            if (iso_pv2_used == 0) {
                iso_relay2_set(0);
            }
            if (iso_pv1_used == 1 && iso_pv1_done == 0 && iso_pv1_time < 600) {
                iso_pv1_time++;
                iso_relay1_set(1);
                if (iso_pv1_time + 100 > 600) {
                    if (iso_test_pv1() != 0) {
                        if (iso_pv1_time == 600) {
                            iso_pv1_done = 1;
                            iso_relay1_set(0);
                            iso_pv1_time = 0;
                        } else {
                            iso_pv1_done = 0;
                        }
                    } else {
                        iso_pv1_time = 500;
                        iso_pv1_done = 0;
                    }
                }
            }
            if (iso_pv2_used == 1 && iso_pv2_done == 0 && iso_pv1_done == 1 && iso_pv2_time < 600) {
                iso_pv2_time++;
                iso_relay2_set(1);
                if (iso_pv2_time + 100 > 600) {
                    if (iso_test_pv2() != 0) {
                        if (iso_pv2_time == 600) {
                            iso_pv2_done = 1;
                            iso_relay2_set(0);
                            iso_pv2_time = 0;
                        } else {
                            iso_pv2_done = 0;
                        }
                    } else {
                        iso_pv2_time = 500;
                        iso_pv2_done = 0;
                    }
                }
            }
            if (iso_pv1_done == 1 && iso_pv2_done == 1) {
                iso_ok = 1;
            } else {
                iso_ok = 0;
            }
        }
    }
}

/* FAULT_PV_V after 4 passes with an input above bus_v_limit, cleared after 250 passes 2.0 V below
   it. */
void pv_over_v_check(void)
{
    if (pv1_v > bus_v_limit || pv2_v > bus_v_limit) {
        if (pv_ov_cnt < 3) {
            pv_ov_cnt++;
        } else {
            fault_set(FAULT_PV_V);
            if (pv1_v > pv2_v) {
                pv_v_at_fault = pv1_v;
            } else {
                pv_v_at_fault = pv2_v;
            }
        }
    } else {
        pv_ov_cnt = 0;
    }
    if (fault_test(FAULT_PV_V) != 0) {
        if (bus_v_limit > pv1_v + 20 && bus_v_limit > pv2_v + 20) {
            pv_ov_clear_cnt++;
            if (pv_ov_clear_cnt >= 250) {
                fault_clear(FAULT_PV_V);
                pv_ov_clear_cnt = 0;
            }
        } else {
            pv_ov_clear_cnt = 0;
        }
    } else {
        pv_ov_clear_cnt = 0;
    }
}

/* FAULT_BUS_V after 3 passes more than 20.0 V above bus_v_limit, cleared after 250 passes 10.0 V
   below it. A bus more than 60.0 V under bus_v_floor for 5 passes is an overload when the battery
   feeds it off grid, and otherwise stops the inverter. */
void bus_v_check(void)
{
    if (bus_v > bus_v_limit + 200) {
        bus_ov_cnt++;
        if (bus_ov_cnt == 3) {
            fault_set(FAULT_BUS_V);
            bus_ov_cnt = 0;
        }
    } else {
        bus_ov_cnt = 0;
    }
    if (bus_v_limit > bus_v + 100) {
        bus_ov_clear_cnt++;
        if (bus_ov_clear_cnt >= 250) {
            fault_clear(FAULT_BUS_V);
            bus_ov_clear_cnt = 0;
        }
    } else {
        bus_ov_clear_cnt = 0;
    }
    if (bus_v_floor > bus_v + 600 && (bus_ramp_state == BUS_RAMP_DONE || dcdc_mode == DCDC_CHARGE) && (batt_cal_request == 0 || (batt_cal_request == 1 && dcdc_running == 1))) {
        bus_sag_cnt++;
        if (bus_sag_cnt >= 5) {
            bus_sag_cnt = 0;
            if (grid_connected == 0 && batt_mode == BATT_DISCHARGE) {
                if (ups.active != 1) {
                    overload_wait = 1000;
                    if (fault_test(FAULT_OVERLOAD) == 0 && overload_cnt < 5) {
                        overload_cnt++;
                    }
                    fault_set(FAULT_OVERLOAD);
                    overload_trace |= OVL_BUS_SAG;
                }
            } else {
                set_run_mode(RUN_WAIT);
                set_batt_mode(BATT_IDLE);
                stop_trace |= STOP_BUS_SAG;
            }
        }
    } else {
        bus_sag_cnt = 0;
    }
}

/* While precharge_on: raises the duty of the boost of the higher input step by step, to at most
   700, as long as the bus is below bus_v_ref and the input is less than 12.0 V above the bus. */
void boost_precharge(void)
{
    if (precharge_on == 0) {
        precharge_duty = 0;
    } else {
        if (precharge_mode_last != (long)pv_input_mode || trip_timer != 0) {
            precharge_duty = 0;
        }
        precharge_mode_last = pv_input_mode;
        if (pv1_v >= pv2_v) {
            pv_v_high = pv1_v;
        } else {
            pv_v_high = pv2_v;
        }
        if (bus_v < bus_v_ref && pv_v_high < bus_v + 120) {
            if (precharge_duty < 700) {
                if (pv1_v > pv_v_min || pv2_v > pv_v_min) {
                    if (precharge_duty < 500) {
                        precharge_duty += 5;
                    } else {
                        precharge_duty += 2;
                    }
                } else {
                    precharge_duty = 0;
                }
            } else {
                precharge_duty = 700;
            }
            if (pv_input_mode >= PV_IN_PARALLEL) {
                if (pv1_v > pv2_v) {
                    pv1_duty = precharge_duty;
                    pv2_duty = 0;
                    pv1_boost_on = 1;
                    pv2_boost_on = 0;
                } else {
                    pv1_duty = 0;
                    pv2_duty = precharge_duty;
                    pv1_boost_on = 0;
                    pv2_boost_on = 1;
                }
            } else if (pv_input_mode == PV_IN_TWO) {
                pv1_duty = 0;
                pv2_duty = precharge_duty;
                pv1_boost_on = 0;
                pv2_boost_on = 1;
            } else if (pv_input_mode == PV_IN_ONE) {
                pv1_duty = precharge_duty;
                pv2_duty = 0;
                pv1_boost_on = 1;
                pv2_boost_on = 0;
            } else {
                pv1_duty = 0;
                pv2_duty = 0;
                precharge_duty = 0;
                pv1_boost_on = 0;
                pv2_boost_on = 0;
            }
        } else {
            pv1_duty = 0;
            pv2_duty = 0;
            precharge_duty = 0;
            pv1_boost_on = 0;
            pv2_boost_on = 0;
        }
    }
}

/* Every half grid period (EVM_DC_SUMS): the DC voltages, the PV power, the ADC zeros once after
   start, then the checks, the insulation test, the precharge and the trackers. pv_ok needs 300
   passes (3 s at 50 Hz) above pv_start_v, 30000 after the PV voltage fell away while a boost ran
   before the start. After a request to the BMS it also turns the RS485 driver off again. */
void task3(void)
{
    unsigned int events;
    unsigned int pv_wait;
    pv_wait = 0;
    while (arm_pages_seen != ARM_PAGES_ALL) {
        os_wait(0);
    }
    for (;;) {
        events = os_wait(0);
        if ((events & EVM_DC_SUMS)) {
            if (pv_wait_long == 1) {
                pv_wait = 30000;
            } else {
                pv_wait = 300;
            }
            if (pv_stage_on == 0) {
                if (pv1_v > pv_start_v || pv2_v > pv_start_v) {
                    if (pv_ok == 0) {
                        if (pv_ok_cnt < pv_wait) {
                            pv_ok_cnt++;
                        } else {
                            pv_ok_cnt = 0;
                            pv_ok = 1;
                            pv_wait_long = 0;
                        }
                    } else {
                        pv_ok_cnt = 0;
                    }
                } else {
                    if (pv_run_mode_last == 0 && (pv1_boost_on == 1 || pv2_boost_on == 1)) {
                        pv_wait_long = 1;
                    }
                    pv_ok_cnt = 0;
                    pv_ok = 0;
                }
            } else {
                pv_ok_cnt = 0;
            }
            if ((batt_cal_request == 1 && grid_connected == 1) || soc_force_adjust == 1) {
                pv_ok = 0;
            }
            if (soc_force_adjust == 3) {
                pv_ok = 1;
            }
            pv_run_mode_last = run_mode;
            if (power_check_on == 1) {
                power_down_check();
            }
            if (pv_input_mode == PV_IN_PARALLEL) {
                pv1_i_max = pv_i_max << 2;
                pv2_i_max = pv_i_max << 2;
            } else {
                pv1_i_max = pv_i_max << 1;
                pv2_i_max = pv_i_max << 1;
            }
            inv_i_limit = 1800;
            if (adc_zero_cnt == 768) {
                adc_zero_cnt += 1;
                inv_i_zero = inv_i_zero_sum / 768;
                dci_zero = dci_zero_sum / 768;
                grid_v_zero = grid_v_zero_sum / 768;
                eps_v_zero = eps_v_zero_sum / 768;
                relay_v_zero = relay_v_zero_sum / 768;
                dcdc_i_zero = dcdc_i_zero_sum / 768;
                pv1_i_zero = pv1_i_zero_sum / 768;
                pv2_i_zero = pv2_i_zero_sum / 768;
                inv_i_zero_sum = 0;
                dci_zero_sum = 0;
                grid_v_zero_sum = 0;
                eps_v_zero_sum = 0;
                relay_v_zero_sum = 0;
                dcdc_i_zero_sum = 0;
                pv1_i_zero_sum = 0;
                pv2_i_zero_sum = 0;
                adc_zero_ready = 1;
            }
            pv1_v = mean_u(pv1_v_done, dc_samples);
            pv1_v = cal_apply((long)cal_offset0 * 10, pv1_v, cal_gain0);
            pv2_v = mean_u(pv2_v_done, (int)dc_samples);
            pv2_v = cal_apply((long)cal_offset2 * 10, pv2_v, cal_gain2);
            hv_v = mean_u(hv_v_done, (int)dc_samples);
            batt_v = mean_u(batt_v_done, (int)dc_samples);
            batt_v = cal_apply((long)cal_offset8 * 100, batt_v, cal_gain8);
            bus_v = mean_u(bus_v_done, (int)dc_samples);
            bus_v = cal_apply((long)cal_offset4 * 10, bus_v, cal_gain4);
            iso_adc = mean_u(iso_done, iso_samples);
            pv1_p_now = (unsigned long)pv1_v * pv1_i / 100;
            pv2_p_now = (unsigned long)pv2_v * pv2_i / 100;
            if (pv_stage_on == 0) {
                pv1_p_now = 0;
                pv2_p_now = 0;
            }
            if (pv_input_mode == PV_IN_PARALLEL && pv_stage_on == 1) {
                if (pv_lead_input == 1) {
                    if (pv1_i > pv2_i) {
                        pv2_share_trim++;
                    } else if (pv1_i < pv2_i) {
                        pv2_share_trim--;
                    }
                    if (pv2_boost_on == 0) {
                        pv2_share_trim = 0;
                    }
                } else if (pv_lead_input == 2) {
                    if (pv2_i > pv1_i) {
                        pv1_share_trim++;
                    } else if (pv2_i < pv1_i) {
                        pv1_share_trim--;
                    }
                    if (pv1_boost_on == 0) {
                        pv1_share_trim = 0;
                    }
                }
                if (pv1_share_trim > 1000) {
                    pv1_share_trim = 1000;
                } else if (pv1_share_trim < -1000) {
                    pv1_share_trim = 64536;
                }
                if (pv2_share_trim > 1000) {
                    pv2_share_trim = 1000;
                } else if (pv2_share_trim < -1000) {
                    pv2_share_trim = 64536;
                }
            } else {
                pv1_share_trim = 0;
                pv2_share_trim = 0;
            }
            if (pv_p_avg_cnt < 100U) {
                pv1_p_avg_sum += pv1_p_now;
                pv2_p_avg_sum += pv2_p_now;
                pv_p_avg_cnt++;
            }
            tbl_diff = bus_v - 3600;
            if (tbl_diff <= 0) {
                tbl_diff = 0;
            } else if (tbl_diff >= 2400) {
                tbl_diff = 2400;
            }
            tbl_idx = tbl_diff >> 5;
            if (tbl_idx >= 75) {
                tbl_idx = 75;
            } else if (tbl_idx == 0) {
                tbl_idx = 0;
            }
            bus_scale = bus_scale_tbl[tbl_idx];
            if (pv_check_wait < 5) {
                pv_check_wait++;
            }
            if (pv_check_wait == 5) {
                current_ramp_update();
                bus_v_check();
                pv_input_mode_update();
                pv_over_v_check();
                if (pv_input_mode != PV_IN_NONE && pv_ok == 1) {
                    iso_check();
                    boost_precharge();
                    mppt_run();
                } else {
                    fault_clear(FAULT_ISOLATION);
                    fault_clear(FAULT_PV_V);
                    pv_ok = 0;
                    iso_ok = 1;
                    pv_direct = 0;
                    pv_stage_stop();
                }
            }
        }
        if (bms_tx_state >= BMS_TX_SENT) {
            bms_tx_state++;
            if (bms_tx_state >= 4) {
                bms_tx_state = BMS_TX_IDLE;
                rs485_dir_set(0);
            }
        }
    }
}
