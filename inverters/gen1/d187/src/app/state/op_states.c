// cflags: -Ooff
#include <string.h>
#include "app.h"

/* ebss-begin */
unsigned int soft_start_timeout = 0;
unsigned int op_state = 0;
union state_flags_u state_flags;
unsigned int soft_start_state;
unsigned int soft_start_duty = 0;
unsigned int soft_start_step = 1;
unsigned int idle_wait_count = 0;
unsigned int precharge_cmp = 0;
unsigned int hw_version_pins = 0;
unsigned int idle_cal_wait_count = 0;
struct fault_words_t fault_words;
struct power_limits_t power_limits;
/* ebss-end */

/* Idle: everything off; waits for a run request. 500 passes (10 s) before a grid mode, where
   rcmu_enable also needs the self test passed: after a failed self test no grid mode starts. 1500
   passes (30 s) with a battery calibration request. */
void state0_idle(void)
{
    unsigned long ev;
    eps_vctl_init();
    pv_ctrl_init();
    grid_ctrl_init();
    dcdc_ctrl_init();
    converters_stop();
    run_status.bit.rcmu_ok = 0;
    ac.xA1 = 0;
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM0_UPDATE) {
            op_state = OP_UPDATE;
            break;
        } else if (ev & EVM0_STOP_FAULT) {
            op_state = OP_FAULT;
            break;
        } else if (ev & EVM_TICK) {
            hw_version_pins = GpioDataRegs.GPBDAT.bit.GPIO32 + (GpioDataRegs.GPBDAT.bit.GPIO33 << 1) + (GpioDataRegs.GPBDAT.bit.GPIO33 << 2);
            if (dsp_settings.run_mode_req == OP_UPDATE) {
                op_state = OP_UPDATE;
                break;
            } else if (dsp_settings.run_mode_req != OP_IDLE) {
                rating_apply();
                if (dsp_settings.run_mode_req == OP_GRID_PV || dsp_settings.run_mode_req == OP_GRID_BATT) {
                    idle_wait_count++;
                    if (idle_wait_count > 500) {
                        idle_wait_count = 0;
                        if (dsp_settings.rcmu_enable == 1) {
                            if (run_status.bit.rcmu_ok == 1) {
                                op_state = OP_START;
                                break;
                            }
                        } else {
                            op_state = OP_START;
                            break;
                        }
                    }
                } else {
                    idle_wait_count = 0;
                    if (!(fault_words.fault_batt.all & FB_BMS_LOST_M) && batt_cal_request == 1) {
                        idle_cal_wait_count++;
                        if (idle_cal_wait_count <= 1500) {
                            break;
                        }
                        idle_cal_wait_count = 0;
                        op_state = OP_START;
                        break;
                    } else {
                        idle_cal_wait_count = 0;
                        op_state = OP_START;
                        break;
                    }
                }
            } else {
                idle_wait_count = 0;
            }
        }
    }
}

/* Runs the start sequence of the mode asked for, until it returns the next state. */
void state1_start(void)
{
    unsigned long ev;
    unsigned int next;
    next = OP_START;
    run_status.bit.iso_test_done = 0;
    epwm_trip_clear();
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM0_UPDATE) {
            op_state = OP_UPDATE;
            break;
        } else if (ev & EVM0_STOP_FAULT) {
            op_state = OP_FAULT;
            break;
        } else if (ev & EVM0_STOP) {
            op_state = OP_IDLE;
            break;
        } else if (ev & EVM_TICK) {
            switch (dsp_settings.run_mode_req) {
            case OP_IDLE:
                next = OP_IDLE;
                break;
            case OP_GRID_PV:
                next = start_grid_pv();
                break;
            case OP_GRID_BATT:
                next = start_grid_batt();
                break;
            case OP_EPS_PV:
                next = start_eps_pv();
                break;
            case OP_EPS_BATT:
                next = start_eps_batt();
                break;
            case OP_FAULT:
                next = OP_FAULT;
                break;
            default:
                next = OP_START;
                break;
            }
            if (next != OP_START) {
                op_state = next;
                break;
            }
        }
    }
}

/* On grid with PV. match: a PV fault leaves the loop without a new state, so the task enters this
   function again. state_trace says why the state was left: the tens are the place (1
   start_grid_pv, 2 start_grid_batt, 3 start_eps_pv, 4 start_eps_batt, 5 state7, 6 state5, 7
   state6, 8 state8). Nothing reads it but the memory read-back. */
void state5_grid_pv(void)
{
    unsigned long ev;
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM0_UPDATE) {
            state_trace = 61;
            op_state = OP_UPDATE;
            break;
        } else if (ev & EVM0_STOP_FAULT) {
            state_trace = 62;
            op_state = OP_FAULT;
            break;
        } else if (ev & EVM0_STOP) {
            state_trace = 63;
            op_state = OP_IDLE;
            break;
        } else if (ev & EVM0_GRID_FAULT) {
            state_trace = 64;
            op_state = OP_IDLE;
            break;
        } else if (ev & EVM0_PV_FAULT) {
            state_trace = 65;
            DINT;
            pv_ctrl_reset();
            EINT;
            break;
        } else if (ev & EVM_TICK) {
            if (bms.soft_start_enable == 1) {
                if (soft_start() == 1) {
                    conv_mode = OP_GRID_PV;
                    if (dcdc_cc.start_ok == 0) {
                        dcdc_cc.start_ok = 1;
                    }
                } else {
                    conv_mode = CONV_OFF;
                }
            }
            if (dsp_settings.run_mode_req != OP_GRID_PV) {
                if (dsp_settings.run_mode_req == OP_GRID_BATT) {
                    state_trace = 66;
                    DINT;
                    pv_ctrl_reset();
                    EINT;
                    op_state = OP_GRID_BATT;
                    conv_mode = OP_GRID_BATT;
                    break;
                } else {
                    state_trace = 67;
                    op_state = OP_IDLE;
                    break;
                }
            }
        }
    }
}

/* On grid with the battery only. */
void state6_grid_batt(void)
{
    unsigned long ev;
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM0_STOP_FAULT) {
            state_trace = 71;
            op_state = OP_FAULT;
            break;
        } else if (ev & EVM0_STOP) {
            state_trace = 72;
            op_state = OP_IDLE;
            break;
        } else if (ev & EVM0_GRID_FAULT) {
            state_trace = 73;
            op_state = OP_IDLE;
            break;
        } else if (ev & EVM0_UPDATE) {
            state_trace = 74;
            op_state = OP_UPDATE;
            break;
        } else if (ev & EVM_TICK) {
            if (bms.soft_start_enable == 1) {
                if (soft_start() == 1) {
                    conv_mode = OP_GRID_BATT;
                } else {
                    conv_mode = CONV_OFF;
                }
            }
            if (dsp_settings.run_mode_req != OP_GRID_BATT) {
                state_trace = 75;
                op_state = OP_IDLE;
                break;
            }
        }
    }
}

/* Off grid (EPS) with PV. */
void state7_eps_pv(void)
{
    unsigned long ev;
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM0_UPDATE) {
            state_trace = 51;
            op_state = OP_UPDATE;
            break;
        } else if (ev & EVM0_STOP_FAULT) {
            state_trace = 52;
            op_state = OP_FAULT;
            break;
        } else if (ev & EVM0_STOP) {
            state_trace = 53;
            op_state = OP_IDLE;
            break;
        } else if (ev & EVM0_PV_FAULT) {
            state_trace = 54;
            op_state = OP_EPS_BATT;
            break;
        } else if (ev & EVM0_EPS_FAULT) {
            state_trace = 55;
            op_state = OP_IDLE;
            break;
        } else if (ev & EVM_TICK && dsp_settings.run_mode_req != OP_EPS_PV) {
            if (dsp_settings.run_mode_req == OP_EPS_BATT) {
                state_trace = 56;
                op_state = OP_EPS_BATT;
                break;
            } else {
                state_trace = 57;
                op_state = OP_IDLE;
                break;
            }
        }
    }
}

/* Off grid (EPS) with the battery only. */
void state8_eps_batt(void)
{
    unsigned long ev;
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM0_UPDATE) {
            state_trace = 81;
            op_state = OP_UPDATE;
            break;
        } else if (ev & EVM0_STOP_FAULT) {
            state_trace = 82;
            op_state = OP_FAULT;
            break;
        } else if (ev & EVM0_STOP) {
            state_trace = 83;
            op_state = OP_IDLE;
            break;
        } else if (ev & EVM0_EPS_FAULT) {
            state_trace = 84;
            op_state = OP_IDLE;
            break;
        } else if (ev & EVM_TICK && dsp_settings.run_mode_req != OP_EPS_BATT) {
            if (dsp_settings.run_mode_req == OP_EPS_PV) {
                state_trace = 85;
                op_state = OP_EPS_PV;
                break;
            } else {
                state_trace = 86;
                op_state = OP_IDLE;
                break;
            }
        }
    }
}

/* Stopped by a fault until no stop fault is left and the request changes. */
void state3_fault(void)
{
    unsigned long ev;
    DINT;
    inv_off();
    pv_stop_all();
    EINT;
    eps_vctl_init();
    pv_ctrl_init();
    dcdc_ctrl_init();
    grid_ctrl_init();
    converters_stop();
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM0_UPDATE) {
            op_state = OP_UPDATE;
            break;
        } else if (ev & EVM_TICK) {
            if (dsp_settings.run_mode_req != OP_FAULT && has_stop_fault() == 0) {
                op_state = OP_IDLE;
                break;
            }
        }
    }
}

/* Everything off; after about 100 ticks (2 s) the ARM link has stopped and EV0_BOOT enters the
   boot loader (boot_update). */
void state4_update(void)
{
    unsigned long ev;
    unsigned long ticks;
    ticks = 0;
    DINT;
    inv_off();
    pv_stop_all();
    EINT;
    eps_vctl_init();
    pv_ctrl_init();
    dcdc_ctrl_init();
    grid_ctrl_init();
    converters_stop();
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM0_BOOT) {
            DINT;
            boot_update();
            EINT;
        }
        if (ev & EVM_TICK) {
            ticks = 1 + ticks;
            if (ticks > 100) {
                ticks = 0;
                os_post(TASK_STATE, EV0_BOOT);
            }
        }
    }
}

/* Bridge, PV boosts and relays off, and the related flags cleared. */
void converters_stop(void)
{
    DINT;
    inv_off();
    pv_stop_all();
    relay_test_abort();
    relay_ctl.relay_b = RELAY_OFF;
    relay_ctl.relay_c = RELAY_OFF;
    EINT;
    mppt_flags.flags.bit.pv1_tracking = 0;
    mppt_flags.flags.bit.pv2_tracking = 0;
    ac.pf_x1000 = 1000;
    ac.pf_code = ac.pf_x1000 * 10 + 10000;
    run_status.bit.ramp_done = 0;
    state_flags.bit.bridge_test = 0;
    soft_start_state = SS_OFF;
    soft_start_phase = SSP_OFF;
    conv_mode = CONV_OFF;
}

/* The start on grid with PV: counts connect_countdown down while the grid is in range. Under 1000
   it raises the bus (from PV with a battery fault, else through the DC/DC stage), under 750 it
   tests the relays; at 1 it returns OP_GRID_PV. */
unsigned int start_grid_pv(void)
{
    unsigned long ev;
    dsp_settings.relay_test_pass = 0;
    dsp_settings.start_fault_entry = has_batt_fault();
    power_limits.precharge_step = PRECHARGE_START;
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM0_UPDATE) {
            state_trace = 11;
            return OP_UPDATE;
        } else if (ev & EVM0_STOP_FAULT) {
            state_trace = 12;
            return OP_FAULT;
        } else if (ev & EVM0_STOP) {
            state_trace = 13;
            return OP_IDLE;
        } else if (ev & EVM0_PV_FAULT) {
            state_trace = 14;
            return OP_IDLE;
        } else if (ev & EVM0_GRID_FAULT) {
            state_trace = 15;
            return OP_IDLE;
        } else if (ev & EVM_TICK) {
            dsp_settings.start_fault_now = has_batt_fault();
            if (dsp_settings.run_mode_req != OP_GRID_PV || dsp_settings.start_fault_now != (unsigned long)dsp_settings.start_fault_entry) {
                state_trace = 16;
                return OP_IDLE;
            } else if (dsp_settings.connect_countdown != 0) {
                if (grid_in_range() == 1 && (bms.soft_start_enable == 1 || dsp_settings.start_fault_now == 1)) {
                    dsp_settings.connect_countdown--;
                }
                if (dsp_settings.connect_countdown < 1000) {
                    if (dsp_settings.start_fault_now == 1) {
                        pv_boost_precharge();
                    } else if (soft_start() == 1) {
                        conv_mode = OP_GRID_PV;
                    } else {
                        conv_mode = CONV_OFF;
                    }
                }
                if (dsp_settings.connect_countdown < 750 && (dc_meas.bus_v + 150.0f > dc_meas.bus_v_ref && dsp_settings.start_fault_now == 1 || conv_mode == OP_GRID_PV && dsp_settings.start_fault_now == 0) && grid_freq_detected == 1 && grid_pll.locked == 1 && 0 == fault_words.fault_pv.bit.no_pv) {
                    if ((dsp_settings.iso_check_enable == 1 && run_status.bit.iso_test_done == 1 || dsp_settings.iso_check_enable == 0) && 0 == state_flags.bit.relay_test_done) {
                        relay_test_step();
                    }
                    if (state_flags.bit.relay_test_done == 1 && dsp_settings.connect_countdown == 1) {
                        power_limits.grid_start_done = 1;
                        mppt_flags.flags.bit.restart = 1;
                        rating_params.rated_ac_power = rating_params.grid_power_max_pv;
                        return OP_GRID_PV;
                    }
                }
            } else {
                state_trace = 17;
                grid_freq_detected = 0;
                return OP_IDLE;
            }
        }
    }
}

/* The start on grid with the battery; returns OP_GRID_BATT when done. */
unsigned int start_grid_batt(void)
{
    unsigned long ev;
    dsp_settings.relay_test_pass = 0;
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM0_UPDATE) {
            state_trace = 21;
            return OP_UPDATE;
        } else if (ev & EVM0_STOP_FAULT) {
            state_trace = 22;
            return OP_FAULT;
        } else if (ev & EVM0_STOP) {
            state_trace = 23;
            return OP_IDLE;
        } else if (ev & EVM0_GRID_FAULT) {
            state_trace = 24;
            return OP_IDLE;
        } else if (ev & EVM_TICK) {
            if (dsp_settings.run_mode_req != OP_GRID_BATT) {
                state_trace = 25;
                return OP_IDLE;
            } else {
                if (bms.soft_start_enable == 1) {
                    if (soft_start() == 1) {
                        conv_mode = OP_GRID_BATT;
                    } else {
                        conv_mode = CONV_OFF;
                    }
                }
                if (dsp_settings.connect_countdown != 0) {
                    if (dc_meas.bus_v + 200.0f > dc_meas.bus_v_ref) {
                        if (grid_in_range() == 1 && conv_mode != CONV_OFF) {
                            dsp_settings.connect_countdown--;
                        }
                        if (dsp_settings.connect_countdown < 750 && grid_freq_detected == 1 && grid_pll.locked == 1) {
                            if (0 == state_flags.bit.relay_test_done) {
                                relay_test_step();
                            }
                            if (state_flags.bit.relay_test_done == 1 && dsp_settings.connect_countdown == 1) {
                                power_limits.grid_start_done = 1;
                                state_flags.bit.bridge_start_grid = 1;
                                rating_params.rated_ac_power = rating_params.batt_chg_power_max;
                                return OP_GRID_BATT;
                            }
                        }
                    }
                } else {
                    state_trace = 26;
                    grid_freq_detected = 0;
                    return OP_IDLE;
                }
            }
        }
    }
}

/* The start off grid with PV; with low_batt_wake the PV raises the bus; returns OP_EPS_PV when
   done. */
unsigned int start_eps_pv(void)
{
    unsigned long ev;
    if (low_batt_wake == 1) {
        dsp_settings.connect_countdown = 15000;
        power_limits.precharge_step = PRECHARGE_START;
    } else {
        dsp_settings.connect_countdown = 1500;
    }
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM0_UPDATE) {
            state_trace = 31;
            return OP_UPDATE;
        } else if (ev & EVM0_STOP_FAULT) {
            state_trace = 32;
            return OP_FAULT;
        } else if (ev & EVM0_STOP) {
            state_trace = 33;
            return OP_IDLE;
        } else if (ev & EVM0_PV_FAULT) {
            state_trace = 34;
            return OP_IDLE;
        } else if (ev & EVM_TICK) {
            if (dsp_settings.run_mode_req != OP_EPS_PV) {
                state_trace = 35;
                return OP_IDLE;
            } else {
                if (bms.soft_start_enable == 1 || low_batt_wake == 1) {
                    if (soft_start() == 1) {
                        conv_mode = OP_EPS_PV;
                    } else {
                        conv_mode = CONV_OFF;
                    }
                }
                if (low_batt_wake == 1) {
                    pv_boost_precharge();
                }
                relay_test_abort();
                if (dsp_settings.connect_countdown != 0) {
                    if (dc_meas.hv_v >= 2200.0f) {
                        dsp_settings.connect_countdown--;
                    }
                    if (dsp_settings.connect_countdown == 0) {
                        state_trace = 36;
                        return OP_IDLE;
                    } else if (state_flags.bit.grid_fault == 1 || low_batt_wake == 1) {
                        if (has_eps_fault() == 0 && has_batt_fault() == 0 && dc_meas.bus_v > 3200.0f && conv_mode == OP_EPS_PV && dcdc_cc.start_ok == 1) {
                            relay_ctl.relay_b = RELAY_ON;
                            relay_ctl.relay_c = RELAY_ON;
                            DSP28x_usDelay(89999);
                            DSP28x_usDelay(53998);
                            state_flags.bit.bridge_start_eps = 1;
                            mppt_flags.flags.bit.restart = 1;
                            return OP_EPS_PV;
                        }
                    } else {
                        state_trace = 37;
                        return OP_IDLE;
                    }
                } else {
                    state_trace = 38;
                    return OP_IDLE;
                }
            }
        }
    }
}

/* The start off grid with the battery; returns OP_EPS_BATT when done. */
unsigned int start_eps_batt(void)
{
    unsigned long ev;
    dsp_settings.connect_countdown = 1500;
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM0_UPDATE) {
            state_trace = 41;
            return OP_UPDATE;
        } else if (ev & EVM0_STOP_FAULT) {
            state_trace = 42;
            return OP_FAULT;
        } else if (ev & EVM0_STOP) {
            state_trace = 43;
            return OP_IDLE;
        } else if (ev & EVM_TICK) {
            if (dsp_settings.run_mode_req != OP_EPS_BATT) {
                state_trace = 44;
                return OP_IDLE;
            } else {
                if (bms.soft_start_enable == 1) {
                    if (soft_start() == 1) {
                        conv_mode = OP_EPS_BATT;
                    } else {
                        conv_mode = CONV_OFF;
                    }
                }
                relay_test_abort();
                if (state_flags.bit.grid_fault == 1 && state_flags.bit.pv_fault == 1) {
                    if (dsp_settings.connect_countdown != 0 && bms.soft_start_enable == 1) {
                        dsp_settings.connect_countdown--;
                    }
                    if (dsp_settings.connect_countdown == 0) {
                        state_trace = 45;
                        return OP_IDLE;
                    } else if (has_eps_fault() == 0 && has_batt_fault() == 0 && dc_meas.bus_v + 200.0f > dc_meas.bus_v_ref && conv_mode == OP_EPS_BATT && dcdc_cc.start_ok == 1) {
                        relay_ctl.relay_b = RELAY_ON;
                        relay_ctl.relay_c = RELAY_ON;
                        DSP28x_usDelay(89999);
                        DSP28x_usDelay(89999);
                        state_flags.bit.bridge_start_eps = 1;
                        return OP_EPS_BATT;
                    }
                } else {
                    state_trace = 46;
                    return OP_IDLE;
                }
            }
        }
    }
}

/* Clears the state and fault words; sets the faults that are true until measured (ARM link, PV,
   grid, battery). */
void state_init(void)
{
    memset(&relay_ctl, 0, sizeof(relay_ctl));
    memset(&state_flags, 0, sizeof(state_flags));
    memset(&fault_words, 0, sizeof(fault_words));
    memset(&eps_cfg, 0, sizeof(eps_cfg));
    memset(&grid_func, 0, sizeof(grid_func));
    memset(&run_status, 0, sizeof(run_status));
    memset(&power_limits, 0, sizeof(power_limits));
    fault_words.fault_stop2.bit.arm_link_lost = 1;
    fault_words.fault_pv.bit.no_pv = 1;
    fault_words.fault_grid2.bit.grid_lost = 1;
    fault_words.fault_batt.bit.under_v = 1;
    eps_cfg.bit.eps_allowed = 1;
    eps_cfg.bit.grid_charge_allowed = 1;
    op_state = OP_IDLE;
    dsp_settings.run_mode_req = OP_IDLE;
    dsp_settings.run_mode_req = OP_IDLE;
    cfg.x01 = 0;
    cfg.x02 = 0;
    cfg.pv_bus_mode = 0;
}

/* The relay test, one step a pass: relay A closes at 25 and opens at 100 with the open check at
   75, a second open check runs from 200 to 250, and A closes at 300 with the closed check from 400
   to 450. The case numbers are the passes. */
void relay_test_step(void)
{
    if (dsp_settings.relay_test_pass < 650) {
        dsp_settings.relay_test_pass++;
    }
    switch (dsp_settings.relay_test_pass) {
    case 5:
        relay_ctl.relay_b = RELAY_OFF;
        relay_ctl.relay_c = RELAY_OFF;
        relay_test_abort();
        break;
    case 25:
        relay_ctl.relay_a = RELAY_ON;
        break;
    case 75:
        if (dsp_settings.relay_test_enable == 1) {
            state_flags.bit.check_relay_open = 1;
        }
        break;
    case 100:
        relay_ctl.relay_a = RELAY_OFF;
        state_flags.bit.check_relay_open = 0;
        break;
    case 150:
        run_status.bit.output_permitted = 1;
        break;
    case 200:
        if (dsp_settings.relay_test_enable == 1) {
            state_flags.bit.check_relay_open = 1;
        }
        break;
    case 250:
        state_flags.bit.bridge_test = 0;
        state_flags.bit.check_relay_open = 0;
        break;
    case 300:
        relay_ctl.relay_a = RELAY_ON;
        break;
    case 301:
        state_flags.bit.bridge_test = 0;
        break;
    case 400:
        if (dsp_settings.relay_test_enable == 1) {
            state_flags.bit.check_relay_closed = 1;
        }
        break;
    case 450:
        state_flags.bit.check_relay_open = 0;
        state_flags.bit.check_relay_closed = 0;
        state_flags.bit.relay_test_done = 1;
        dsp_settings.relay_test_pass = 0;
        break;
    }
}

/* Raises the bus with the PV boosts at a slowly rising duty (2 counts a pass, up to 600) until it
   is within 10.0 V of its reference. */
void pv_boost_precharge(void)
{
    if (dc_meas.bus_v < dc_meas.bus_v_ref) {
        if (dsp_settings.pv_input_mode == PV_IN_PARALLEL || dsp_settings.pv_input_mode == PV_IN_SEPARATE) {
            pv1_boost_on = 1;
            pv2_boost_on = 1;
        } else if (dsp_settings.pv_input_mode == PV_IN_TWO) {
            pv2_boost_on = 1;
        } else if (dsp_settings.pv_input_mode == PV_IN_ONE) {
            pv1_boost_on = 1;
        } else {
            pv1_boost_on = 0;
            pv2_boost_on = 0;
        }
    } else {
        pv1_boost_on = 0;
        pv2_boost_on = 0;
    }
    switch (power_limits.precharge_step) {
    case PRECHARGE_START:
        precharge_cmp = 0;
        if (dc_meas.bus_v < dc_meas.bus_v_ref - 150.0f) {
            power_limits.precharge_step = PRECHARGE_BOOST;
        } else {
            power_limits.precharge_step = PRECHARGE_READY;
        }
        break;
    case PRECHARGE_BOOST:
        if (dc_meas.pv1_v > 1200.0f || dc_meas.pv2_v > 1200.0f) {
            if (precharge_cmp < 600) {
                precharge_cmp += 2;
            } else {
                precharge_cmp = 600;
            }
            if (pv1_boost_on == 1) {
                pv_phase[0].cmp = precharge_cmp;
                pv_phase[0].cmp_pending = 1;
            } else {
                pv_phase[0].cmp = 0;
                pv_phase[0].cmp_pending = 0;
            }
            if (pv2_boost_on == 1) {
                pv_phase[1].cmp = precharge_cmp;
                pv_phase[1].cmp_pending = 1;
            } else {
                pv_phase[1].cmp = 0;
                pv_phase[1].cmp_pending = 0;
            }
        }
        if (dc_meas.bus_v >= dc_meas.bus_v_ref - 100.0f) {
            precharge_cmp = 0;
            power_limits.precharge_step = PRECHARGE_READY;
        }
        break;
    case PRECHARGE_READY:
        precharge_cmp = 0;
        break;
    }
}

/* 1 when grid voltage and frequency are inside the connect limits, checked for ten of the grid
   codes only. */
unsigned int grid_in_range(void)
{
    if (autotest.state == AT_OFF && (grid_code == GRID_CODE_ITALY || grid_code == 7 || grid_code == 1 || grid_code == 3 || grid_code == 12 || grid_code == 8 || grid_code == 2 || grid_code == 13 || grid_code == 9 || grid_code == 11)) {
        if (ac.grid_v > (float)cfg.v_ac_high_c || ac.grid_v < (float)cfg.v_ac_low_c || grid_freq > cfg.f_ac_high_c || grid_freq < cfg.f_ac_low_c) {
            return 0;
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}

/* Any PV fault. */
unsigned int has_pv_fault(void)
{
    if (fault_words.fault_pv.byte.lo != 0 || 0 != fault_words.fault_pv.byte.hi) {
        return 1;
    } else {
        return 0;
    }
}

/* Any grid fault of the slow checks (not the low byte of fault_grid1), or an EPS fault in the low
   byte. */
unsigned int has_grid_fault(void)
{
    if (0 != fault_words.fault_grid1.byte.hi || fault_words.fault_grid2.byte.lo != 0 || 0 != fault_words.fault_grid2.byte.hi || fault_words.fault_eps.byte.lo != 0) {
        return 1;
    } else {
        return 0;
    }
}

/* Any fault that stops the inverter. */
unsigned int has_stop_fault(void)
{
    if (fault_words.fault_stop1.byte.lo != 0 || 0 != fault_words.fault_stop1.byte.hi || fault_words.fault_stop2.byte.lo != 0) {
        return 1;
    } else {
        return 0;
    }
}

/* Any of the fast grid faults (the low byte of fault_grid1); nothing calls it. */
unsigned int has_fast_fault(void)
{
    if (fault_words.fault_grid1.byte.lo != 0) {
        return 1;
    } else {
        return 0;
    }
}

/* Any EPS fault. */
unsigned int has_eps_fault(void)
{
    if (0 != fault_words.fault_eps.byte.hi) {
        return 1;
    } else {
        return 0;
    }
}

/* Any battery fault, or bit 11 of bms.status2, which nothing sets. */
unsigned int has_batt_fault(void)
{
    if (fault_words.fault_batt.byte.lo != 0 || 0 != fault_words.fault_batt.byte.hi || 0 != bms.status2.bit.b11) {
        return 1;
    } else {
        return 0;
    }
}

/* Keeps for the start sequences whether there is a grid fault. */
void set_grid_fault_flag(unsigned int on)
{
    state_flags.bit.grid_fault = on;
}

/* Keeps for the start sequences whether there is a PV fault. */
void set_pv_fault_flag(unsigned int on)
{
    state_flags.bit.pv_fault = on;
}

/* The DC/DC stage's soft start: raises the duty by 1 a pass, by 50 once hv_v is within 10.0 V of
   5.5 times the battery's. fault_batt.start_or_hv_ov after 8000 passes (160 s). Returns 1 when
   done. */
unsigned int soft_start(void)
{
    unsigned int done;
    done = 0;
    if (bms.start_permit == 1 && has_batt_fault() == 0 || low_batt_wake == 1) {
        if (soft_start_state == SS_OFF) {
            soft_start_state = SS_ARMED;
            soft_start_phase = SSP_OFF;
            soft_start_timeout = 0;
            soft_start_duty = 0;
            done = 0;
            soft_start_step = 1;
        } else if (soft_start_state == SS_ARMED) {
            soft_start_phase = SSP_ARMED;
            soft_start_state = SS_RAMP;
        } else if (soft_start_state == SS_RAMP) {
            soft_start_phase = SSP_RAMP;
            if (soft_start_phase == SSP_RAMP) {
                soft_start_duty += soft_start_step;
                if (soft_start_duty >= ISO_DUTY_FULL) {
                    soft_start_duty = ISO_DUTY_FULL;
                } else if (soft_start_duty == 0) {
                    soft_start_duty = 1;
                }
                DINT;
                dcdc_ref.soft_duty = soft_start_duty;
                EINT;
            }
            if (dc_meas.hv_v >= dc_meas.batt_v * 5.5f - 100.0f && dc_meas.hv_v <= dc_meas.batt_v * 5.5f + 100.0f && low_batt_wake == 0) {
                soft_start_step = 50;
                if (dcdc_ref.soft_duty >= ISO_DUTY_FULL) {
                    DINT;
                    dcdc_ref.soft_duty = ISO_DUTY_FULL;
                    soft_start_phase = SSP_DONE;
                    soft_start_state = SS_DONE;
                    EINT;
                }
            } else {
                soft_start_step = 1;
            }
        } else if (soft_start_state == SS_DONE) {
            done = 1;
            soft_start_duty = 0;
        }
        if (soft_start_state != SS_DONE) {
            if (low_batt_wake == 1) {
                soft_start_timeout = 0;
            } else {
                soft_start_timeout++;
            }
            if (soft_start_timeout > 8000) {
                soft_start_timeout = 0;
                done = 0;
                fault_words.fault_batt.bit.start_or_hv_ov = 1;
            }
        } else {
            soft_start_timeout = 0;
        }
    } else {
        soft_start_phase = SSP_OFF;
        soft_start_timeout = 0;
        soft_start_duty = 0;
        done = 0;
        soft_start_state = SS_OFF;
    }
    return done;
}

/* Relay A open and the test flags cleared. */
void relay_test_abort(void)
{
    relay_ctl.relay_a = RELAY_OFF;
    run_status.bit.output_permitted = 0;
    state_flags.bit.relay_test_done = 0;
    state_flags.bit.check_relay_closed = 0;
    state_flags.bit.check_relay_open = 0;
    GpioDataRegs.GPACLEAR.bit.GPIO31 = 1;
}
