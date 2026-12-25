// cflags: -Ooff
/* connect.c: task7: the countdown before a start, and the watchdogs that end in restart_pin_set. */
#include "globals.h"

// ebss-begin
unsigned int var_B07E = 0;
unsigned int var_B07A = 0;
unsigned int var_B07B = 0;
unsigned int var_B07F;
unsigned int var_B07C = 0;
unsigned int var_B07D = 0;
// ebss-end

/* countdown and choice of start */
void connect_tick(void)
{
    if (trip_timer != 0 && trip_timer < 100) {
        trip_timer++;
    }
    if (pv_both == 4) {
        if (pv_stage_on == 1) {
            if (pv_both_time < 20) {
                pv_both_time++;
            }
        } else if (pv_both_time < 20) {
            pv_both_time = 0;
        }
    }
    if (run_enable == 1) {
        if (auto_test_state == 0 && grid_connected == 1 && pv_bus_mode_now == 0) {
            if (grid_v_rms > v_high_c || grid_v_rms < v_low_c || grid_freq > f_high_c || grid_freq < f_low_c) {
                if (var_B07B < 4) {
                    var_B07B = 0;
                }
                if (var_B07A < 4) {
                    var_B07A++;
                }
                if (var_B07A >= 4) {
                    connect_restart();
                    var_B07B = 0;
                }
            } else {
                if (var_B07A < 4) {
                    var_B07A = 0;
                }
                if (var_B07B < 4) {
                    var_B07B++;
                }
                if (var_B07B >= 4) {
                    var_B07A = 0;
                }
            }
        }
        if (connect_countdown != 0 || connect_step != 0) {
            if (pv_ok == 1 && (grid_connected == 1 || (grid_connected == 0 && batt_mode != 0 && batt_mode <= 4))) {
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
            } else if (batt_ok == 1 && dcdc_mode == 0 && connect_countdown == 2 && batt_mode == 5) {
                dcdc_start_discharge();
            }
            if (connect_countdown >= 2) {
                connect_countdown--;
            }
            if ((batt_cal_request != 1 || grid_connected != 1) && precharge_on != 1 && dcdc_mode != 2 && connect_countdown < 2) {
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
                        stop_trace |= 32;
                    }
                } else if (grid_connected == 0) {
                    if (pv_ok == 1) {
                        if (batt_ok == 1) {
                            if (batt_mode != 0 && batt_mode <= 4) {
                                connect_step = 0;
                                pv_stage_stop();
                                if (pv_ok == 1) {
                                    pv_stage_on = 1;
                                }
                                dcdc_start_charge();
                            } else if (batt_mode == 5) {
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

/* 1 to 32, 0 for none */
unsigned int lowest_bit(long word)
{
    long s4;
    unsigned int s5;
    if (word == 0) {
        return 0;
    } else {
        s5 = 1;
        s4 = 1;
        while (s5 <= 32) {
            if ((word & s4) != 0) {
                return s5;
            }
            s5++;
            s4 = s4 << 1;
        }
        return 0;
    }
}

/* resets after END or 600 ticks of a BMS update */
void update_watch(void)
{
    if (update_tail[0] == 69 && update_tail[1] == 78 && update_tail[2] == 68) {
        if (var_B07E < 10) {
            var_B07E++;
        } else {
            var_B07E = 0;
            restart_pin_set(1);
        }
    } else {
        var_B07E = 0;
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

/* resets after a lost ARM link */
void link_loss_watch(void)
{
    if (fault_test(FAULT_ARM_LINK) != 0) {
        if (var_B07C < 120) {
            var_B07C++;
        } else {
            var_B07C = 0;
            restart_pin_set(1);
        }
    } else {
        var_B07C = 0;
    }
}

/* connection countdown and watchdogs */
void task7(void)
{
    unsigned int events;
    while (arm_pages_seen != 127) {
        link_loss_watch();
        os_wait(0);
    }
    for (;;) {
        events = os_wait(0);
        if ((events & 1)) {
            if (var_B07D < 8) {
                var_B07D++;
            } else {
                var_A791 = 1;
            }
        }
        if (var_A7AF < 5) {
            var_A7AF++;
        }
        if (cfg_changed_flags == 3) {
            restart_pin_set(1);
        }
        link_loss_watch();
        update_watch();
        if (pv_stage_on == 1) {
            pv1_p = (long)mean_u(var_A8AE, var_A833);
            pv2_p = (long)mean_u(var_A8CC, var_A833);
            var_A8AE = 0;
            var_A8CC = 0;
            var_A833 = 0;
        } else {
            pv1_p = 0;
            var_A8AE = 0;
            pv2_p = 0;
            var_A8CC = 0;
            var_A833 = 0;
            fault_code = lowest_bit(fault_word);
        }
        connect_tick();
    }
}
