// cflags: -Ooff
#include "app.h"

/* ebss-begin */
unsigned int arm_tx_stop = 0;
unsigned int bms_fc4_subpage = 0;
unsigned int autotest_done_cnt = 0;
unsigned int cal_lowv_cnt = 0;
unsigned int run_cmd4_cnt = 0;
unsigned int peek_addr = 49152;
unsigned int bms_fc4_idx = 0;
unsigned int arm_crc_err_cnt = 0;
unsigned int cal_highv_cnt = 0;
unsigned int arm_rx_ok_cnt = 0;
unsigned int arm_rx_idle_cnt = 0;
unsigned int arm_tx_tick = 0;
unsigned int arm_rx_fail_cnt = 0;
unsigned int arm_tx_halted;
union arm_fault_word_u arm_fault_word = {0};
unsigned int bms_serial[10] = {0};
unsigned int arm_tx_frame[ARM_FRAME_LEN];
/* ebss-end */

/* The ARM link task, tick 60 ms. Receives the 45 byte frame (first byte ARM_FRAME_FROM_ARM, CRC in
   the last two) and parses it. 300 passes without a good one (18 s of silence) set
   fault_stop2.arm_link_lost, unless a BMS request of the ARM is being passed on. Every fourth tick
   it answers with one of seven pages (first byte ARM_FRAME_TO_ARM). Every answer carries the word
   at peek_addr. In OP_UPDATE the DSP stops sending. */
void task5_arm_link(void)
{
    unsigned int ev;
    unsigned int i;
    unsigned int n;
    unsigned int v;
    unsigned int c;
    unsigned int page;
    unsigned int crc;
    unsigned int rx_crc;
    n = 0;
    v = 0;
    page = 0;
    arm_tx_halted = 0;
    for (;;) {
        ev = os_wait(0);
        if (bms_relay_active == 0) {
            if (ev & EVM5_ARM_FRAME) {
                while (ring_read(0, &c) == 0) {
                    if (arm_rx_len == 0) {
                        if (c == ARM_FRAME_FROM_ARM) {
                            arm_rx_frame[0] = c;
                            arm_rx_len++;
                        }
                    } else if (arm_rx_len < ARM_FRAME_LEN) {
                        arm_rx_frame[arm_rx_len] = c;
                        arm_rx_len++;
                    }
                }
                rx_crc = (arm_rx_frame[ARM_FRAME_CRC] << 8) + arm_rx_frame[ARM_FRAME_CRC + 1];
                if (rx_crc == (unsigned long)CRC16(arm_rx_frame, ARM_FRAME_CRC)) {
                    arm_frame_parse();
                    arm_rx_fail_cnt = 0;
                    arm_rx_ok_cnt++;
                    if (arm_rx_ok_cnt >= 40) {
                        arm_rx_ok_cnt = 40;
                        fault_words.fault_stop2.bit.arm_link_lost = 0;
                    }
                } else {
                    arm_crc_err_cnt++;
                    if (arm_crc_err_cnt > 5) {
                        ring_reset(0, 150);
                        arm_crc_err_cnt = 0;
                    }
                    arm_rx_fail_cnt++;
                    if (arm_rx_fail_cnt >= 300) {
                        arm_rx_ok_cnt = 0;
                        arm_rx_fail_cnt = 0;
                        if (bms_relay_active == 0) {
                            fault_words.fault_stop2.bit.arm_link_lost = 1;
                        } else {
                            fault_words.fault_stop2.bit.arm_link_lost = 0;
                        }
                    }
                }
                arm_rx_idle_cnt = 0;
                arm_rx_len = 0;
            } else {
                arm_rx_idle_cnt++;
                if (arm_rx_idle_cnt > 5) {
                    arm_rx_idle_cnt = 0;
                    ring_reset(0, 150);
                    arm_rx_len = 0;
                }
                arm_rx_fail_cnt++;
                if (arm_rx_fail_cnt >= 300) {
                    arm_rx_ok_cnt = 0;
                    arm_rx_fail_cnt = 0;
                    if (bms_relay_active == 0) {
                        fault_words.fault_stop2.bit.arm_link_lost = 1;
                    } else {
                        fault_words.fault_stop2.bit.arm_link_lost = 0;
                    }
                }
            }
            if (ev & EVM_TICK) {
                arm_tx_tick++;
                if (arm_tx_tick > 3) {
                    arm_tx_tick = 0;
                    if (arm_tx_halted == 0 && SciaRegs.SCIHBAUD != 2 && sci_tx_done == 1) {
                        if (arm_tx_stop == 1) {
                            arm_tx_halted = 1;
                            continue;
                        } else {
                            for (i = 0; i < ARM_FRAME_LEN; i++) {
                                arm_tx_frame[i] = 0;
                            }
                            n = 0;
                            arm_tx_frame[n++] = ARM_FRAME_TO_ARM;
                            arm_tx_frame[n++] = arm_run_mode();
                            arm_tx_frame[n++] = arm_charge_status();
                            arm_tx_frame[n++] = (unsigned int)(arm_fault_word.all >> 24) & 255;
                            arm_tx_frame[n++] = (arm_fault_word.all & 0xff0000) >> 16;
                            arm_tx_frame[n++] = (unsigned int)(arm_fault_word.all >> 8) & 255;
                            arm_tx_frame[n++] = arm_fault_word.all & 255;
                            arm_tx_frame[n++] = bms_alarm & 255;
                            arm_tx_frame[n++] = batt_warning.all & 255;
                            arm_tx_frame[n++] = run_status.bit.output_permitted;
                            v = *(unsigned int *)peek_addr;
                            arm_tx_frame[n++] = v >> 8;
                            arm_tx_frame[n++] = v & 255;
                            arm_link_frame(arm_tx_frame, n, page);
                            page++;
                            if (page > ARM_TX_LAST_PAGE) {
                                page = 0;
                            }
                            crc = CRC16(arm_tx_frame, ARM_FRAME_CRC);
                            arm_tx_frame[ARM_FRAME_CRC] = crc >> 8;
                            arm_tx_frame[ARM_FRAME_CRC + 1] = crc & 255;
                            if (sci_send(0, ARM_FRAME_LEN, arm_tx_buf, arm_tx_frame) == 0) {
                                sci_tx_done = 0;
                                if (op_state == OP_UPDATE) {
                                    arm_tx_stop = 1;
                                }
                            }
                        }
                    }
                }
                arm_fault_word_build();
            }
        }
    }
}

/* The fault word for the ARM, from the stop faults. The low half is written anew on every call, so
   arm_fault_word.overload, which arm_power_check sets, lasts only until the next call. */
void arm_fault_word_build(void)
{
    /* match: the low half as one 16-bit field; arm_fault_word's own type spells out bit 3 */
    union {
        unsigned long all;
        struct {
            unsigned int lo : 16;
            unsigned int rsvd1 : 1;
            unsigned int relay_test : 1; /* bit 17 */
            unsigned int rsvd2 : 1;
            unsigned int residual_current : 1; /* bit 19 */
            unsigned int rsvd3 : 1;
            unsigned int arm_link_lost : 1; /* bit 21 */
            unsigned int bus_ov : 1;        /* bit 22 */
            unsigned int rsvd4 : 2;
            unsigned int insulation : 1; /* bit 25 */
            unsigned int rsvd5 : 1;
            unsigned int dci : 1;   /* bit 27 */
            unsigned int pv_ov : 1; /* bit 28 */
            unsigned int rsvd6 : 2;
            unsigned int heatsink_ot : 1; /* bit 31 */
        } bit;
    } w;
    w.all = 0;
    if (fault_words.fault_stop1.bit.relay_test == 1) {
        w.bit.relay_test = 1;
    } else {
        w.bit.relay_test = 0;
    }
    if (fault_words.fault_stop2.bit.residual_current == 1) {
        w.bit.residual_current = 1;
    } else {
        w.bit.residual_current = 0;
    }
    if (fault_words.fault_stop1.bit.dci == 1) {
        w.bit.dci = 1;
    } else {
        w.bit.dci = 0;
    }
    if (fault_words.fault_stop2.bit.arm_link_lost == 1) {
        w.bit.arm_link_lost = 1;
    } else {
        w.bit.arm_link_lost = 0;
    }
    if (fault_words.fault_stop1.bit.bus_ov == 1) {
        w.bit.bus_ov = 1;
    } else {
        w.bit.bus_ov = 0;
    }
    if (fault_words.fault_stop1.bit.insulation == 1) {
        w.bit.insulation = 1;
    } else {
        w.bit.insulation = 0;
    }
    if (fault_words.fault_stop1.bit.pv_ov == 1) {
        w.bit.pv_ov = 1;
    } else {
        w.bit.pv_ov = 0;
    }
    if (fault_words.fault_stop1.bit.heatsink_ot == 1) {
        w.bit.heatsink_ot = 1;
    } else {
        w.bit.heatsink_ot = 0;
    }
    arm_fault_word.all = w.all & 0xfffff03fUL;
}

/* The run state for the ARM: 0 waiting, 1 running, 3 fault, 4 update. */
unsigned int arm_run_mode(void)
{
    unsigned int mode;
    if (op_state == OP_IDLE || op_state == OP_START) {
        mode = 0;
    } else if (op_state == OP_FAULT) {
        mode = 3;
    } else if (op_state == OP_UPDATE) {
        mode = 4;
    } else {
        mode = 1;
    }
    return mode;
}

/* The battery status for the ARM: 0 converter off, 1 to 4 by state of charge, 5 the DC/DC
   current is negative, 6 warning, 7 voltage fault. */
unsigned int arm_charge_status(void)
{
    unsigned int status;
    if (fault_words.fault_batt.all & FB_V_MISMATCH_M) {
        status = 7;
    } else if (batt_warning.all != 0) {
        status = 6;
    } else if (conv_mode == CONV_OFF) {
        status = 0;
    } else if (dcdc_cc.i_ref < 0.0f) {
        status = 5;
    } else if (bms.soc >= 98) {
        status = 4;
    } else if (bms.soc > 90) {
        status = 3;
    } else if (bms.soc > 4) {
        status = 2;
    } else {
        status = 1;
    }
    return status;
}

/* Fills one answer page: 0 PV, load and battery values, 1 AC values and the version, 2 PV2,
   limits and BMS words, 3 residual current and BMS serial, 4 auto test and fault words, 5 the
   BMS input register reply in five parts, 6 stop faults. */
void arm_link_frame(void * buf, unsigned int n, unsigned int page)
{
    long v32;
    unsigned int v;
    v = 0;
    v32 = 0;
    if (n <= 12) {
        *(unsigned int *)((unsigned long)n + buf) = page;
        n++;
        if (page == 0) {
            n = 13;
            arm_tx_frame[n++] = 0;
            v = (unsigned int)dc_meas.pv1_v;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = (unsigned int)dc_meas.pv1_i;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            arm_tx_frame[n++] = (unsigned int)(((unsigned long)(dc_meas.pv1_p * 0.01f) & 0xff000000) >> 24);
            arm_tx_frame[n++] = ((unsigned long)(dc_meas.pv1_p * 0.01f) & 0xff0000) >> 16;
            arm_tx_frame[n++] = (unsigned int)(((unsigned long)(dc_meas.pv1_p * 0.01f) & 0xff00) >> 8);
            arm_tx_frame[n++] = (unsigned long)(dc_meas.pv1_p * 0.01f) & 255;
            v = (unsigned int)dc_meas.pv2_v;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = (unsigned int)dc_meas.pv2_i;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = dsp_settings.connect_countdown / 50;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            if (has_grid_fault() == 0) {
                v = 1;
            } else {
                v = 0;
            }
            arm_tx_frame[n++] = v & 255;
            v = ac.load_percent;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            if (op_state == OP_EPS_PV || op_state == OP_EPS_BATT) {
                v = (int)(ac.eps_s * 0.1f);
            } else {
                v = (int)(ac.active_p_filt * 0.1f);
            }
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = dsp_settings.bms_soc_raw;
            arm_tx_frame[n++] = v & 255;
            v = (unsigned int)(dc_meas.batt_v * 10.0f);
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            if (op_state == OP_EPS_PV || op_state == OP_EPS_BATT || op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
                if (dc_meas.batt_v != 0.0f) {
                    v = (int)(dc_meas.batt_power * 100.0f / dc_meas.batt_v);
                }
            } else {
                v = 0;
            }
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            if (dc_meas.batt_power >= 0.0f) {
                v = (int)(dc_meas.batt_power * 0.1f * 1.03f);
            } else {
                v = (int)(dc_meas.batt_power * 0.1f * 0.97f);
            }
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = bms.pack_temp_x10;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
        } else if (page == 1) {
            n = 13;
            if (op_state == OP_EPS_PV || op_state == OP_EPS_BATT) {
                v = (unsigned int)ac.eps_i * 10;
            } else {
                v = (unsigned int)ac.grid_i * 10;
            }
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            arm_tx_frame[n++] = (ac.pf_x1000 & 0xff00) >> 8;
            arm_tx_frame[n++] = ac.pf_x1000 & 255;
            v = grid_freq;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = (unsigned int)ac.grid_v;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v32 = 0;
            arm_tx_frame[n++] = (unsigned int)((v32 & 0xff000000) >> 24);
            arm_tx_frame[n++] = (unsigned int)((v32 & 0xff0000) >> 16);
            arm_tx_frame[n++] = (unsigned int)((v32 & 0xff00) >> 8);
            arm_tx_frame[n++] = v32 & 255;
            v = (unsigned int)dc_meas.bus_v;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            arm_tx_frame[n++] = (unsigned int)(((unsigned long)ac.apparent_p_filt & 0xff000000) >> 24);
            arm_tx_frame[n++] = ((unsigned long)ac.apparent_p_filt & 0xff0000) >> 16;
            arm_tx_frame[n++] = (unsigned int)(((unsigned long)ac.apparent_p_filt & 0xff00) >> 8);
            arm_tx_frame[n++] = (unsigned long)ac.apparent_p_filt & 255;
            v = 187;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = 0;
            arm_tx_frame[n++] = v & 255;
            v = (unsigned int)dc_meas.hv_v;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            if (op_state == OP_EPS_PV || op_state == OP_EPS_BATT) {
                v = (unsigned int)ac.eps_v;
            } else if (!(fault_words.fault_grid2.all & FG2_GRID_LOST_M)) {
                v = (unsigned int)ac.grid_v;
            } else {
                v = 0;
            }
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            if (op_state == OP_EPS_PV || op_state == OP_EPS_BATT) {
                v = (unsigned int)rating_params.grid_f_nominal;
            } else if (!(fault_words.fault_grid2.all & FG2_GRID_LOST_M)) {
                v = grid_freq;
            } else {
                v = 0;
            }
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
        } else if (page == 2) {
            n = 13;
            v = dsp_settings.pv_input_mode;
            arm_tx_frame[n++] = v & 255;
            arm_tx_frame[n++] = (unsigned int)(((unsigned long)(dc_meas.pv2_p * 0.01f) & 0xff000000) >> 24);
            arm_tx_frame[n++] = ((unsigned long)(dc_meas.pv2_p * 0.01f) & 0xff0000) >> 16;
            arm_tx_frame[n++] = (unsigned int)(((unsigned long)(dc_meas.pv2_p * 0.01f) & 0xff00) >> 8);
            arm_tx_frame[n++] = (unsigned long)(dc_meas.pv2_p * 0.01f) & 255;
            arm_tx_frame[n++] = (unsigned int)(((unsigned long)rating_params.grid_power_max_pv & 0xff000000) >> 24);
            arm_tx_frame[n++] = ((unsigned long)rating_params.grid_power_max_pv & 0xff0000) >> 16;
            arm_tx_frame[n++] = (unsigned int)(((unsigned long)rating_params.grid_power_max_pv & 0xff00) >> 8);
            arm_tx_frame[n++] = (unsigned long)rating_params.grid_power_max_pv & 255;
            if (dsp_settings.battery_type == 1 && dsp_settings.bms_full_poll != BMS_POLL_SHORT) {
                arm_tx_frame[n++] = dsp_settings.bms_capacity >> 8;
                arm_tx_frame[n++] = dsp_settings.bms_capacity & 255;
            } else {
                arm_tx_frame[n++] = 0;
                arm_tx_frame[n++] = 0;
            }
            v = 0;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = 0;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = fault_words.batt_blocks.bit.batt_full;
            arm_tx_frame[n++] = v & 255;
            arm_tx_frame[n++] = (unsigned int)(((long)ac.reactive_p & 0xff000000) >> 24);
            arm_tx_frame[n++] = (unsigned int)(((long)ac.reactive_p & 0xff0000) >> 16);
            arm_tx_frame[n++] = (unsigned int)(((long)ac.reactive_p & 0xff00) >> 8);
            arm_tx_frame[n++] = (long)ac.reactive_p & 255;
            v = dsp_settings.bms_hr0;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = dsp_settings.bms_fw_version;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
        } else if (page == 3) {
            n = 13;
            v = 0;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = 0;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = 0;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = 0;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = 0;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = (unsigned int)ac.leak_rms;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = 0;
            arm_tx_frame[n++] = v & 255;
            v = (unsigned int)fabsf(ac.dc_component);
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = version;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = 0;
            arm_tx_frame[n++] = v & 255;
            v = 0;
            arm_tx_frame[n++] = v & 255;
            arm_tx_frame[n++] = bms_serial[0] & 255;
            arm_tx_frame[n++] = bms_serial[1] & 255;
            arm_tx_frame[n++] = bms_serial[2] & 255;
            arm_tx_frame[n++] = bms_serial[3] & 255;
            arm_tx_frame[n++] = bms_serial[4] & 255;
            arm_tx_frame[n++] = bms_serial[5] & 255;
            arm_tx_frame[n++] = bms_serial[6] & 255;
            arm_tx_frame[n++] = bms_serial[7] & 255;
            arm_tx_frame[n++] = bms_serial[8] & 255;
            arm_tx_frame[n++] = bms_serial[9] & 255;
        } else if (page == 4) {
            n = 13;
            if (autotest.state != AT_OFF) {
                arm_tx_frame[n++] = autotest.state;
                arm_tx_frame[n++] = autotest_step;
                arm_tx_frame[n++] = autotest.count >> 8;
                arm_tx_frame[n++] = autotest.count & 255;
                arm_tx_frame[n++] = autotest.test_value >> 8;
                arm_tx_frame[n++] = autotest.test_value & 255;
                arm_tx_frame[n++] = autotest.trip_time >> 8;
                arm_tx_frame[n++] = autotest.trip_time & 255;
                arm_tx_frame[n++] = autotest.result;
                arm_tx_frame[n++] = autotest.limit_value >> 8;
                arm_tx_frame[n++] = autotest.limit_value & 255;
                arm_tx_frame[n++] = autotest.trip_value >> 8;
                arm_tx_frame[n++] = autotest.trip_value & 255;
                arm_tx_frame[n++] = autotest.time_limit >> 8;
                arm_tx_frame[n++] = autotest.time_limit & 255;
            }
            if (autotest.result == AT_FINISHED) {
                autotest_done_cnt++;
                if (autotest_done_cnt > 2) {
                    autotest_done_cnt = 0;
                    autotest.state = AT_OFF;
                }
            } else if (autotest.result == AT_NOT_TESTED || autotest.result == AT_FAILED) {
                fault_words.fault_stop1.bit.autotest_failed = 1;
                autotest.state = AT_OFF;
            }
            n = 28;
            if (dsp_settings.bms_hr14 == 1) {
                arm_tx_frame[n++] = dsp_settings.bms_hr14;
                bms_relay_active = 1;
            } else {
                bms_relay_active = 0;
                arm_tx_frame[n++] = 0;
            }
            v = bms_present;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            arm_tx_frame[n++] = autotest.trip_value_kept >> 8;
            arm_tx_frame[n++] = autotest.trip_value_kept & 255;
            arm_tx_frame[n++] = fault_words.fault_grid1.byte.lo & 255 & 255;
            arm_tx_frame[n++] = fault_words.fault_grid1.byte.hi & 255;
            arm_tx_frame[n++] = fault_words.fault_grid2.byte.lo & 255 & 255;
            arm_tx_frame[n++] = fault_words.fault_grid2.byte.hi & 255;
            arm_tx_frame[n++] = fault_words.fault_eps.byte.lo & 255 & 255;
            arm_tx_frame[n++] = fault_words.fault_eps.byte.hi & 255;
            arm_tx_frame[n++] = fault_words.fault_batt.byte.lo & 255 & 255;
            arm_tx_frame[n++] = fault_words.fault_batt.byte.hi & 255;
            arm_tx_frame[n++] = fault_words.fault_pv.byte.lo & 255 & 255;
            arm_tx_frame[n++] = fault_words.fault_pv.byte.hi & 255;
        } else if (page == 5) {
            n = 13;
            arm_tx_frame[n++] = bms_fc4_ready;
            if (bms_fc4_ready == 1) {
                arm_tx_frame[n++] = bms_fc4_subpage;
                if (bms_fc4_subpage <= 4) {
                    for (bms_fc4_idx = 0; bms_fc4_idx <= 19; bms_fc4_idx++) {
                        arm_tx_frame[n++] = bms_fc4_buf[bms_fc4_subpage * 20 + bms_fc4_idx];
                    }
                    bms_fc4_subpage++;
                    if (bms_fc4_subpage > 4) {
                        bms_fc4_subpage = 0;
                        bms_fc4_ready = 0;
                    }
                }
            }
            arm_tx_frame[35] = (unsigned int)((float)bms.bms_charge_limit * 0.01f);
            arm_tx_frame[36] = (unsigned int)((float)bms.bms_discharge_limit * 0.01f);
        } else if (page == 6) {
            n = 13;
            arm_tx_frame[n++] = fault_words.fault_stop1.byte.lo & 255 & 255;
            arm_tx_frame[n++] = fault_words.fault_stop1.byte.hi & 255;
            arm_tx_frame[n++] = fault_words.fault_stop2.byte.lo & 255 & 255;
            arm_tx_frame[n++] = fault_words.fault_stop2.byte.hi & 255;
            arm_tx_frame[n++] = fault_words.batt_blocks.byte.lo & 255 & 255;
            arm_tx_frame[n++] = fault_words.batt_blocks.byte.hi & 255;
            v = 0;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = 0;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = 0;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            v = 0;
            arm_tx_frame[n++] = v >> 8;
            arm_tx_frame[n++] = v & 255;
            arm_tx_frame[n++] = 0;
        }
    }
}

/* 3EAA81 */
/* The eight pages of the ARM frame, by the page number in the frame. */
void (*const arm_page_tbl[8])(unsigned int) = {
    arm_page0, arm_page1, arm_page2, arm_page3, arm_page4, arm_page5, arm_page6, arm_page7,
};
/* The ARM's frame. Byte 1 run command, 2 two of the ARM's fault flags, 3 active power rate in
   percent (up to 104 is taken; active_power_rate_limit cuts at 100), 4 battery force mode, 5 and 6
   the meter's power in 1 W (kept in 0.1 W, positive is import), 7 the page number, then the
   settings page. qu_q_max is set to 43.8 % on every frame. */
void arm_frame_parse(void)
{
    unsigned int i;
    unsigned int pos;
    unsigned int v;
    unsigned int w;
    i = 0;
    pos = 0;
    v = 0;
    w = 0;
    for (i = 1; i < ARM_FRAME_CRC; i++) {
        pos = i;
        v = arm_rx_frame[pos] & 255;
        switch (pos) {
        case 1:
            if (v <= 8) {
                arm_run_command(v);
            }
            break;
        case 2:
            v = arm_rx_frame[pos] & 255;
            if (v & 0x4) {
                fault_words.fault_stop2.bit.arm_aux_link = 1;
            } else {
                fault_words.fault_stop2.bit.arm_aux_link = 0;
            }
            if (v & 0x10) {
                fault_words.fault_stop2.bit.arm_flag_100 = 1;
            } else {
                fault_words.fault_stop2.bit.arm_flag_100 = 0;
            }
            break;
        case 3:
            v = arm_rx_frame[pos] & 255;
            if (v < 105) {
                cfg2.active_power_rate = v;
            }
            break;
        case 4:
            v = arm_rx_frame[pos] & 255;
            if (v <= 2) {
                dsp_settings.batt_force_mode = v;
            }
            break;
        case 5:
            w = arm_rx_frame[pos++] << 8 & 0xff00;
            w |= arm_rx_frame[pos] & 255;
            rating_params.meter_import_power = (float)((int)w * 10L);
            break;
        case 7:
            if (v < 8) {
                dsp_settings.arm_page_no = v;
            } else {
                dsp_settings.arm_page_no = ARM_RX_LAST_PAGE;
            }
            break;
        }
        cfg.qu_q_max = 438;
        if (dsp_settings.arm_page_no < 8) {
            arm_page_tbl[dsp_settings.arm_page_no](pos);
        }
    }
}

/* The run command byte. The sixth 4 (OP_UPDATE) posts EV0_UPDATE; other values do not reset the
   count, so the six need not follow each other. Every value is kept as arm_run_mode. */
void arm_run_command(unsigned int cmd)
{
    unsigned int mode;
    mode = 0;
    mode = cmd;
    if (cmd == OP_FAULT) {
        if (op_state!= OP_FAULT) {
        }
    } else if (cmd == OP_UPDATE) {
        run_cmd4_cnt++;
        if (run_cmd4_cnt > 5) {
            run_cmd4_cnt = 0;
            if (op_state != OP_UPDATE) {
                os_post(TASK_STATE, EV0_UPDATE);
            }
        }
    }
    arm_run_mode_set(mode);
    mode = 0;
}

/* Settings page 0: grid code, rating code, start times, function bits, reactive power, SoC
   reserve, battery type and capacity, temperatures. */
void arm_page0(unsigned int start)
{
    unsigned int pos;
    unsigned int v;
    pos = 0;
    v = 0;
    pos = start;
    switch (pos) {
    case 8:
        v = arm_rx_frame[pos] & 255;
        grid_code = v;
        limitu(&grid_code, 17, 0);
        break;
    case 9:
        v = arm_rx_frame[pos] & 255;
        if (v == 50) {
            dsp_settings.preset_index = 5;
            fault_words.fault_stop1.bit.no_rating = 0;
        } else if (v == 46) {
            dsp_settings.preset_index = 4;
            fault_words.fault_stop1.bit.no_rating = 0;
        } else if (v == 36) {
            dsp_settings.preset_index = 3;
            fault_words.fault_stop1.bit.no_rating = 0;
        } else {
            fault_words.fault_stop1.bit.no_rating = 1;
        }
        break;
    case 10:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.inverter_start_time = v;
        break;
    case 12:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.pv_start_voltage = v;
        limitu(&cfg.pv_start_voltage, 1500, 1200);
        break;
    case 14:
        v = arm_rx_frame[pos] & 255;
        if (v == 1) {
            grid_func.bit.ofr_on = 1;
            grid_func.bit.ufr_on = 0;
        } else if (v == 2) {
            grid_func.bit.ufr_on = 1;
            grid_func.bit.ofr_on = 0;
        } else if (v == 3) {
            grid_func.bit.ufr_on = 1;
            grid_func.bit.ofr_on = 1;
        } else {
            grid_func.bit.ufr_on = 0;
            grid_func.bit.ofr_on = 0;
        }
        break;
    case 15:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        dsp_settings.iso_check_enable = !(v & 0x1);
        dsp_settings.rcmu_enable = !(v & 0x2);
        dsp_settings.module_bit2 = !(v & 0x4);
        dsp_settings.relay_test_enable = !(v & 0x8);
        dsp_settings.rcmu_step_check_off = !(v & 0x10);
        break;
    case 17:
        v = arm_rx_frame[pos] & 255;
        if (v < 105) {
        }
        break;
    case 18:
        v = arm_rx_frame[pos] & 255;
        if (v < 61) {
            cfg2.reactive_power_rate = v;
        }
        break;
    case 19:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.power_factor_set = v;
        break;
    case 21:
        v = arm_rx_frame[pos] & 255;
        dsp_settings.soc_reserve = v;
        break;
    case 22:
        v = arm_rx_frame[pos] & 255;
        dsp_settings.charge_active_setting = v;
        break;
    case 23:
        v = arm_rx_frame[pos] & 255;
        dsp_settings.discharge_active_setting = v;
        break;
    case 24:
        v = arm_rx_frame[pos] & 255;
        dsp_settings.batt_power_mode = v;
        break;
    case 25:
        v = arm_rx_frame[pos] & 255;
        dsp_settings.inverter_enable = v;
        if (v != 0) {
        }
        break;
    case 26:
        v = arm_rx_frame[pos] & 255;
        break;
    case 27:
        v = arm_rx_frame[pos] & 255;
        cfg.q_mode = v;
        break;
    case 28:
        cfg.pv_bus_mode = 0;
        break;
    case 29:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.inverter_restart_delay = v;
        break;
    case 31:
        v = arm_rx_frame[pos] & 255;
        break;
    case 32:
        v = arm_rx_frame[pos] & 255;
        break;
    case 33:
        v = arm_rx_frame[pos] & 255;
        break;
    case 34:
        v = arm_rx_frame[pos] & 255;
        dsp_settings.battery_type = v;
        break;
    case 35:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        dsp_settings.batt_capacity_ah = v;
        if (dsp_settings.battery_type == 1 && dsp_settings.bms_full_poll != BMS_POLL_SHORT && bms_reply_count >= 50) {
            dsp_settings.batt_capacity_ah = dsp_settings.bms_capacity;
        }
        break;
    case 37:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        dc_meas.charger_temp = (float)(int)v;
        break;
    case 39:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        dc_meas.heatsink_temp = (float)(int)v;
        break;
    case 41:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        dc_meas.batt_temp = (float)(int)v;
        break;
    }
}

/* Settings page 1: the EPS power the ARM measures, battery voltage limits, grid voltage and
   frequency limits, auto test request. */
void arm_page1(unsigned int start)
{
    unsigned long v32;
    unsigned int pos;
    unsigned int v;
    pos = 0;
    v = 0;
    v32 = 0;
    pos = start;
    switch (pos) {
    case 8:
        v32 = ((unsigned long)arm_rx_frame[pos++] << 24 & 0xff000000) + v32;
        v32 = ((unsigned long)arm_rx_frame[pos++] << 16 & 0xff0000) + v32;
        v32 = ((unsigned long)arm_rx_frame[pos++] << 8 & 0xff00) + v32;
        v32 = ((unsigned long)arm_rx_frame[pos] & 255) + v32;
        ac.arm_eps_power = (float)v32;
        break;
    case 12:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        if (batt_cal_request != 0) {
            dsp_settings.batt_min_voltage = (unsigned int)((float)v * 0.1f * 0.5f);
        } else if (batt_cal_stage != 0) {
            dsp_settings.batt_min_voltage = (unsigned int)((float)v * 0.1f * 0.86f);
        } else {
            dsp_settings.batt_min_voltage = (unsigned int)((float)v * 0.1f);
        }
        limitu(&dsp_settings.batt_min_voltage, 480, 200);
        break;
    case 14:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        if (batt_cal_stage != 0) {
            dsp_settings.batt_max_voltage = (unsigned int)((float)v * 0.1f * 1.05f);
        } else {
            dsp_settings.batt_max_voltage = (unsigned int)((float)v * 0.1f);
        }
        limitu(&dsp_settings.batt_max_voltage, 630, 540);
        break;
    case 16:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.v_ac_high_in = v;
        limitu(&cfg.v_ac_high_in, 3150, 2300);
        break;
    case 18:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.v_ac_low_in = v;
        limitu(&cfg.v_ac_low_in, 2300, 0);
        break;
    case 20:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.f_ac_high_in = v;
        break;
    case 22:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.f_ac_low_in = v;
        break;
    case 24:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.v_ac_high_out = v;
        limitu(&cfg.v_ac_high_out, 3150, 2300);
        break;
    case 26:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.v_ac_low_out = v;
        limitu(&cfg.v_ac_low_out, 2300, 0);
        break;
    case 28:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.f_ac_high_out = v;
        break;
    case 30:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.f_ac_low_out = v;
        break;
    case 32:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.v_ac_high_c = v;
        break;
    case 34:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.v_ac_low_c = v;
        break;
    case 36:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.v_ac_high_in_time = v;
        break;
    case 38:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.v_ac_low_in_time = v;
        break;
    case 40:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.f_ac_high_in_time = v;
        break;
    case 42:
        v = arm_rx_frame[pos] & 255;
        if (autotest.state == AT_OFF) {
            autotest.state = v;
        }
        break;
    }
}

/* Settings page 2: trip times, reactive power by voltage, export limit, nominal frequency,
   calibration stage. */
void arm_page2(unsigned int start)
{
    unsigned int pos;
    unsigned int v;
    pos = 0;
    v = 0;
    pos = start;
    switch (start) {
    case 8:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.f_ac_low_in_time = v;
        break;
    case 10:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.v_ac_high_out_time = v;
        break;
    case 12:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.v_ac_low_out_time = v;
        break;
    case 14:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.f_ac_high_out_time = v;
        break;
    case 16:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.f_ac_low_out_time = v;
        break;
    case 18:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.f_ac_high_c = v;
        break;
    case 20:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.f_ac_low_c = v;
        break;
    case 22:
        v = arm_rx_frame[pos] & 255;
        dsp_settings.cfg_changed_flags = v;
        break;
    case 23:
        v = arm_rx_frame[pos] & 255;
        cfg.dci_trip_time = v;
        break;
    case 24:
        v = arm_rx_frame[pos] & 255;
        break;
    case 25:
        v = arm_rx_frame[pos] & 255;
        limitu(&v, 100, 1);
        cfg.ofr_droop = v;
        break;
    case 26:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.v_10_min_protection = v;
        limitu(&cfg.v_10_min_protection, 2900, 2300);
        break;
    case 28:
        v = arm_rx_frame[pos] & 255;
        cfg2.freq_stage_sel = v;
        break;
    case 29:
        v = arm_rx_frame[pos] & 255;
        cfg2.qu_lock_out_p = v;
        break;
    case 30:
        v = arm_rx_frame[pos] & 255;
        cfg2.qu_lock_in_p = v;
        break;
    case 31:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.pfp_lock_in_v = v;
        break;
    case 33:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.pfp_lock_out_v = v;
        break;
    case 35:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        rating_params.grid_port_max_power = (float)(10UL * v);
        if (rating_params.grid_port_max_power < 900.0f) {
            rating_params.grid_port_max_power = 900.0f;
        }
        break;
    case 37:
        v = arm_rx_frame[pos] & 255;
        if (v < 2 && op_state < OP_UPDATE) {
            if (v == 0) {
                rating_params.grid_f_nominal = 5000.0f;
            } else {
                rating_params.grid_f_nominal = 6000.0f;
            }
            rating_params.grid_omega_step = 6.2831855f * rating_params.grid_f_nominal / 19200.0f * 0.01f;
            DINT;
            if (5000.0f == rating_params.grid_f_nominal) {
                eps_vctl_blk.len = 384;
            } else {
                eps_vctl_blk.len = 320;
            }
            EINT;
        }
        break;
    case 38:
        v = arm_rx_frame[pos] & 255;
        batt_cal_stage = v;
        break;
    case 39:
        v = arm_rx_frame[pos] & 255;
        break;
    case 40:
        v = arm_rx_frame[pos] & 255;
        break;
    case 41:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        if (dsp_settings.grid_60hz == 1) {
            limitu(&v, 6400, 6000);
        } else {
            limitu(&v, 5400, 5000);
        }
        cfg.ofr_recover_freq = v;
        break;
    }
}

/* Settings page 3: power factor curve, voltage points of Q(U), over-frequency start and the
   address that task5_arm_link reads back (0xC000 to 0xE000). */
void arm_page3(unsigned int start)
{
    unsigned int pos;
    unsigned int v;
    pos = 0;
    v = 0;
    pos = start;
    switch (start) {
    case 8:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 10:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.pf_curve_pf1 = v;
        break;
    case 12:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 14:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.pf_curve_pf2 = v;
        break;
    case 16:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 18:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.pf_curve_pf3 = v;
        break;
    case 20:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 22:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.pf_curve_pf4 = v;
        break;
    case 24:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.qu_v_high1 = v;
        break;
    case 26:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.qu_v_high2 = v;
        break;
    case 28:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.qu_v_low1 = v;
        break;
    case 30:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.qu_v_low2 = v;
        break;
    case 32:
        v = arm_rx_frame[pos] & 255;
        cfg.dci_trip_time_it = v;
        break;
    case 33:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        if (dsp_settings.grid_60hz == 1) {
            limitu(&v, 6400, 6000);
        } else {
            limitu(&v, 5400, 5000);
        }
        cfg.ofr_start_freq = v;
        break;
    case 35:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        peek_addr = v;
        if (peek_addr < -16384) {
            peek_addr = 0xc000;
        } else if (peek_addr > -8192) {
            peek_addr = 0xe000;
        }
        break;
    case 37:
        v = arm_rx_frame[pos] & 255;
        break;
    case 38:
        v = arm_rx_frame[pos] & 255;
        break;
    }
}

/* Settings page 4: DC injection limits, battery calibration and wake request, charge and
   discharge limits, BMS writes. */
void arm_page4(unsigned int start)
{
    unsigned int pos;
    unsigned int v;
    pos = 0;
    v = 0;
    pos = start;
    switch (pos) {
    case 8:
        v = arm_rx_frame[pos] & 255;
        break;
    case 9:
        v = arm_rx_frame[pos] & 255;
        grid_func.bit.fast_trip_on = v;
        break;
    case 10:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 12:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.dci_limit = v;
        if (dsp_settings.rcmu_step_check_off == 1) {
            cfg.dci_limit = 1000;
        }
        limitu(&cfg.dci_limit, 1100, 30);
        break;
    case 14:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.dci_limit_b = v;
        if (dsp_settings.rcmu_step_check_off == 1) {
            cfg.dci_limit_b = 1000;
        }
        limitu(&cfg.dci_limit_b, 1100, 30);
        break;
    case 16:
        v = arm_rx_frame[pos] & 255;
        if (dc_meas.pv_v_max < 1600.0f && v == 1 || v == 0) {
            batt_cal_request = 0;
            low_batt_wake = 0;
        } else {
            if (!(fault_words.fault_batt.all & FB_BMS_LOST_M) && dc_meas.batt_v > 460.0f && low_batt_wake == 1) {
                cal_lowv_cnt = 0;
                cal_highv_cnt++;
                if (cal_highv_cnt > 200) {
                    cal_highv_cnt = 0;
                    low_batt_wake = 0;
                }
            } else if (!(fault_words.fault_batt.all & FB_BMS_LOST_M) && dc_meas.batt_v > 400.0f && low_batt_wake == 0) {
                if (dc_meas.batt_v > 460.0f) {
                    cal_lowv_cnt = 0;
                } else {
                    cal_lowv_cnt++;
                    if (cal_lowv_cnt > 200) {
                        cal_lowv_cnt = 0;
                        low_batt_wake = 1;
                    }
                }
            } else {
                cal_highv_cnt = 0;
                low_batt_wake = v;
            }
            batt_cal_request = v;
        }
        break;
    case 17:
        v = arm_rx_frame[pos] & 255;
        dsp_settings.bms_full_poll = v;
        break;
    case 18:
        v = arm_rx_frame[pos] & 255;
        grid_func.bit.fast_trip_v_on = v & 1;
        grid_func.bit.volt_watt_on = (v & 2) >> 1;
        grid_func.bit.rate_slope_on = (v & 4) >> 2;
        break;
    case 19:
        v = arm_rx_frame[pos] & 255;
        dsp_settings.batt_charge_limit_pct = v;
        limitu(&dsp_settings.batt_charge_limit_pct, 100, 1);
        break;
    case 20:
        v = arm_rx_frame[pos] & 255;
        dsp_settings.batt_discharge_limit_pct = v;
        limitu(&dsp_settings.batt_discharge_limit_pct, 100, 1);
        break;
    case 21:
        v = arm_rx_frame[pos] & 255;
        dsp_settings.discharge_min_soc = v;
        limitu(&dsp_settings.discharge_min_soc, 100, 1);
        break;
    case 22:
        v = arm_rx_frame[pos] & 255;
        grid_func.bit.island_detect_on = v;
        break;
    case 23:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 25:
        v = arm_rx_frame[pos] & 255;
        break;
    case 26:
        v = arm_rx_frame[pos] & 255;
        bms_hr2_request = v;
        break;
    case 27:
        v = arm_rx_frame[pos] & 255;
        bms_hr3_request = v;
        break;
    case 28:
        v = arm_rx_frame[pos] & 255;
        if (v != 0) {
            fault_words.batt_blocks.bit.meter_lost = 1;
        } else {
            fault_words.batt_blocks.bit.meter_lost = 0;
        }
        break;
    }
}

/* Settings page 5: PV, bus and grid calibration words. */
void arm_page5(unsigned int start)
{
    unsigned int pos;
    unsigned int v;
    pos = 0;
    v = 0;
    pos = start;
    switch (start) {
    case 8:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.cal_pv1_v = v;
        limitu(&cfg.cal_pv1_v, CAL_MAX, CAL_MIN);
        break;
    case 10:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 12:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        limitu(&v, CAL_MAX, CAL_MIN);
        cfg.cal_pv1_i = v;
        cfg.cal_pv1_p = cfg.cal_pv1_i;
        break;
    case 14:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 16:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        limitu(&v, CAL_MAX, CAL_MIN);
        cfg.cal_pv2_v = v;
        break;
    case 18:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 20:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        limitu(&v, CAL_MAX, CAL_MIN);
        cfg.cal_pv2_i = v;
        cfg.cal_pv2_p = cfg.cal_pv2_i;
        break;
    case 22:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 24:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.cal_bus_v = v;
        limitu(&cfg.cal_bus_v, CAL_MAX, CAL_MIN);
        break;
    case 26:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 28:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.cal_grid_v = v;
        limitu(&cfg.cal_grid_v, CAL_MAX, CAL_MIN);
        break;
    case 30:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 32:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 36:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 38:
        v = arm_rx_frame[pos] & 255;
        break;
    case 39:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 41:
        v = arm_rx_frame[pos] & 255;
        break;
    case 42:
        v = arm_rx_frame[pos] & 255;
        bms_hr4_request = v;
        break;
    }
}
