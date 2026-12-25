// cflags: -Ooff
/* connect.c: task7: the countdown before a start, and the watchdogs that end in restart_pin_set. */
#include "globals.h"

// ebss-begin
unsigned int update_end_cnt = 0;
unsigned int connect_bad_cnt = 0;
unsigned int connect_good_cnt = 0;
unsigned int unused_B07F;
unsigned int link_loss_cnt = 0;
unsigned int power_check_wait = 0;
// ebss-end

/* Every 500 ms: the countdown to a start. It starts again when the grid is outside the connection
   window (HR79 to HR82) for 4 passes. At 2 it lets the bus precharge from PV or from the battery,
   and when the bus is up, the insulation and the leakage test are passed, it runs the start
   sequence, one step a pass. */
void connect_tick(void)
{
    if (trip_timer != 0 && trip_timer < 100) {
        trip_timer++;
    }
    if (pv_both == PV_BOTH_YES) {
        if (pv_stage_on == 1) {
            if (pv_both_time < 20) {
                pv_both_time++;
            }
        } else if (pv_both_time < 20) {
            pv_both_time = 0;
        }
    }
    if (run_enable == 1) {
        if (auto_test_state == AT_OFF && grid_connected == 1 && pv_bus_mode_now == PV_BUS_NORMAL) {
            if (grid_v_rms > v_high_c || grid_v_rms < v_low_c || grid_freq > f_high_c || grid_freq < f_low_c) {
                if (connect_good_cnt < 4) {
                    connect_good_cnt = 0;
                }
                if (connect_bad_cnt < 4) {
                    connect_bad_cnt++;
                }
                if (connect_bad_cnt >= 4) {
                    connect_restart();
                    connect_good_cnt = 0;
                }
            } else {
                if (connect_bad_cnt < 4) {
                    connect_bad_cnt = 0;
                }
                if (connect_good_cnt < 4) {
                    connect_good_cnt++;
                }
                if (connect_good_cnt >= 4) {
                    connect_bad_cnt = 0;
                }
            }
        }
        if (connect_countdown != 0 || connect_step != 0) {
            if (pv_ok == 1 && (grid_connected == 1 || (grid_connected == 0 && batt_mode != BATT_IDLE && batt_mode <= BATT_FLOAT))) {
                if (connect_countdown == 2) {
                    if (iso_ok == 1) {
                        precharge_on = 1;
                        pv1_i_start = pv1_i;
                        pv2_i_start = pv2_i;
                    } else {
                        pv_stage_stop();
                        connect_countdown = 3;
                    }
                }
            } else if (batt_ok == 1 && dcdc_mode == DCDC_OFF && connect_countdown == 2 && batt_mode == BATT_DISCHARGE) {
                dcdc_start_discharge();
            }
            if (connect_countdown >= 2) {
                connect_countdown--;
            }
            if ((batt_cal_request != 1 || grid_connected != 1) && precharge_on != 1 && dcdc_mode != DCDC_DISCHARGE && connect_countdown < 2) {
                connect_countdown = 2;
            }
            if (batt_cal_request == 1 && connect_countdown <= 2 && grid_connected == 1) {
                if (connect_step == 0) {
                    connect_step = 1;
                }
                connect_grid_step(connect_step);
                if (connect_countdown < 2) {
                    connect_countdown = 0;
                }
            } else if (bus_v_ref < bus_v + 100 && connect_countdown < 2 && iso_ok == 1 && leak_test_ok == 1 && (dcdc_running == 1 || precharge_on == 1)) {
                if (grid_connected == 1) {
                    if (connect_step == 0) {
                        connect_step = 1;
                    }
                    if (ups.active != 1) {
                        connect_grid_step(connect_step);
                        stop_trace |= STOP_GRID_START;
                    }
                } else if (grid_connected == 0) {
                    if (pv_ok == 1) {
                        if (batt_ok == 1) {
                            if (batt_mode != BATT_IDLE && batt_mode <= BATT_FLOAT) {
                                connect_step = 0;
                                pv_stage_stop();
                                if (pv_ok == 1) {
                                    pv_stage_on = 1;
                                }
                                dcdc_start_charge();
                            } else if (batt_mode == BATT_DISCHARGE) {
                                if (connect_step == 0) {
                                    connect_step = 1;
                                }
                                connect_eps_step(connect_step);
                            }
                        }
                    } else {
                        if (connect_step == 0) {
                            connect_step = 1;
                        }
                        connect_eps_step(connect_step);
                    }
                }
                if (connect_countdown < 2) {
                    connect_countdown = 0;
                }
            }
        }
    }
    if (dci_fault_timer != 0) {
        dci_fault_timer++;
        if (dci_fault_timer > 1200) {
            dci_fault_cnt = 0;
            dci_fault_timer = 0;
        }
    }
}

/* The number of the lowest set bit, 1 to 32; 0 for none. */
unsigned int lowest_bit(long word)
{
    long mask;
    unsigned int bit;
    if (word == 0) {
        return 0;
    } else {
        bit = 1;
        mask = 1;
        while (bit <= 32) {
            if ((word & mask) != 0) {
                return bit;
            }
            bit++;
            mask = mask << 1;
        }
        return 0;
    }
}

/* Restarts after a BMS update: 11 passes after "END" in the relayed data, or after 600 passes (300
   s) without a byte from the BMS, since sci_rx clears the timer. */
void update_watch(void)
{
    if (update_tail[0] == 69 && update_tail[1] == 78 && update_tail[2] == 68) {
        if (update_end_cnt < 10) {
            update_end_cnt++;
        } else {
            update_end_cnt = 0;
            restart_pin_set(1);
        }
    } else {
        update_end_cnt = 0;
    }
    if (bms_update_active == 1) {
        bms_update_timer++;
        if (bms_update_timer > 600) {
            bms_update_timer = 0;
            restart_pin_set(1);
        }
    } else {
        bms_update_timer = 0;
    }
}

/* Restarts after 120 passes (60 s) of FAULT_ARM_LINK. */
void link_loss_watch(void)
{
    if (fault_test(FAULT_ARM_LINK) != 0) {
        if (link_loss_cnt < 120) {
            link_loss_cnt++;
        } else {
            link_loss_cnt = 0;
            restart_pin_set(1);
        }
    } else {
        link_loss_cnt = 0;
    }
}

/* Every 500 ms: watchdogs, the mean PV power and the connection countdown. match: fault_code is
   written only while the PV stage is off. */
void task7(void)
{
    unsigned int events;
    while (arm_pages_seen != ARM_PAGES_ALL) {
        link_loss_watch();
        os_wait(0);
    }
    for (;;) {
        events = os_wait(0);
        if ((events & EVM_TICK)) {
            if (power_check_wait < 8) {
                power_check_wait++;
            } else {
                power_check_on = 1;
            }
        }
        if (bus_ov_wait < 5) {
            bus_ov_wait++;
        }
        if (cfg_changed_flags == 3) {
            restart_pin_set(1);
        }
        link_loss_watch();
        update_watch();
        if (pv_stage_on == 1) {
            pv1_p = (long)mean_u(pv1_p_avg_sum, pv_p_avg_cnt);
            pv2_p = (long)mean_u(pv2_p_avg_sum, pv_p_avg_cnt);
            pv1_p_avg_sum = 0;
            pv2_p_avg_sum = 0;
            pv_p_avg_cnt = 0;
        } else {
            pv1_p = 0;
            pv1_p_avg_sum = 0;
            pv2_p = 0;
            pv2_p_avg_sum = 0;
            pv_p_avg_cnt = 0;
            fault_code = lowest_bit(fault_word);
        }
        connect_tick();
    }
}
