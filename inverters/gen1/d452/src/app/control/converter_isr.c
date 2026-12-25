// cflags: -Ooff
/* converter_isr.c: The converters' interrupt code, run from RAM. grid_period_isr and ecap2_isr time the zero
   crossings; epwm3_isr runs the inverter bridge (384 steps a grid period), control_isr the two PV
   boosts and the battery converter. All loops are integer arithmetic with 12 or 14 fraction bits,
   and the remainder is carried to the next step. */
#include "globals.h"

/* match: these callers take an unsigned int; util.c defines both with a long */
extern void warning_set(unsigned int bits);
extern void warning_clear(unsigned int bits);

// ebss-begin
unsigned int unused_AF89;
unsigned int ups_state_last;
unsigned int ctl_div16 = 0;
unsigned int unused_AF8D;
int i_sign = 1;
unsigned int leak_adc = 0;
unsigned int grid_sync = 0;
unsigned int unused_AF83 = 0;
unsigned int unused_AF80 = 0;
unsigned int unused_AF81 = 0;
int inv_phase_plain = 0;
unsigned int unused_AF87 = 0;
unsigned int bus_v_ref_now = 0;
unsigned int unused_AF85 = 0;
unsigned int unused_AF86 = 0;
int dci_smp = 0;
int relay_v_smp = 0;
int batt_v_smp = 0;
int grid_v_smp = 0;
unsigned int unused_AFBE = 0;
int pv2_i_adc = 0;
unsigned int pv2_v_smp = 0;
int pv1_i_adc = 0;
unsigned int hv_v_smp = 0;
int dcdc_i_smp2 = 0;
int inv_i_smp2 = 0;
int pv1_i_avg = 0;
int dci_trim = 0;
int dci_adc = 0;
unsigned int pv1_v_smp = 0;
int eps_v_smp = 0;
unsigned int bus_v_smp = 0;
int pv1_i_smp2 = 0;
int pv2_i_smp2 = 0;
unsigned int bus_v_adc = 0;
int pv2_i_avg = 0;
int dcdc_i_avg = 0;
unsigned int iso_sample = 0;
int inv_i_avg = 0;
long batt_v_sum = 0;
unsigned int unused_AFD9 = 0;
long unused_B012 = 0;
long hv_v_sum = 0;
unsigned long long leak_sq_sum = 0;
unsigned long long inv_i_sq_sum = 0;
long pv2_v_sum = 0;
unsigned int dc_sample_cnt = 0;
long ecap2_last = 0;
long eps_v_sq_sum = 0;
unsigned int iso_sample_cnt = 0;
unsigned int pv1_v_adc = 0;
int relay_v_adc = 0;
unsigned int hv_v_adc = 0;
int eps_v_adc = 0;
unsigned int batt_v_adc = 0;
unsigned int pv2_v_adc = 0;
unsigned int unused_AFD6 = 0;
long relay_v_sq_sum = 0;
long pv1_i_sq_sum = 0;
int inv_i_adc;
int inv_i_smp = 0;
int grid_v_adc = 0;
unsigned int ups_pass_cnt = 0;
unsigned int unused_AF9A = 0;
int grid_phase = 0;
int inv_phase_q = 0;
int inv_phase = 0;
unsigned int hv_precharge_up_div = 0;
unsigned int half_wave = 0;
unsigned int inv_pwm_on = 0;
unsigned int pv1_idle_cnt = 0;
unsigned int freq_shift = 0;
unsigned int unused_AF91;
int inv_cmp_neg = 0;
unsigned int unused_AF8F;
unsigned int unused_AF90;
unsigned int relay_pulse_div = 0;
unsigned int peak_sample_cnt = 0;
int grid_phase_q = PHASE_QUARTER;
int inv_cmp_pos = 0;
unsigned int unused_AF95 = 0;
unsigned int pwm3_low_on = 0;
unsigned int duty_sat_cnt = 0;
unsigned int pwm4_low_on = 0;
unsigned int grid_v_high_cnt = 0;
unsigned int inv_i_high_cnt = 0;
int dcdc_i_adc = 0;
int dcdc_i_smp = 0;
int pv1_i_smp = 0;
unsigned int sample_cnt = 0;
long grid_v_zero_sum = 0;
long dci_zero_sum = 0;
long pv2_i_sq_sum = 0;
long iso_sum = 0;
long grid_v_sq_sum = 0;
unsigned long dci_trim_div = 0;
long leak_sum = 0;
long ecap1_last = 0;
unsigned int freq_shift_time = 0;
unsigned int pv2_idle_cnt = 0;
long dci_sum = 0;
unsigned int discharge_v_div = 0;
unsigned int hv_precharge_down_div = 0;
long unused_AFEA;
unsigned int bus_low_cnt = 0;
int pv2_i_smp = 0;
unsigned int ups_check_div = 0;
unsigned long adc_zero_wait = 0;
long pi_acc = 0;
long pv1_v_sum = 0;
unsigned int ecap1_ovf_cnt = 0;
long bus_v_sum = 0;
long pv1_i_zero_sum = 0;
unsigned long discharge_ramp_div = 0;
unsigned int ecap2_ovf_cnt = 0;
long pv2_i_zero_sum = 0;
long grid_v_peak_sum = 0;
long inv_p_sum = 0;
long eps_v_zero_sum = 0;
long dcdc_i_zero_sum = 0;
long unused_AFE8;
long unused_AFE4;
long relay_v_zero_sum = 0;
long inv_i_zero_sum = 0;
unsigned long charge_ramp_div = 0;
long unused_B01C = 0;
unsigned int freq_shift_hits = 0;
long dcdc_i_sum = 0;
// ebss-end

/* The change-over to off-grid running, called from epwm3_isr. It starts when ups.enable is 1 and
   the grid voltage goes from good to bad with more than 200.0 V on the high side of the battery
   converter, or by ups_force. It blocks the bridge, clears the inverter's loops, puts the battery
   converter into discharge, moves the relays to off grid and sets the state to running off grid;
   epwm3_isr goes on from there. When the inverter already runs off grid it checks every 21 passes
   whether the battery must help (ups_force) or can be charged. match: "dead" is never used. */
void ups_transfer(void)
{
    long long dead;
    dead = 0;
    ups.v = grid_v_adc;
    ups_v_detect(&ups);
    ups_enable_copy = ups.enable;
    if (grid_connected == 0 && run_mode == RUN_ON && connect_step == 0) {
        ups_check_div++;
        if (ups_check_div > 20) {
            ups_check_div = 0;
            if ((pv_ok == 1 || batt_ok == 1) && bus_v_adc < bus_v_floor - 200) {
                if (batt_mode != BATT_DISCHARGE) {
                    ups_force = 1;
                    set_batt_mode(BATT_DISCHARGE);
                }
            } else if (bus_ramp_state == BUS_RAMP_DONE && discharge_bus_i <= -50 && pv_stage_on == 1 && batt_full == 0 && bus_v > bus_v_ref + 200 && hv_v_adc > 2800 && batt_ok == 1 && (batt_mode == BATT_IDLE || batt_mode > BATT_FLOAT)) {
                set_batt_mode(BATT_CHARGE_START);
            }
        }
    } else {
        ups_check_div = 0;
    }
    if (ups.enable == 1 || ups_force == 1) {
        if ((ups.state == UPS_V_BAD && ups_state_last == UPS_V_GOOD && inv_state != INV_EPS && ups.active == 0 && hv_v > 2000) || (ups_force == 1 && ups.active == 0)) {
            if (ups_force == 1) {
                ups_force = 0;
                ups_keep_relays = 1;
            }
            GpioDataRegs.GPBSET.bit.GPIO56 = 1;
            ups_count++;
            ups.active = 1;
            ups_run_time = 0;
            ups_run_time2 = 0;
            var_A726 = 0;
            inv_i_active = 0;
            inv_i_max = 1800;
            phase_lead = 0;
            bus_ramp_state = BUS_RAMP_DONE;
            bus_ramp_drop = 0;
            bus_ramp_div = 0;
            bus_ramp_done = 3;
            eps_v_err = 0;
            eps_v_err_last = 0;
            eps_i_ref = 0;
            eps_i_ref_rem = 0;
            eps_i_ref_last = 0;
            inv_i_err = 0;
            inv_i_err_last = 0;
            inv_i_err_last2 = 0;
            inv_i_out = 0;
            inv_i_out_last = 0;
            inv_i_out_last2 = 0;
            inv_duty_rem = 0;
            inv_duty = 0;
            inv_i_ref = 0;
            react_peak = 0;
            react_peak_last = 0;
            EPwm3Regs.AQSFRC.bit.RLDCSF = 2;
            EPwm4Regs.AQSFRC.bit.RLDCSF = 2;
            EPwm3Regs.DBCTL.bit.OUT_MODE = 0;
            EPwm4Regs.DBCTL.bit.OUT_MODE = 0;
            EPwm3Regs.DBCTL.bit.POLSEL = 0;
            EPwm4Regs.DBCTL.bit.POLSEL = 0;
            EPwm3Regs.AQCSFRC.bit.CSFA = 1;
            EPwm3Regs.AQCSFRC.bit.CSFB = 1;
            EPwm4Regs.AQCSFRC.bit.CSFA = 1;
            EPwm4Regs.AQCSFRC.bit.CSFB = 1;
            if (dcdc_mode != DCDC_DISCHARGE || batt_mode != BATT_DISCHARGE) {
                discharge_ctrl_clear();
                charge_ctrl_clear();
                EPwm5Regs.AQCSFRC.bit.CSFA = 1;
                EPwm5Regs.AQCSFRC.bit.CSFB = 1;
                EPwm7Regs.AQCSFRC.bit.CSFA = 1;
                EPwm7Regs.AQCSFRC.bit.CSFB = 1;
                EPwm8Regs.AQCSFRC.bit.CSFA = 1;
                EPwm8Regs.AQCSFRC.bit.CSFB = 1;
                EPwm7Regs.CMPA.half.CMPA = LV_PWM_PERIOD;
                EPwm7Regs.CMPB = 0;
                EPwm5Regs.CMPA.half.CMPA = pwm_period;
                EPwm8Regs.CMPA.half.CMPA = LV_PWM_PERIOD;
                EPwm8Regs.CMPB = 0;
                EPwm5Regs.CMPB = pwm_period;
            }
            if (batt_mode != BATT_DISCHARGE) {
                dcdc_start_discharge();
                batt_mode = BATT_DISCHARGE;
            }
            grid_connected = 0;
            if (ups_keep_relays == 0) {
                eps_relay_a_set(1);
                eps_relay_b_set(1);
                output_relay_en = 0;
                relay_drive_set(0);
                output_permitted = 0;
                relay_pulse_cnt = 0;
            }
            run_mode = RUN_ON;
            connect_step = 0;
            power_limit = rated_power;
            charge_i_ref = 0;
            discharge_i_ref = 0;
            inv_state = INV_EPS;
            mppt_state = MPPT_NONE;
            dcdc_reset = 0;
            ups_pwm_on = 0;
            trip_timer = 0;
            connect_countdown = 0;
        }
        ups_state_last = ups.state;
    }
}

/* Three empty loops: a pause of some cycles between two switch settings. */
void short_delay(void)
{
    unsigned int i = 0;
    for (i = 0; i < 3; i++) {
    }
}

/* ECAP1, once per grid period: measures the period (90 MHz counts), hands the period's sums to
   task1 and sets pwm_period to 1/768 of it (x 1365 / 2^20, 1674 to 2930): the counters run up and
   down, so a grid period has 384 PWM periods. While running it shifts the PWM period by 12 counts,
   24 with freq_shift_on, 15 periods one way and 15 the other: when the grid period follows by more
   than 5000 counts 4 times in a row, the inverter is alone (island_found) and the converters
   restart. match: the first ECCLR line only reads the flag, and both arms of the test on
   freq_shift_hits are the same. */
interrupt void grid_period_isr(void)
{
    unsigned long period;
    long now;
    now = ECap1Regs.CAP1;
    if (ECap1Regs.ECFLG.bit.CTROVF == 1) {
        ECap1Regs.ECCLR.bit.CTROVF;
        if (ecap1_ovf_cnt == 0) {
            ecap1_ovf_cnt++;
        }
    }
    period = now - ecap1_last;
    ecap1_ovf_cnt = 0;
    ecap1_last = now;
    if (period >= PERIOD_70HZ) {
        if (grid_period_ok_cnt >= 10) {
            grid_present = 1;
            leak_done = leak_sum;
            leak_sq_done = leak_sq_sum;
            leak_sum = 0;
            leak_sq_sum = 0;
            pv1_i_sq_done = pv1_i_sq_sum;
            pv2_i_sq_done = pv2_i_sq_sum;
            dcdc_i_done = dcdc_i_sum;
            pv1_i_sq_sum = 0;
            pv2_i_sq_sum = 0;
            dcdc_i_sum = 0;
            dci_sum = 0;
            relay_v_sq_done = relay_v_sq_sum;
            relay_v_sq_sum = 0;
            inv_i_sq_done = inv_i_sq_sum;
            inv_i_sq_sum = 0;
            grid_sync = 1;
            inv_p_done = inv_p_sum;
            inv_p_sum = 0;
            grid_samples = sample_cnt;
            sample_cnt = 0;
            grid_v_peak_done = grid_v_peak_sum;
            grid_v_peak_sum = 0;
            peak_samples = peak_sample_cnt;
            peak_sample_cnt = 0;
            grid_v_sq_done = grid_v_sq_sum;
            grid_v_sq_sum = 0;
            eps_v_sq_done = eps_v_sq_sum;
            eps_v_sq_sum = 0;
            dci_done = 0;
            if (grid_cycle_cnt < 101) {
                grid_cycle_cnt++;
            }
            grid_period = period;
            pwm_period = (unsigned long long)grid_period * 1365 >> 20;
            if (pwm_period < 1674) {
                pwm_period = 1674;
            }
            if (pwm_period > 2930) {
                pwm_period = 2930;
            }
            if (run_mode == RUN_ON && grid_connected == 1) {
                if (freq_shift_on == 1) {
                    freq_shift_step++;
                    if (freq_shift_time < 150) {
                        freq_shift_time++;
                    } else {
                        if (hr115 == 0) {
                            anti_island_off = 1;
                        }
                        freq_shift_on = 0;
                        freq_check_wait = 0;
                        freq_shift_time = 0;
                        freq_shift_hits = 0;
                        island_found = 0;
                    }
                } else {
                    freq_shift_time = 0;
                    freq_shift_hits = 0;
                    freq_shift_step = 16;
                    grid_period_ext[0] = grid_period;
                    grid_period_ext[9] = grid_period_ext[0];
                }
                if (freq_shift_step > 15) {
                    if (freq_shift_on == 1) {
                        freq_shift = 24;
                    } else {
                        freq_shift = 12;
                    }
                    if (grid_period_ext[9] < grid_period) {
                        grid_period_ext[9] = grid_period;
                    }
                    if (freq_shift_step == 30) {
                        freq_shift_step = 0;
                        if (freq_shift_hits == 0) {
                            if (grid_period_ext[9] > grid_period_ext[0] && grid_period_ext[9] - grid_period_ext[0] > 5000) {
                                if (freq_shift_hits < 4) {
                                    freq_shift_hits++;
                                }
                            } else {
                                freq_shift_hits = 0;
                            }
                        } else if (grid_period_ext[9] > grid_period_ext[0] && grid_period_ext[9] - grid_period_ext[0] > 5000) {
                            if (freq_shift_hits < 4) {
                                freq_shift_hits++;
                            }
                        } else {
                            freq_shift_hits = 0;
                        }
                        grid_period_ext[0] = grid_period_ext[9];
                    }
                } else if (freq_shift_step != 0) {
                    if (freq_shift_on == 1) {
                        freq_shift = 65512;
                    } else {
                        freq_shift = 65524;
                    }
                    if (grid_period_ext[0] > grid_period) {
                        grid_period_ext[0] = grid_period;
                    }
                    if (freq_shift_step == 15) {
                        if (freq_shift_hits == 0) {
                            if (grid_period_ext[9] > grid_period_ext[0] && grid_period_ext[9] - grid_period_ext[0] > 5000) {
                                if (freq_shift_hits < 4) {
                                    freq_shift_hits++;
                                }
                            } else {
                                freq_shift_hits = 0;
                            }
                        } else if (grid_period_ext[9] > grid_period_ext[0] && grid_period_ext[9] - grid_period_ext[0] > 5000) {
                            if (freq_shift_hits < 4) {
                                freq_shift_hits++;
                            }
                        } else {
                            freq_shift_hits = 0;
                        }
                        grid_period_ext[9] = grid_period_ext[0];
                    }
                }
                if (freq_shift_hits >= 4 && island_found == 0) {
                    mppt_state = MPPT_RESTART;
                    dcdc_reset = 1;
                    island_found = 1;
                }
            } else {
                freq_shift = 0;
            }
            pwm_period += freq_shift;
            EPwm1Regs.TBPRD = pwm_period;
            EPwm3Regs.TBPRD = pwm_period;
            EPwm4Regs.TBPRD = pwm_period;
            EPwm5Regs.TBPRD = pwm_period;
        }
        os_post_isr(1, EV_GRID_PERIOD);
    }
    ECap1Regs.ECCLR.bit.CEVT1 = 1;
    ECap1Regs.ECCLR.bit.INT = 1;
    ECap1Regs.ECCTL2.bit.REARM = 1;
    PieCtrlRegs.PIEACK.all = 8;
}

/* ECAP2: the period of the off-grid voltage. Toggles GPIO10 at each edge. */
interrupt void ecap2_isr(void)
{
    unsigned long period;
    long now;
    now = ECap2Regs.CAP1;
    if (ECap2Regs.ECFLG.bit.CTROVF == 1) {
        ECap2Regs.ECCLR.bit.CTROVF;
        if (ecap2_ovf_cnt == 0) {
            ecap2_ovf_cnt++;
        }
    }
    eps_zero_set(PIN_TOGGLE);
    period = now - ecap2_last;
    ecap2_ovf_cnt = 0;
    ecap2_last = now;
    if (period >= PERIOD_70HZ) {
        eps_period = period;
    }
    ECap2Regs.ECCLR.bit.CEVT1 = 1;
    ECap2Regs.ECCLR.bit.INT = 1;
    ECap2Regs.ECCTL2.bit.REARM = 1;
    PieCtrlRegs.PIEACK.all = 8;
}

/* Once per PWM period, 384 times per grid period: the inverter bridge (EPWM3 and EPWM4). In order:
   the change-over, the relay pulses, the ADC zeros after start, the samples, the current reference,
   the current loop and the duty, and the sums for the measurements. The reference comes from the
   bus voltage loop (once per half period) and the reactive share on grid, and from the voltage loop
   off grid. */
interrupt void epwm3_isr(void)
{
    if (AdcRegs.ADCINTFLG.bit.ADCINT1 == 0) {
        AdcRegs.ADCSOCFRC1.all = 36828;
    }
    if (trip_timer != 0) {
        mppt_state = MPPT_RESTART;
        dcdc_reset = 1;
    }
    ups_transfer();
    if (mppt_state == MPPT_RESTART && precharge_on == 0 && mppt_running == 1) {
        pv_stage_restart();
    }
    if (output_relay_en == 0) {
        output_relay_off();
    }
    if (grid_connected == 0) {
        ct_step_mode1 = CT_STEP_OFF;
    }
    /* bridge off: outputs forced low */
    if (inv_state == INV_OFF) {
        inv_pwm_on = 0;
        i_sign = 1;
        EPwm3Regs.AQSFRC.bit.RLDCSF = 2;
        EPwm4Regs.AQSFRC.bit.RLDCSF = 2;
        EPwm3Regs.DBCTL.bit.OUT_MODE = 0;
        EPwm4Regs.DBCTL.bit.OUT_MODE = 0;
        EPwm3Regs.DBCTL.bit.POLSEL = 0;
        EPwm4Regs.DBCTL.bit.POLSEL = 0;
        EPwm3Regs.AQCSFRC.bit.CSFA = 1;
        EPwm3Regs.AQCSFRC.bit.CSFB = 1;
        EPwm4Regs.AQCSFRC.bit.CSFA = 1;
        EPwm4Regs.AQCSFRC.bit.CSFB = 1;
        pwm4_low_on = 0;
        pwm3_low_on = 0;
        inv_duty = 0;
    }
    /* the change-over: 340 passes (18 ms at 50 Hz) with the bridge off, then off-grid running */
    if (ups.active == 1) {
        if (ups_pass_cnt < 340) {
            ups_pass_cnt++;
            EPwm3Regs.AQSFRC.bit.RLDCSF = 2;
            EPwm4Regs.AQSFRC.bit.RLDCSF = 2;
            EPwm3Regs.DBCTL.bit.OUT_MODE = 0;
            EPwm4Regs.DBCTL.bit.OUT_MODE = 0;
            EPwm3Regs.DBCTL.bit.POLSEL = 0;
            EPwm4Regs.DBCTL.bit.POLSEL = 0;
            EPwm3Regs.AQCSFRC.bit.CSFA = 1;
            EPwm3Regs.AQCSFRC.bit.CSFB = 1;
            EPwm4Regs.AQCSFRC.bit.CSFA = 1;
            EPwm4Regs.AQCSFRC.bit.CSFB = 1;
            inv_i_active = 0;
            inv_i_max = 1800;
            phase_lead = 0;
            bus_ramp_state = BUS_RAMP_DONE;
            bus_ramp_drop = 0;
            bus_ramp_div = 0;
            bus_ramp_done = 3;
            eps_v_err = 0;
            eps_v_err_last = 0;
            eps_i_ref = 0;
            eps_i_ref_rem = 0;
            eps_i_ref_last = 0;
            inv_i_err = 0;
            inv_i_err_last = 0;
            inv_i_err_last2 = 0;
            inv_i_out = 0;
            inv_i_out_last = 0;
            inv_i_out_last2 = 0;
            inv_duty_rem = 0;
            inv_duty = 0;
            inv_i_ref = 0;
            react_peak = 0;
            react_peak_last = 0;
            grid_connected = 0;
            if (ups_keep_relays == 0) {
                eps_relay_a_set(1);
                eps_relay_b_set(1);
                output_relay_en = 0;
                relay_drive_set(0);
                output_permitted = 0;
                relay_pulse_cnt = 0;
            }
            run_mode = RUN_ON;
            connect_step = 0;
            power_limit = rated_power;
            charge_i_ref = 0;
            discharge_i_ref = 0;
            ups_pwm_on = 0;
            trip_timer = 0;
            trip_timer = 0;
            dcdc_mode = DCDC_DISCHARGE;
            dcdc_reset = 0;
            grid_connected = 0;
            discharge_i_ref = 1800;
            batt_mode = BATT_DISCHARGE;
            connect_countdown = 0;
            ups_pass_total += 1;
        } else {
            ups_keep_relays = 0;
            ups.active = 0;
            grid_connected = 0;
            inv_state = INV_EPS;
            mppt_state = MPPT_NONE;
            dcdc_reset = 0;
            run_mode = RUN_ON;
            trip_timer = 0;
            dcdc_mode = DCDC_DISCHARGE;
            dcdc_reset = 0;
            discharge_i_ref = 1800;
            batt_mode = BATT_DISCHARGE;
            connect_step = 0;
            inv_i_max = 1800;
            connect_countdown = 0;
            if (ups_pwm_on == 0) {
                inv_pwm_on = 0;
                ups_pwm_on = 1;
                EPwm3Regs.AQSFRC.bit.RLDCSF = 3;
                EPwm4Regs.AQSFRC.bit.RLDCSF = 3;
            } else {
                EPwm3Regs.AQSFRC.bit.RLDCSF = 2;
                EPwm4Regs.AQSFRC.bit.RLDCSF = 2;
            }
            EPwm3Regs.DBCTL.bit.POLSEL = 2;
            EPwm4Regs.DBCTL.bit.POLSEL = 2;
        }
        charge_ctrl_clear();
        relay_pulse_cnt = 10;
    } else {
        ups_pass_cnt = 0;
        var_A726 = 1;
    }
    /* the output relay: on for 2 passes of 3 */
    if (relay_pulse_cnt >= 10) {
        if (relay_pulse_div < 2) {
            relay_pulse_div++;
            relay_drive_set(1);
        } else {
            relay_pulse_div = 0;
            relay_drive_set(0);
        }
    } else {
        relay_pulse_div = 0;
    }
    /* running: start the PV stage and the battery converter */
    if (connect_countdown == 0 && connect_step == 0) {
        if (pv_ok == 1) {
            pv_stage_on = 1;
        }
        if (batt_ok == 1 && dcdc_mode == DCDC_OFF) {
            if (batt_mode != BATT_IDLE && batt_mode <= BATT_FLOAT) {
                dcdc_start_charge();
            } else if (batt_mode == BATT_DISCHARGE) {
                dcdc_start_discharge();
            }
        }
    }
    /* the samples */
    while (AdcRegs.ADCINTFLG.bit.ADCINT1 == 0);
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
    pv1_i_smp = AdcResult.ADCRESULT2;
    pv2_i_smp = AdcResult.ADCRESULT3;
    iso_sample = AdcResult.ADCRESULT4;
    relay_v_smp = AdcResult.ADCRESULT6;
    inv_i_smp = AdcResult.ADCRESULT7;
    dci_smp = AdcResult.ADCRESULT8;
    leak_adc = AdcResult.ADCRESULT9;
    grid_v_smp = AdcResult.ADCRESULT10;
    eps_v_smp = AdcResult.ADCRESULT11;
    dcdc_i_smp = AdcResult.ADCRESULT15;
    /* 4 s after the settings arrive: 768 samples for the zero of each sensor */
    if (adc_zero_wait < 0x12C00 && arm_pages_seen == ARM_PAGES_ALL) {
        adc_zero_wait += 1;
    }
    if (run_mode != RUN_ON && adc_zero_wait >= 0x12C00 && adc_zero_cnt < 768) {
        adc_zero_cnt += 1;
        inv_i_zero_sum += (long)inv_i_smp;
        dci_zero_sum += (long)dci_smp;
        relay_v_zero_sum += (long)relay_v_smp;
        grid_v_zero_sum += (long)grid_v_smp;
        eps_v_zero_sum += (long)eps_v_smp;
        dcdc_i_zero_sum += (long)dcdc_i_smp;
        pv1_i_zero_sum += (long)pv1_i_smp;
        pv2_i_zero_sum += (long)pv2_i_smp;
    }
    pv1_i_smp -= pv1_i_zero;
    if (pv1_i_smp < 0) {
        pv1_i_smp = 0;
    }
    pv2_i_smp -= pv2_i_zero;
    if (pv2_i_smp < 0) {
        pv2_i_smp = 0;
    }
    grid_v_smp -= grid_v_zero;
    eps_v_smp -= eps_v_zero;
    relay_v_smp -= relay_v_zero;
    inv_i_smp -= inv_i_zero;
    dcdc_i_smp -= dcdc_i_zero;
    dci_smp -= dci_zero;
    inv_i_avg = (inv_i_smp2 + inv_i_smp) >> 1;
    if (run_mode == RUN_ON) {
        /* dci_trim: one count every 3 s of running while dci_mean is beyond 150 */
        if (dci_trim_div < 57616) {
            dci_trim_div += 1;
        }
        if (dci_trim_div == 57616) {
            dci_trim_div = 0;
            if (dci_mean > 150) {
                dci_trim++;
            } else if (dci_mean < -150) {
                dci_trim--;
            }
        }
        if (dci_trim < -200) {
            dci_trim = 65336;
        }
        if (dci_trim > 200) {
            dci_trim = 200;
        }
    } else {
        dci_trim = 0;
        dci_trim_div = 0;
    }
    /* to 0.1 V and 0.01 A; two readings above 400.0 V, or 42.00 A on grid, restart the converters */
    grid_v_adc = (long)grid_v_smp * 2104 >> 10;
    eps_v_adc = (long)eps_v_smp * 2104 >> 10;
    relay_v_adc = (long)relay_v_smp * 2104 >> 10;
    if ((unsigned long)fabs((float)grid_v_adc) > 4000 || (unsigned long)fabs((float)relay_v_adc) > 4000) {
        grid_v_high_cnt++;
        if (grid_v_high_cnt >= 2) {
            grid_v_high_cnt = 0;
            if (grid_connected == 1) {
                mppt_state = MPPT_RESTART;
                dcdc_reset = 1;
            }
        }
    } else {
        grid_v_high_cnt = 0;
    }
    if (dci_smp > 2400) {
        dci_smp = 2400;
    }
    inv_i_adc = (long)inv_i_avg * 2146 >> 10;
    dci_adc = (long)dci_smp * 33500 >> 12;
    if (grid_connected == 1) {
        if (inv_i_adc > 4200 || inv_i_adc < -4200) {
            if (inv_i_high_cnt == 0) {
                inv_i_high_cnt++;
            } else {
                inv_i_high_cnt = 0;
                mppt_state = MPPT_RESTART;
                dcdc_reset = 1;
            }
        } else {
            inv_i_high_cnt = 0;
        }
    } else {
        inv_i_high_cnt = 0;
    }
    /* the current reference */
    inv_cmp_pos = 0;
    inv_cmp_neg = 0;
    if (inv_state != INV_OFF) {
        if (inv_state == INV_GRID) {
            if (inv_phase == 0 || inv_phase == PHASE_HALF) {
                /* the peak current: by the power in a PV_BUS_RAMP mode, else a PI loop on the bus voltage */
                if (pv1_boost_on == 0 && pv2_boost_on == 0 && pv_bus_mode_now > 10) {
                    if (inv_p_now < power_limit) {
                        if (inv_i_peak < inv_i_limit) {
                            inv_i_peak += 2;
                        }
                    } else if (inv_p_now > 200 + power_limit && inv_i_peak > 2) {
                        inv_i_peak -= 2;
                    }
                } else {
                    inv_i_peak_last = inv_i_peak;
                    if (0) {
                        /* match: a disabled statement; what it was is not known */
                        mppt_state = MPPT_RESTART;
                    }
                    if (bus_v_adc > bus_v_limit - 100 || bus_v > bus_v_ref_now + 200) {
                        pi_acc = ((long)inv_i_peak << 12) + (long)bus_v_err * (-3500) + (long)bus_v_err_last * 3000 + inv_i_peak_rem;
                    } else {
                        pi_acc = ((long)inv_i_peak << 12) + (long)bus_v_err * (-2200) + (long)bus_v_err_last * 2000 + inv_i_peak_rem;
                    }
                    if (pi_acc >= 0) {
                        inv_i_peak = pi_acc >> 12;
                        inv_i_peak_rem = pi_acc & 4095;
                    } else {
                        pi_acc = -pi_acc;
                        inv_i_peak = pi_acc >> 12;
                        inv_i_peak_rem = pi_acc & 4095;
                        inv_i_peak = -inv_i_peak;
                        inv_i_peak_rem = -inv_i_peak_rem;
                    }
                    if (inv_i_peak > inv_i_peak_last + 300) {
                        inv_i_peak = inv_i_peak_last + 300;
                    } else if (inv_i_peak < inv_i_peak_last - 300) {
                        inv_i_peak = inv_i_peak_last - 300;
                    }
                }
                if (inv_i_peak >= inv_i_max) {
                    inv_i_peak = inv_i_max;
                } else if (inv_i_peak <= -inv_i_max) {
                    inv_i_peak = -inv_i_max;
                }
                if (inv_i_peak >= 0) {
                    i_sign = 1;
                } else {
                    i_sign = 0xFFFF;
                }
                /* the gains by the size of the current, in ADC counts */
                if (fabs((float)inv_i_peak) < 300 || enable_60hz == 1) {
                    if ((hr176 & HR176_LOW_GAIN)) {
                        inv_kp = 36180;
                        inv_ki = 32770;
                    } else {
                        inv_kp = 37030;
                        inv_ki = 32770;
                    }
                } else if (fabs((float)inv_i_peak) < 800) {
                    if ((hr176 & HR176_LOW_GAIN)) {
                        inv_kp = 28770;
                        inv_ki = 26210;
                    } else {
                        inv_kp = 32900;
                        inv_ki = 29490;
                    }
                } else if ((hr176 & HR176_LOW_GAIN)) {
                    inv_kp = 27920;
                    inv_ki = 26210;
                } else {
                    inv_kp = 32050;
                    inv_ki = 29490;
                }
            }
            /* the active part follows the sine of inv_phase, the reactive part that of inv_phase_q */
            inv_i_active = (int)((long)inv_i_peak * sine_tbl[inv_phase] >> 14) - dci_trim;
            if (inv_phase == 0) {
                react_peak_last = react_peak;
            }
            if (reactive_on == 1 && inv_i_peak > 0) {
                if (pf_x1000 > 0) {
                    pf_index = 1000 - pf_x1000 - pf_trim;
                    if (pf_index < 0) {
                        pf_index = 0;
                    }
                    if (pf_index > 250) {
                        pf_index = 250;
                    }
                    if (pv_bus_mode_now == PV_BUS_NORMAL && pf_index <= 250) {
                        react_peak = (long)inv_i_peak * pf_react_tbl[pf_index] >> 10;
                    }
                } else {
                    pf_index = 1000 - (pf_trim - pf_x1000);
                    if (pf_index < 0) {
                        pf_index = 0;
                    }
                    if (pf_index > 250) {
                        pf_index = 250;
                    }
                    if (pv_bus_mode_now == PV_BUS_NORMAL && pf_index <= 250) {
                        react_peak = -(int)((long)inv_i_peak * pf_react_tbl[pf_index] >> 10);
                    }
                }
            } else {
                react_peak = 0;
            }
            if (react_peak - react_peak_last > 20) {
                react_peak = react_peak_last + 20;
            } else if (react_peak_last - react_peak > 20) {
                react_peak = react_peak_last - 20;
            }
            inv_i_react = (long)react_peak * sine_tbl[inv_phase_q] >> 14;
            if (modulation_mode == 1 && (inv_phase_plain == PHASE_HALF || inv_phase_plain == 0)) {
                inv_i_out = 0;
                inv_i_out_last = 0;
                inv_i_out_last2 = 0;
                inv_i_err = 0;
                inv_i_err_last = 0;
                inv_i_err_last2 = 0;
                inv_duty_rem = 0;
            }
            inv_i_ref = inv_i_active + ct_sign * inv_i_react;
        } else if (inv_state == INV_EPS) {
            i_sign = 1;
            /* off grid: PI loop on the output voltage; during the relay steps it follows the grid */
            eps_v_err_last = eps_v_err;
            if (connect_step == 0) {
                if (bus_v_adc < bus_v_min_ref - 150) {
                    if (eps_v_peak > 1238) {
                        eps_v_peak -= 2;
                    }
                } else if (eps_v_peak < 1514) {
                    eps_v_peak += 2;
                }
                eps_v_err = (int)((long)sine_tbl[inv_phase] * eps_v_peak >> 14) - eps_v_smp;
            } else {
                eps_v_err = grid_v_smp - relay_v_smp;
            }
            eps_i_ref_last = eps_i_ref;
            pi_acc = ((long)eps_i_ref << 12) + (long)eps_v_err * 3000 - (long)eps_v_err_last * 2500 + (long)eps_i_ref_rem;
            if (pi_acc >= 0) {
                eps_i_ref = pi_acc >> 12;
                eps_i_ref_rem = pi_acc & 4095;
            } else {
                pi_acc = -pi_acc;
                eps_i_ref = pi_acc >> 12;
                eps_i_ref_rem = pi_acc & 4095;
                eps_i_ref = -eps_i_ref;
                eps_i_ref_rem = -eps_i_ref_rem;
            }
            if (eps_i_ref >= inv_i_max) {
                eps_i_ref = inv_i_max;
            } else if (eps_i_ref <= -inv_i_max) {
                eps_i_ref = -inv_i_max;
            }
            if (eps_i_ref > eps_i_ref_last + 500) {
                eps_i_ref = eps_i_ref_last + 500;
            } else if (eps_i_ref < eps_i_ref_last - 500) {
                eps_i_ref = eps_i_ref_last - 500;
            }
            inv_i_ref = eps_i_ref;
        } else {
            inv_i_ref = 0;
        }
        /* the current loop, 14 fraction bits; on grid the grid voltage is added to its result */
        inv_i_err_last2 = inv_i_err_last;
        inv_i_err_last = inv_i_err;
        inv_i_err = inv_i_ref - inv_i_avg;
        inv_i_out_last2 = inv_i_out_last;
        inv_i_out_last = inv_i_out;
        pi_acc = (inv_i_out_last << 14) + (long)inv_i_err * inv_kp - (long)inv_i_err_last * inv_ki + (long)inv_duty_rem;
        if (pi_acc >= 2147483645) {
            pi_acc = 2147483645;
        }
        if (pi_acc <= -2147483645) {
            pi_acc = -2147483645;
        }
        if (pi_acc >= 0) {
            inv_i_out = (long)(int)(pi_acc >> 14);
            inv_duty_rem = pi_acc & 0x3FFF;
        } else {
            pi_acc = -pi_acc;
            inv_i_out = (long)(int)(pi_acc >> 14);
            inv_duty_rem = pi_acc & 0x3FFF;
            inv_i_out = -inv_i_out;
            inv_duty_rem = -inv_duty_rem;
        }
        if (inv_i_out > 200 + inv_i_out_last) {
            inv_i_out = 200 + inv_i_out_last;
        }
        if (inv_i_out < inv_i_out_last - 200) {
            inv_i_out = inv_i_out_last - 200;
        }
        if (inv_state == INV_GRID) {
            inv_duty = inv_i_out + ((long long)grid_v_smp * (unsigned int)grid_ff_scale * grid_ff_gain >> 22);
        } else if (inv_state == INV_EPS) {
            inv_duty = inv_i_out;
        }
        inv_duty = (long)inv_duty * bus_scale >> 12;
        /* 26 passes in a row at full duty restart the converters */
        if (inv_duty > pwm_period || inv_duty < -pwm_period) {
            duty_sat_cnt++;
            if (duty_sat_cnt > 25) {
                duty_sat_cnt = 0;
                if (grid_connected == 1) {
                    mppt_state = MPPT_RESTART;
                    dcdc_reset = 1;
                }
            }
        } else {
            duty_sat_cnt = 0;
        }
        if (inv_duty > pwm_period) {
            inv_duty = pwm_period;
        }
        if (inv_duty < -pwm_period) {
            inv_duty = -pwm_period;
        }
        if (modulation_mode == 1) {
            if (inv_phase_plain >= 0 && inv_phase_plain < PHASE_HALF) {
                if (inv_duty < 0) {
                    inv_i_err_last2 = 0;
                    inv_i_out = 0;
                    inv_i_out_last = 0;
                    inv_i_err = 0;
                    inv_i_err_last = 0;
                    inv_duty_rem = 0;
                    inv_i_out_last2 = 0;
                    inv_duty = 0;
                }
            } else if (inv_duty > 0) {
                inv_i_out_last2 = 0;
                inv_i_out = 0;
                inv_i_out_last = 0;
                inv_i_err_last = 0;
                inv_i_err_last2 = 0;
                inv_i_err = 0;
                inv_duty_rem = 0;
                inv_duty = 0;
            }
        }
        /* one leg by the sign of the duty; the first pulse of a half wave is shortened */
        if (inv_duty > 0 || (inv_duty == 0 && inv_phase_plain >= 0 && inv_phase_plain < PHASE_HALF)) {
            inv_cmp_pos = inv_duty;
            inv_cmp_neg = 0;
            if (half_wave == 1) {
                half_wave = 0;
                if (inv_cmp_pos > pwm_period - 450) {
                    inv_cmp_pos = pwm_period - 450;
                }
            }
            if (modulation_mode == 1) {
                EPwm3Regs.DBCTL.bit.OUT_MODE = 0;
                EPwm3Regs.AQCSFRC.bit.CSFA = 0;
                EPwm3Regs.AQCSFRC.bit.CSFB = 1;
                pwm3_low_on = 0;
                if (pwm4_low_on == 0) {
                    short_delay();
                    pwm4_low_on = 1;
                }
                EPwm4Regs.DBCTL.bit.OUT_MODE = 3;
                EPwm4Regs.AQCSFRC.bit.CSFA = 0;
                EPwm4Regs.AQCSFRC.bit.CSFB = 0;
            }
        } else if (inv_duty < 0 || (inv_duty == 0 && inv_phase_plain >= PHASE_HALF)) {
            inv_cmp_pos = 0;
            inv_cmp_neg = (unsigned long)fabs((float)inv_duty);
            if (half_wave == 0) {
                half_wave = 1;
                if (inv_cmp_neg > pwm_period - 450) {
                    inv_cmp_neg = pwm_period - 450;
                }
            }
            if (modulation_mode == 1) {
                EPwm4Regs.DBCTL.bit.OUT_MODE = 0;
                EPwm4Regs.AQCSFRC.bit.CSFA = 0;
                EPwm4Regs.AQCSFRC.bit.CSFB = 1;
                pwm4_low_on = 0;
                if (pwm3_low_on == 0) {
                    short_delay();
                    pwm3_low_on = 1;
                }
                EPwm3Regs.DBCTL.bit.OUT_MODE = 3;
                EPwm3Regs.AQCSFRC.bit.CSFA = 0;
                EPwm3Regs.AQCSFRC.bit.CSFB = 0;
            }
        }
    }
    /* the sums for task1 */
    EPwm4Regs.CMPA.half.CMPA = inv_cmp_pos;
    EPwm3Regs.CMPA.half.CMPA = inv_cmp_neg;
    leak_sum += (long)leak_adc;
    leak_sq_sum += (unsigned long)leak_adc * leak_adc;
    inv_i_sq_sum += (unsigned long)((long)inv_i_adc * inv_i_adc);
    grid_v_sq_sum += (long)grid_v_adc * grid_v_adc;
    eps_v_sq_sum += (long)eps_v_adc * eps_v_adc;
    relay_v_sq_sum += (long)relay_v_adc * relay_v_adc;
    if (grid_present == 1) {
        inv_p_sum += (long)grid_v_adc * inv_i_adc;
    } else {
        inv_p_sum += (long)eps_v_adc * inv_i_adc;
    }
    pv1_i_sq_sum += (long)pv1_i_adc * pv1_i_adc;
    pv2_i_sq_sum += (long)pv2_i_adc * pv2_i_adc;
    dcdc_i_sum += (long)dcdc_i_adc;
    dci_sum += (long)dci_adc;
    sample_cnt++;
    if ((grid_phase >= 90 && grid_phase <= 94) || (grid_phase >= 282 && grid_phase <= 286)) {
        grid_v_peak_sum += (unsigned long)fabs((float)grid_v_adc);
        peak_sample_cnt++;
    }
    if (inv_state != INV_OFF) {
        if (inv_pwm_on == 0) {
            inv_pwm_on = 1;
            EPwm3Regs.AQSFRC.bit.RLDCSF = 3;
            EPwm4Regs.AQSFRC.bit.RLDCSF = 3;
        } else {
            EPwm3Regs.AQSFRC.bit.RLDCSF = 2;
            EPwm4Regs.AQSFRC.bit.RLDCSF = 2;
        }
        EPwm3Regs.DBCTL.bit.POLSEL = 2;
        EPwm4Regs.DBCTL.bit.POLSEL = 2;
        if (modulation_mode == 0) {
            EPwm3Regs.DBCTL.bit.OUT_MODE = 3;
            EPwm4Regs.DBCTL.bit.OUT_MODE = 3;
            EPwm3Regs.AQCSFRC.bit.CSFA = 0;
            EPwm3Regs.AQCSFRC.bit.CSFB = 0;
            EPwm4Regs.AQCSFRC.bit.CSFA = 0;
            EPwm4Regs.AQCSFRC.bit.CSFB = 0;
        }
    }
    EPwm3Regs.ETCLR.bit.INT = 1;
    PieCtrlRegs.PIEACK.all = 4;
}

/* EPWM4, once per PWM period: counts the phase, then the two PV boosts (EPWM1 A and B) and the
   battery converter (EPWM5 on the high side, EPWM7 and EPWM8 on the battery side). Each has an
   outer voltage loop, run once per half period, and an inner current loop, run every time. Also the
   fast bus voltage checks, and the DC voltage sums for task3. */
interrupt void control_isr(void)
{
    int err;
    unsigned int bus_high;
    err = 0;
    bus_high = 0;
    if (AdcRegs.ADCINTFLG.bit.ADCINT1 == 0) {
        AdcRegs.ADCSOCFRC1.all = 53423;
    }
    if (pv1_boost_on == 0) {
        EPwm1Regs.AQCSFRC.bit.CSFA = 1;
    } else {
        EPwm1Regs.AQCSFRC.bit.CSFA = 0;
    }
    if (pv2_boost_on == 0) {
        EPwm1Regs.AQCSFRC.bit.CSFB = 1;
    } else {
        EPwm1Regs.AQCSFRC.bit.CSFB = 0;
    }
    bus_v_ref_now = bus_v_ref;
    /* the phase: 0 to 383, set to 1 at each zero crossing, held at 0 when it is ahead */
    if (grid_sync == 0 && grid_phase == 0 && grid_present == 1) {
        grid_phase = 0;
    } else {
        grid_phase++;
        if (grid_sync == 1) {
            grid_phase = 1;
            grid_sync = 0;
        }
    }
    /* without a grid the period is fixed, and the sums are handed over here */
    if (grid_phase == PHASE_STEPS) {
        grid_phase = 0;
        if (grid_present == 0) {
            if (enable_60hz == 0) {
                pwm_period = PWM_PERIOD_50HZ;
            } else {
                pwm_period = PWM_PERIOD_60HZ;
            }
            EPwm1Regs.TBPRD = pwm_period;
            EPwm3Regs.TBPRD = pwm_period;
            EPwm4Regs.TBPRD = pwm_period;
            EPwm5Regs.TBPRD = pwm_period;
            pv1_i_sq_done = pv1_i_sq_sum;
            pv2_i_sq_done = pv2_i_sq_sum;
            dcdc_i_done = dcdc_i_sum;
            pv1_i_sq_sum = 0;
            pv2_i_sq_sum = 0;
            dcdc_i_sum = 0;
            leak_done = leak_sum;
            leak_sq_done = leak_sq_sum;
            leak_sum = 0;
            leak_sq_sum = 0;
            grid_v_sq_done = grid_v_sq_sum;
            grid_v_sq_sum = 0;
            eps_v_sq_done = eps_v_sq_sum;
            eps_v_sq_sum = 0;
            dci_done = dci_sum;
            dci_sum = 0;
            relay_v_sq_done = relay_v_sq_sum;
            relay_v_sq_sum = 0;
            inv_p_done = inv_p_sum;
            inv_p_sum = 0;
            grid_samples = sample_cnt;
            sample_cnt = 0;
            grid_v_peak_done = grid_v_peak_sum;
            grid_v_peak_sum = 0;
            peak_samples = peak_sample_cnt;
            peak_sample_cnt = 0;
            inv_i_sq_done = inv_i_sq_sum;
            inv_i_sq_sum = 0;
            os_post_isr(1, EV_NO_GRID);
        }
    }
    /* just after a zero crossing: the inverter bridge may start */
    if (grid_phase == 2 && bus_ramp_state == BUS_RAMP_DONE && inv_state == INV_OFF && trip_timer == 0) {
        if (((mppt_running == 1 && pv_ok == 1) || pv_ok == 0) && relay_v_rms > 1600 && output_relay_en == 1 && grid_connected == 1) {
            inv_state = INV_GRID;
            grid_v_derate_start = grid_v_rms;
        } else if (((mppt_running == 1 && pv_ok == 1) || pv_ok == 0) && inv_state != INV_EPS && grid_connected == 0 && dcdc_running == 1) {
            inv_state = INV_EPS;
        }
    }
    /* the phase of the current: turned by phase_offset, moved by phase_lead */
    inv_phase_plain = grid_phase + phase_offset;
    if (inv_phase_plain >= PHASE_STEPS) {
        inv_phase_plain -= PHASE_STEPS;
    }
    inv_phase = grid_phase + phase_offset * (i_sign + 1) + phase_lead * i_sign;
    if (inv_phase < 0) {
        inv_phase += PHASE_STEPS;
    }
    if (inv_phase >= PHASE_STEPS) {
        inv_phase -= PHASE_STEPS;
    }
    /* the bus reference comes down from the voltage at the start, 3.0 V every 100 half periods */
    if ((inv_phase == 0 || inv_phase == PHASE_HALF) && run_mode == RUN_ON) {
        if (grid_connected == 1) {
            if (pv1_boost_on == 1 || pv2_boost_on == 1) {
                if (bus_ramp_state == BUS_RAMP_OFF) {
                    bus_ramp_from = bus_v;
                    if (bus_ramp_from < bus_v_min_ref + 100) {
                        bus_ramp_from = bus_v_min_ref + 100;
                    }
                    if (bus_ramp_from > bus_v_limit) {
                        bus_ramp_from = bus_v_limit;
                    }
                    bus_ramp_state = BUS_RAMP_ON;
                }
                if (bus_v > bus_ramp_from) {
                    bus_ramp_state = BUS_RAMP_DONE;
                }
                if (bus_ramp_done < 3) {
                    if (pv_input_mode == PV_IN_SEPARATE && (pv1_boost_on != 1 || pv2_boost_on != 1)) {
                        bus_ramp_done = 3;
                        bus_ramp_state = BUS_RAMP_DONE;
                    }
                    if (bus_ramp_div == 0) {
                        if (bus_ramp_drop < 3000) {
                            bus_ramp_drop += 30;
                        } else {
                            bus_ramp_done = 3;
                            bus_ramp_state = BUS_RAMP_DONE;
                        }
                    }
                    if (bus_ramp_div < 100) {
                        bus_ramp_div++;
                    }
                    if (bus_ramp_div == 100) {
                        bus_ramp_div = 0;
                    }
                    if (bus_v_ref_now < bus_ramp_from - bus_ramp_drop) {
                        bus_v_ref_now = bus_ramp_from - bus_ramp_drop;
                    }
                    if (bus_v_ref_now > bus_v_ref + 100) {
                        bus_v_ref_now = bus_v_ref + 100;
                    }
                }
            } else {
                bus_ramp_done = 3;
                bus_ramp_state = BUS_RAMP_DONE;
            }
        } else {
            bus_ramp_done = 3;
            bus_ramp_state = BUS_RAMP_DONE;
        }
    }
    if (ctl_div16 < 15) {
        ctl_div16++;
    } else {
        ctl_div16 = 0;
        if (0) {
            /* match: a disabled statement; what it was is not known */
            mppt_state = MPPT_RESTART;
        }
    }
    if (inv_phase == 0 || inv_phase == PHASE_HALF) {
        /* the bus voltage error, or that of the PV input that feeds the bus directly */
        bus_v_err_last = bus_v_err;
        if (pv_direct == 1) {
            bus_v_err = bus_v_ref_now - pv1_v;
        } else if (pv_direct == 2) {
            bus_v_err = bus_v_ref_now - pv2_v;
        } else {
            bus_v_err = bus_v_ref_now - bus_v;
        }
        err = bus_v_ref_now - bus_v;
        if (err < -100 && err < bus_v_err) {
            bus_v_err = err;
        }
    }
    if (bus_v_err >= 1000) {
        bus_v_err = 1000;
    }
    if (bus_v_err <= -1000) {
        bus_v_err = 64536;
    }
    inv_phase_q = grid_phase + (i_sign + 1) * phase_offset + phase_lead * i_sign + PHASE_QUARTER;
    if (inv_phase_q < 0) {
        inv_phase_q += PHASE_STEPS;
    }
    if (inv_phase_q >= PHASE_STEPS) {
        inv_phase_q -= PHASE_STEPS;
    }
    if (inv_phase == 45 && output_relay_en == 1) {
        output_relay_on();
    }
    grid_phase_q = grid_phase + PHASE_QUARTER;
    if (grid_phase_q >= PHASE_STEPS) {
        grid_phase_q -= PHASE_STEPS;
    }
    /* the samples */
    while (AdcRegs.ADCINTFLG.bit.ADCINT1 == 0);
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
    pv1_v_smp = AdcResult.ADCRESULT0;
    pv2_v_smp = AdcResult.ADCRESULT1;
    pv1_i_smp2 = AdcResult.ADCRESULT2;
    pv2_i_smp2 = AdcResult.ADCRESULT3;
    bus_v_smp = AdcResult.ADCRESULT5;
    inv_i_smp2 = AdcResult.ADCRESULT7;
    hv_v_smp = AdcResult.ADCRESULT12;
    batt_v_smp = AdcResult.ADCRESULT14;
    dcdc_i_smp2 = AdcResult.ADCRESULT15;
    pv1_i_smp2 -= pv1_i_zero;
    if (pv1_i_smp2 < 0) {
        pv1_i_smp2 = 0;
    }
    pv2_i_smp2 -= pv2_i_zero;
    if (pv2_i_smp2 < 0) {
        pv2_i_smp2 = 0;
    }
    inv_i_smp2 -= inv_i_zero;
    batt_v_smp -= 2048;
    if (batt_v_smp < 0) {
        batt_v_smp = 0;
    }
    dcdc_i_smp2 -= dcdc_i_zero;
    pv1_i_avg = (pv1_i_smp2 + pv1_i_smp) >> 1;
    pv2_i_avg = (pv2_i_smp2 + pv2_i_smp) >> 1;
    dcdc_i_avg = (dcdc_i_smp2 + dcdc_i_smp) >> 1;
    pv1_v_adc = (unsigned long)pv1_v_smp * 1516 >> 10;
    pv2_v_adc = (unsigned long)pv2_v_smp * 1516 >> 10;
    hv_v_adc = (unsigned long)hv_v_smp * 1516 >> 10;
    if (0) {
        /* match: a disabled statement; what it was is not known */
        mppt_state = MPPT_RESTART;
    }
    batt_v_adc = (unsigned long)batt_v_smp * 3182 >> 10;
    pv1_i_adc = (long)pv1_i_avg * 827 >> 10;
    pv2_i_adc = (long)pv2_i_avg * 827 >> 10;
    dcdc_i_adc = (long)dcdc_i_avg * 980 >> 10;
    bus_v_adc = (unsigned long)bus_v_smp * 1516 >> 10;
    /* bus over-voltage; bus_high cuts the boosts and the discharge in this pass */
    if (bus_v_adc > 1000) {
        if (bus_v_adc > bus_v_limit + 100 && bus_ov_wait >= 5) {
            fault_set(FAULT_BUS_V);
            stop_trace |= STOP_BUS_OVER_V;
        }
        if ((bus_v_adc > bus_v_ref + 500 || bus_v_adc > bus_v_limit + 50) && bus_ov_wait >= 5) {
            bus_high = 1;
            if (batt_mode != BATT_IDLE && batt_mode <= BATT_FLOAT && charge_active == 1) {
                set_run_mode(RUN_WAIT);
                set_batt_mode(BATT_IDLE);
                stop_trace |= STOP_BUS_HIGH;
            }
        } else {
            bus_high = 0;
        }
    }
    /* a sagging bus: 35.0 V under the floor at once, 15.0 V for 48000 passes (2.5 s) */
    if (grid_connected == 1 && inv_state != INV_OFF) {
        if (((pv_stage_on == 1 && mppt_running == 1) || (pv_stage_on == 0 && dcdc_running == 1)) && (batt_cal_request == 0 || (batt_cal_request == 1 && dcdc_running == 1))) {
            if (bus_v_floor > bus_v_adc + 350) {
                mppt_state = MPPT_RESTART;
                dcdc_reset = 1;
            }
            if (bus_v_floor > bus_v + 150) {
                bus_low_cnt++;
                if (bus_low_cnt >= 48000) {
                    mppt_state = MPPT_RESTART;
                    dcdc_reset = 1;
                    bus_low_cnt = 0;
                }
            } else {
                bus_low_cnt = 0;
            }
        } else {
            bus_low_cnt = 0;
            if (0) {
                /* match: a disabled statement; what it was is not known */
                mppt_state = MPPT_RESTART;
            }
        }
    }
    /* battery above 60.00 V: converter reset; above 62.00 V: warning */
    if (batt_v_adc > 6000) {
        dcdc_reset = 1;
    }
    if (batt_v_adc > 6200) {
        warning_set(WARN_BATT_V);
    }
    /* PV1: voltage loop once per half period, then the current loop */
    if (pv_stage_on == 1 && mppt_running == 1) {
        if (pv1_boost_on == 1) {
            if (inv_phase == 0 || inv_phase == PHASE_HALF) {
                pv1_i_ref_last = pv1_i_ref;
                if (pv_bus_mode_now == PV_BUS_NORMAL) {
                    pv1_v_err_last = pv1_v_err;
                    if (0) {
                        /* match: a disabled statement; what it was is not known */
                        mppt_state = MPPT_RESTART;
                    }
                    pv1_v_err = pv1_v_ref - pv1_v;
                    pi_acc = ((long)pv1_i_ref << 12) + (long)pv1_v_err * (-1700) + (long)pv1_v_err_last * 1500 + pv1_i_ref_rem;
                    if (pi_acc >= 0) {
                        pv1_i_ref = pi_acc >> 12;
                        pv1_i_ref_rem = pi_acc & 4095;
                    } else {
                        pi_acc = -pi_acc;
                        pv1_i_ref = pi_acc >> 12;
                        pv1_i_ref_rem = pi_acc & 4095;
                        pv1_i_ref = -pv1_i_ref;
                        pv1_i_ref_rem = -pv1_i_ref_rem;
                    }
                } else if (pv_bus_mode_now == PV_BUS_RAMP_ONE) {
                    if (inv_p_now < power_limit && pv1_i < pv_i_max) {
                        if (pv1_i_ref < pv1_i_max) {
                            pv1_i_ref += 2;
                        }
                    } else if ((inv_p_now > 200 + power_limit || pv1_i > pv_i_max + 20) && pv1_i_ref > -100) {
                        pv1_i_ref -= 2;
                    }
                } else if (pv_bus_mode_now == PV_BUS_RAMP_BOTH) {
                    if (inv_p_now < power_limit && pv1_i < pv_i_max) {
                        if (pv1_i_ref < pv1_i_max) {
                            pv1_i_ref++;
                        }
                    } else if ((inv_p_now > 200 + power_limit || pv1_i > pv_i_max + 20) && pv1_i_ref > -100) {
                        pv1_i_ref--;
                    }
                } else {
                    pv1_i_ref = 0;
                }
                if (pv1_i_ref >= pv1_i_cap) {
                    pv1_i_ref = pv1_i_cap;
                } else if (pv1_i_ref <= -100) {
                    pv1_i_ref = 65436;
                }
                if (pv1_i_ref > pv1_i_ref_last + 300) {
                    pv1_i_ref = pv1_i_ref_last + 300;
                } else if (pv1_i_ref < pv1_i_ref_last - 300) {
                    pv1_i_ref = pv1_i_ref_last - 300;
                }
                if (pv_input_mode == PV_IN_PARALLEL && pv_bus_mode_now < 10) {
                    pv1_i_ref_use = pv1_i_ref >> 1;
                    if (pv_lead_input == 2) {
                        pv1_idle_cnt = 0;
                        pv1_i_ref_use = pv2_i_ref >> 1;
                        pv1_i_ref_use += pv1_share_trim;
                    }
                } else {
                    pv1_i_ref_use = pv1_i_ref;
                }
            }
            if (pv1_i_ref_use < 0) {
                pv1_i_ref_use = 0;
            }
            pv1_i_err_last = pv1_i_err;
            pv1_i_err = pv1_i_ref_use - pv1_i_avg;
            pv1_duty_last = pv1_duty_out;
            pi_acc = ((long)pv1_duty_out << 12) + (long)pv1_i_err * boost_kp - (long)pv1_i_err_last * boost_ki + (long)pv1_duty_rem;
            if (pi_acc >= 0) {
                pv1_duty_out = pi_acc >> 12;
                pv1_duty_rem = pi_acc & 4095;
            } else {
                pi_acc = -pi_acc;
                pv1_duty_out = pi_acc >> 12;
                pv1_duty_rem = pi_acc & 4095;
                pv1_duty_out = -pv1_duty_out;
                pv1_duty_rem = -pv1_duty_rem;
            }
            if (pv1_duty_out > pv1_duty_last + 30) {
                pv1_duty_out = pv1_duty_last + 30;
            } else if (pv1_duty_out < pv1_duty_last - 30) {
                pv1_duty_out = pv1_duty_last - 30;
            }
            if (pv1_duty_out >= pwm_period - 200) {
                pv1_duty_out = pwm_period - 200;
            } else if (pv1_duty_out <= 0) {
                pv1_duty_out = 0;
            }
            if (pv1_duty_out == 0 && (unsigned long)fabs((float)(int)(bus_v_ref_now - pv1_v)) < 100 && pv_bus_mode_now == PV_BUS_NORMAL) {
                if (pv1_idle_cnt < 1200) {
                    pv1_idle_cnt++;
                }
                if (pv1_idle_cnt >= 1200) {
                    pv1_boost_idle = 1;
                }
            } else {
                pv1_idle_cnt = 0;
            }
            pv1_duty = pv1_duty_out;
            if (pv_bus_mode_now > 10 && pv_bus_mode_now < 30 && pv1_i_ref == 0) {
                pv1_duty = 0;
            }
        } else {
            pv1_idle_cnt = 0;
        }
    } else {
        pv1_idle_cnt = 0;
    }
    if (pv1_boost_on == 0) {
        pv1_boost_off();
    } else if (pv1_boost_on == 1) {
        if (bus_high == 1) {
            pv1_duty_out = 0;
            pv1_duty = 0;
        }
        EPwm1Regs.CMPA.half.CMPA = pwm_period - pv1_duty;
    }
    if (pv_stage_on == 1 && mppt_running == 1) {
        if (pv2_boost_on == 1) {
            if (inv_phase == 0 || inv_phase == PHASE_HALF) {
                pv2_i_ref_last = pv2_i_ref;
                if (pv_bus_mode_now == PV_BUS_NORMAL) {
                    pv2_v_err_last = pv2_v_err;
                    if (0) {
                        /* match: a disabled statement; what it was is not known */
                        mppt_state = MPPT_RESTART;
                    }
                    pv2_v_err = pv2_v_ref - pv2_v;
                    pi_acc = ((long)pv2_i_ref << 12) + (long)pv2_v_err * (-1700) + (long)pv2_v_err_last * 1500 + pv2_i_ref_rem;
                    if (pi_acc >= 0) {
                        pv2_i_ref = pi_acc >> 12;
                        pv2_i_ref_rem = pi_acc & 4095;
                    } else {
                        pi_acc = -pi_acc;
                        pv2_i_ref = pi_acc >> 12;
                        pv2_i_ref_rem = pi_acc & 4095;
                        pv2_i_ref = -pv2_i_ref;
                        pv2_i_ref_rem = -pv2_i_ref_rem;
                    }
                } else if (pv_bus_mode_now == PV_BUS_RAMP_TWO) {
                    if (inv_p_now < power_limit && pv2_i < pv_i_max) {
                        if (pv2_i_ref < pv2_i_max) {
                            pv2_i_ref += 2;
                        }
                    } else if ((inv_p_now > 200 + power_limit || pv2_i > pv_i_max + 20) && pv2_i_ref > -100) {
                        pv2_i_ref -= 2;
                    }
                } else if (pv_bus_mode_now == PV_BUS_RAMP_BOTH) {
                    if (pv2_i < pv1_i) {
                        if (pv2_i_ref < pv2_i_max) {
                            pv2_i_ref++;
                        }
                    } else if (pv2_i > pv1_i && pv2_i_ref > -100) {
                        pv2_i_ref--;
                    }
                } else {
                    pv2_i_ref = 0;
                }
                if (pv2_i_ref >= pv2_i_cap) {
                    pv2_i_ref = pv2_i_cap;
                } else if (pv2_i_ref <= -100) {
                    pv2_i_ref = 65436;
                }
                if (pv2_i_ref > pv2_i_ref_last + 300) {
                    pv2_i_ref = pv2_i_ref_last + 300;
                } else if (pv2_i_ref < pv2_i_ref_last - 300) {
                    pv2_i_ref = pv2_i_ref_last - 300;
                }
                if (pv_input_mode == PV_IN_PARALLEL && pv_bus_mode_now < 10) {
                    pv2_i_ref_use = pv2_i_ref >> 1;
                    if (pv_lead_input == 1) {
                        pv2_idle_cnt = 0;
                        pv2_i_ref_use = pv1_i_ref >> 1;
                        pv2_i_ref_use += pv2_share_trim;
                    }
                } else {
                    pv2_i_ref_use = pv2_i_ref;
                }
            }
            if (pv2_i_ref_use < 0) {
                pv2_i_ref_use = 0;
            }
            pv2_i_err_last = pv2_i_err;
            pv2_i_err = pv2_i_ref_use - pv2_i_avg;
            pv2_duty_last = pv2_duty_out;
            pi_acc = ((long)pv2_duty_out << 12) + (long)pv2_i_err * boost_kp - (long)pv2_i_err_last * boost_ki + (long)pv2_duty_rem;
            if (pi_acc >= 0) {
                pv2_duty_out = pi_acc >> 12;
                pv2_duty_rem = pi_acc & 4095;
            } else {
                pi_acc = -pi_acc;
                pv2_duty_out = pi_acc >> 12;
                pv2_duty_rem = pi_acc & 4095;
                pv2_duty_out = -pv2_duty_out;
                pv2_duty_rem = -pv2_duty_rem;
            }
            if (pv2_duty_out > pv2_duty_last + 30) {
                pv2_duty_out = pv2_duty_last + 30;
            } else if (pv2_duty_out < pv2_duty_last - 30) {
                pv2_duty_out = pv2_duty_last - 30;
            }
            if (pv2_duty_out >= pwm_period - 200) {
                pv2_duty_out = pwm_period - 200;
            } else if (pv2_duty_out <= 0) {
                pv2_duty_out = 0;
            }
            if (pv2_duty_out == 0 && (unsigned long)fabs((float)(int)(bus_v_ref_now - pv2_v)) < 100 && pv_bus_mode_now == PV_BUS_NORMAL) {
                if (pv2_idle_cnt < 1200) {
                    pv2_idle_cnt++;
                }
                if (pv2_idle_cnt >= 1200) {
                    pv2_boost_idle = 1;
                }
            } else {
                pv2_idle_cnt = 0;
            }
            pv2_duty = pv2_duty_out;
            if (pv_bus_mode_now > 10 && pv_bus_mode_now < 30 && pv2_i_ref == 0) {
                pv2_duty = 0;
            }
        } else {
            pv2_idle_cnt = 0;
        }
    } else {
        pv2_idle_cnt = 0;
    }
    if (pv2_boost_on == 0) {
        pv2_boost_off();
    } else if (pv2_boost_on == 1) {
        if (bus_high == 1) {
            pv2_duty_out = 0;
            pv2_duty = 0;
        }
        EPwm1Regs.CMPB = pwm_period - pv2_duty;
    }
    /* the battery converter, charge: first the battery side duty rises, then the loops run */
    if (dcdc_mode == DCDC_CHARGE && dcdc_reset == 0 && bus_v_adc > bus_v_floor - 400 && trip_timer == 0 && ups.active != 1) {
        discharge_ramp_div = 0;
        discharge_ctrl_clear();
        if (charge_ramp_div < 300) {
            charge_ramp_div += 1;
        } else {
            charge_lv_duty++;
            charge_ramp_div = 0;
        }
        if (charge_lv_duty > LV_DUTY_FULL) {
            charge_lv_duty = LV_DUTY_FULL;
        }
        if (charge_lv_duty == LV_DUTY_FULL && (dcdc_running == 1 || bus_v_adc > bus_v_floor - 50)) {
            batt_state_arm = 0;
            batt_low_v_raise = 0;
            dcdc_running = 1;
            if (inv_phase == 0 || inv_phase == PHASE_HALF) {
                if (grid_connected == 0) {
                    /* off grid the bus voltage limits the charge current; on grid -10000 leaves it free */
                    if (charge_bus_i == -10000) {
                        charge_bus_i = 0;
                    }
                    charge_bus_i_last = charge_bus_i;
                    charge_bus_err_last = charge_bus_err;
                    charge_bus_err = -bus_v_err;
                    pi_acc = ((long)charge_bus_i << 12) + (long)charge_bus_err * (-1700) + (long)charge_bus_err_last * 1500 + charge_bus_i_rem;
                    if (pi_acc >= 0) {
                        charge_bus_i = pi_acc >> 12;
                        charge_bus_i_rem = pi_acc & 4095;
                    } else {
                        pi_acc = -pi_acc;
                        charge_bus_i = pi_acc >> 12;
                        charge_bus_i_rem = pi_acc & 4095;
                        charge_bus_i = -charge_bus_i;
                        charge_bus_i_rem = -charge_bus_i_rem;
                    }
                    if (charge_bus_i < charge_i_ref) {
                        charge_bus_i = charge_i_ref;
                    } else if (charge_bus_i > 50) {
                        charge_bus_i = 50;
                    }
                    if (charge_bus_i > charge_bus_i_last + 200) {
                        charge_bus_i = charge_bus_i_last + 200;
                    } else if (charge_bus_i < charge_bus_i_last - 200) {
                        charge_bus_i = charge_bus_i_last - 200;
                    }
                } else {
                    charge_bus_i = 55536;
                    if (inv_state == INV_OFF) {
                        charge_bus_i = 0;
                        charge_i_ref = 0;
                    }
                }
                /* the battery voltage loop; the weaker of the two currents counts */
                charge_batt_i_last = charge_batt_i;
                charge_v_err_last = charge_v_err;
                if (battery_type == BATT_TYPE_LEAD) {
                    if (batt_mode <= BATT_CHARGE_END) {
                        charge_v_err = batt_v - batt_high_v_limit;
                    } else {
                        charge_v_err = batt_v - batt_high_v_96pct;
                    }
                } else {
                    charge_v_err = batt_v - batt_v_target;
                }
                pi_acc = ((long)charge_batt_i << 12) + (long)charge_v_err * 500 - (long)charge_v_err_last * 400 + (long)charge_batt_i_rem;
                if (pi_acc >= 0) {
                    charge_batt_i = pi_acc >> 12;
                    charge_batt_i_rem = pi_acc & 4095;
                } else {
                    pi_acc = -pi_acc;
                    charge_batt_i = pi_acc >> 12;
                    charge_batt_i_rem = pi_acc & 4095;
                    charge_batt_i = -charge_batt_i;
                    charge_batt_i_rem = -charge_batt_i_rem;
                }
                if (charge_batt_i < charge_i_ref) {
                    charge_batt_i = charge_i_ref;
                } else if (charge_batt_i > 50) {
                    charge_batt_i = 50;
                }
                if (charge_batt_i > charge_batt_i_last + 200) {
                    charge_batt_i = charge_batt_i_last + 200;
                } else if (charge_batt_i < charge_batt_i_last - 200) {
                    charge_batt_i = charge_batt_i_last - 200;
                }
                if (charge_batt_i > charge_bus_i) {
                    charge_i_use = charge_batt_i;
                } else {
                    charge_i_use = charge_bus_i;
                }
            }
            charge_i_err_last = charge_i_err;
            charge_i_err = dcdc_i_avg - charge_i_use;
            charge_duty_last = charge_duty_out;
            pi_acc = ((long)charge_duty_out << 12) + (long)charge_i_err * 200 - (long)charge_i_err_last * 150 + (long)charge_duty_rem;
            if (pi_acc >= 0) {
                charge_duty_out = pi_acc >> 12;
                charge_duty_rem = pi_acc & 4095;
            } else {
                pi_acc = -pi_acc;
                charge_duty_out = pi_acc >> 12;
                charge_duty_rem = pi_acc & 4095;
                charge_duty_out = -charge_duty_out;
                charge_duty_rem = -charge_duty_rem;
            }
            if (charge_duty_out > charge_duty_last + 300) {
                charge_duty_out = charge_duty_last + 300;
            } else if (charge_duty_out < charge_duty_last - 300) {
                charge_duty_out = charge_duty_last - 300;
            }
            if (charge_duty_out >= pwm_period - 200) {
                charge_duty_out = pwm_period - 200;
            } else if (charge_duty_out <= 0) {
                charge_duty_out = 0;
            }
            charge_duty = charge_duty_out;
        } else {
            charge_duty = 0;
            charge_i_ref = 0;
        }
        EPwm5Regs.AQCSFRC.bit.CSFA = 0;
        EPwm5Regs.AQCSFRC.bit.CSFB = 1;
        EPwm7Regs.AQCSFRC.bit.CSFA = 0;
        EPwm7Regs.AQCSFRC.bit.CSFB = 0;
        EPwm8Regs.AQCSFRC.bit.CSFA = 1;
        EPwm8Regs.AQCSFRC.bit.CSFB = 1;
        EPwm7Regs.CMPA.half.CMPA = LV_PWM_PERIOD - charge_lv_duty;
        EPwm7Regs.CMPB = charge_lv_duty;
        EPwm5Regs.CMPA.half.CMPA = pwm_period - charge_duty;
        EPwm8Regs.CMPA.half.CMPA = LV_PWM_PERIOD;
        EPwm8Regs.CMPB = 0;
        EPwm5Regs.CMPB = pwm_period;
    } else if ((dcdc_mode == DCDC_DISCHARGE && dcdc_reset == 0 && trip_timer == 0) || ups.active == 1 || (hv_v <= 2400 && dcdc_reset == 0 && trip_timer == 0 && ups.active == 0 && ups.enable == 1)) {
        charge_ramp_div = 0;
        charge_ctrl_clear();
        /* discharge, also in a change-over and to keep the high side up when ups.enable is 1; off grid
           the high side is first charged from the bus (GPIO41 toggles meanwhile) */
        if (grid_connected == 0 && dcdc_reset == 0 && bus_v_adc > 2900 && trip_timer == 0 && hv_v_adc < 2800 && hv_precharge_done == 0) {
            discharge_ctrl_clear();
            /* match: only this arm can run, because of the test above */
            if (hv_v_adc < 2800) {
                hv_precharge_down_div = 0;
                hv_precharge_up_div++;
                if (hv_precharge_up_div != 0) {
                    hv_precharge_up_div = 0;
                    hv_precharge_duty += 50;
                    GpioDataRegs.GPBTOGGLE.bit.GPIO41 = 1;
                }
            } else if (hv_v_adc > 2900) {
                hv_precharge_up_div = 0;
                hv_precharge_down_div++;
                if (hv_precharge_down_div != 0) {
                    hv_precharge_down_div = 0;
                    if (hv_precharge_duty >= 10) {
                        hv_precharge_duty -= 10;
                    }
                }
                hv_precharge_done = 1;
                GpioDataRegs.GPBCLEAR.bit.GPIO41 = 1;
            } else {
                hv_precharge_down_div = 0;
                hv_precharge_up_div = 0;
                hv_precharge_done = 1;
                GpioDataRegs.GPBCLEAR.bit.GPIO41 = 1;
            }
            if (hv_precharge_duty >= pwm_period - 200) {
                hv_precharge_duty = pwm_period - 200;
            } else if (hv_precharge_duty <= 0) {
                hv_precharge_duty = 0;
            }
            EPwm5Regs.AQCSFRC.bit.CSFA = 0;
            EPwm5Regs.AQCSFRC.bit.CSFB = 1;
            EPwm7Regs.AQCSFRC.bit.CSFA = 1;
            EPwm7Regs.AQCSFRC.bit.CSFB = 1;
            EPwm8Regs.AQCSFRC.bit.CSFA = 1;
            EPwm8Regs.AQCSFRC.bit.CSFB = 1;
            EPwm7Regs.CMPA.half.CMPA = LV_PWM_PERIOD;
            EPwm7Regs.CMPB = 0;
            EPwm5Regs.CMPA.half.CMPA = pwm_period - hv_precharge_duty;
            EPwm8Regs.CMPA.half.CMPA = LV_PWM_PERIOD;
            EPwm8Regs.CMPB = 0;
            EPwm5Regs.CMPB = pwm_period;
        } else {
            hv_precharge_duty = 0;
            hv_precharge_done = 1;
            GpioDataRegs.GPBCLEAR.bit.GPIO41 = 1;
            if (hv_v_adc >= 2500 && grid_connected == 0) {
                discharge_ramp_div = 100;
                if (discharge_lv_duty < LV_DUTY_FULL) {
                    discharge_lv_duty += 10;
                } else {
                    discharge_lv_duty = LV_DUTY_FULL;
                }
            } else if (discharge_ramp_div < 100) {
                discharge_ramp_div += 1;
            } else {
                discharge_lv_duty++;
                discharge_ramp_div = 0;
            }
            if (hv_v_adc < 1500 && discharge_lv_duty < LV_DUTY_FULL && ups.active != 1 && discharge_lv_duty > 30) {
                discharge_lv_duty = 30;
            }
            if (discharge_lv_duty > LV_DUTY_FULL) {
                discharge_lv_duty = LV_DUTY_FULL;
                var_A726 = 1;
            }
            if (discharge_lv_duty == LV_DUTY_FULL && (hv_v < bus_v + 120 || ups.active == 1)) {
                if (hv_v < bus_v + 120) {
                    ups.active = 0;
                }
                if (bus_v_adc > bus_v_floor - 50) {
                    dcdc_running = 1;
                }
                batt_full = 0;
                if (discharge_v_div < 15) {
                    discharge_v_div++;
                } else {
                    discharge_v_div = 0;
                }
                if (run_mode == RUN_ON && grid_connected == 1 && ups.active != 1) {
                    discharge_i_use = discharge_i_ref;
                    if (inv_state == INV_OFF) {
                        discharge_i_use = 0;
                        discharge_i_ref = 0;
                    }
                } else if (discharge_v_div == 1 || ups.active == 1) {
                    discharge_bus_err_last = discharge_bus_err;
                    discharge_bus_err = bus_v_ref - bus_v_adc;
                    discharge_bus_i_last = discharge_bus_i;
                    pi_acc = ((long)discharge_bus_i << 12) + (long)discharge_bus_err * 8000 - (long)discharge_bus_err_last * 6000 + (long)discharge_bus_i_rem;
                    if (pi_acc >= 0) {
                        discharge_bus_i = pi_acc >> 12;
                        discharge_bus_i_rem = pi_acc & 4095;
                    } else {
                        pi_acc = -pi_acc;
                        discharge_bus_i = pi_acc >> 12;
                        discharge_bus_i_rem = pi_acc & 4095;
                        discharge_bus_i = -discharge_bus_i;
                        discharge_bus_i_rem = -discharge_bus_i_rem;
                    }
                    if (discharge_bus_i >= discharge_i_ref) {
                        discharge_bus_i = discharge_i_ref;
                    } else if (discharge_bus_i <= -50) {
                        discharge_bus_i = 65486;
                    }
                    discharge_i_use = discharge_bus_i;
                }
                discharge_i_err_last = discharge_i_err;
                discharge_i_err = discharge_i_use - dcdc_i_avg;
                discharge_duty_last = discharge_duty_out;
                pi_acc = ((long)discharge_duty_out << 12) + (long)discharge_i_err * 700 - (long)discharge_i_err_last * 500 + (long)discharge_duty_rem;
                if (pi_acc >= 0) {
                    discharge_duty_out = pi_acc >> 12;
                    discharge_duty_rem = pi_acc & 4095;
                } else {
                    pi_acc = -pi_acc;
                    discharge_duty_out = pi_acc >> 12;
                    discharge_duty_rem = pi_acc & 4095;
                    discharge_duty_out = -discharge_duty_out;
                    discharge_duty_rem = -discharge_duty_rem;
                }
                if (discharge_duty_out >= pwm_period - 200) {
                    discharge_duty_out = pwm_period - 200;
                } else if (discharge_duty_out <= 0) {
                    discharge_duty_out = 0;
                }
                discharge_duty = discharge_duty_out;
            } else {
                discharge_duty = 0;
                discharge_i_ref = 0;
            }
            EPwm5Regs.AQCSFRC.bit.CSFA = 1;
            EPwm5Regs.AQCSFRC.bit.CSFB = 0;
            EPwm8Regs.AQCSFRC.bit.CSFA = 0;
            EPwm8Regs.AQCSFRC.bit.CSFB = 0;
            EPwm7Regs.AQCSFRC.bit.CSFA = 1;
            EPwm7Regs.AQCSFRC.bit.CSFB = 1;
            EPwm7Regs.CMPA.half.CMPA = LV_PWM_PERIOD;
            EPwm7Regs.CMPB = 0;
            EPwm5Regs.CMPA.half.CMPA = pwm_period;
            EPwm8Regs.CMPA.half.CMPA = LV_PWM_PERIOD - discharge_lv_duty;
            EPwm8Regs.CMPB = discharge_lv_duty;
            if (bus_high == 1) {
                discharge_duty_out = 0;
                discharge_duty = 0;
            }
            EPwm5Regs.CMPB = pwm_period - discharge_duty;
        }
    } else {
        dcdc_running = 0;
        discharge_v_div = 0;
        if (dcdc_reset == 1) {
            dcdc_reset = 0;
            if (dcdc_mode != DCDC_OFF && mppt_running == 0) {
                inv_ctrl_clear();
            }
        }
        discharge_ramp_div = 0;
        charge_ramp_div = 0;
        discharge_ctrl_clear();
        charge_ctrl_clear();
        EPwm5Regs.AQCSFRC.bit.CSFA = 1;
        EPwm5Regs.AQCSFRC.bit.CSFB = 1;
        EPwm7Regs.AQCSFRC.bit.CSFA = 1;
        EPwm7Regs.AQCSFRC.bit.CSFB = 1;
        EPwm8Regs.AQCSFRC.bit.CSFA = 1;
        EPwm8Regs.AQCSFRC.bit.CSFB = 1;
        EPwm7Regs.CMPA.half.CMPA = LV_PWM_PERIOD;
        EPwm7Regs.CMPB = 0;
        EPwm5Regs.CMPA.half.CMPA = pwm_period;
        EPwm8Regs.CMPA.half.CMPA = LV_PWM_PERIOD;
        EPwm8Regs.CMPB = 0;
        EPwm5Regs.CMPB = pwm_period;
    }
    /* the DC sums, for task3 at the quarter and three quarters of the period */
    pv1_v_sum += (long)pv1_v_adc;
    pv2_v_sum += (long)pv2_v_adc;
    bus_v_sum += (long)bus_v_adc;
    hv_v_sum += (long)hv_v_adc;
    batt_v_sum += (long)batt_v_adc;
    dc_sample_cnt++;
    if (inv_phase == PHASE_QUARTER || inv_phase == PHASE_3QUARTER) {
        pv1_v_done = pv1_v_sum;
        pv2_v_done = pv2_v_sum;
        bus_v_done = bus_v_sum;
        hv_v_done = hv_v_sum;
        batt_v_done = batt_v_sum;
        dc_samples = dc_sample_cnt;
        pv1_v_sum = 0;
        pv2_v_sum = 0;
        bus_v_sum = 0;
        hv_v_sum = 0;
        batt_v_sum = 0;
        dc_sample_cnt = 0;
        os_post_isr(3, EV_DC_SUMS);
    }
    if (iso_sample_cnt < 1152) {
        iso_sample_cnt++;
        iso_sum += (long)iso_sample;
    } else if (iso_sample_cnt == 1152) {
        iso_samples = iso_sample_cnt;
        iso_sample_cnt = 0;
        iso_done = iso_sum;
        iso_sum = 0;
    }
    EPwm4Regs.ETCLR.bit.INT = 1;
    PieCtrlRegs.PIEACK.all = 4;
}


