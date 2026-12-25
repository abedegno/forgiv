// cflags: -Ooff
/* converter_isr.c: The converters' interrupt code, run from RAM. grid_period_isr and ecap2_isr time the zero
   crossings; epwm3_isr runs the inverter bridge (384 steps a grid period), control_isr the two PV
   boosts and the battery converter. All loops are integer arithmetic with 12 or 14 fraction bits,
   and the remainder is carried to the next step. */
#include "globals.h"

extern void warning_set(unsigned int bits);
extern void warning_clear(unsigned int bits);

// ebss-begin
unsigned int var_AF89;
int i_sign = 1;
unsigned int var_AF8F;
unsigned int var_AF8D;
unsigned int var_AF8E;
int var_AF8B = 0;
unsigned int leak_adc = 0;
unsigned int var_AF82 = 0;
unsigned int var_AF83 = 0;
unsigned int var_AF80 = 0;
unsigned int var_AF81 = 0;
unsigned int var_AF8C = 0;
unsigned int var_AF87 = 0;
unsigned int bus_v_ref_now = 0;
unsigned int var_AF85 = 0;
unsigned int var_AF86 = 0;
int var_AFC0 = 0;
int var_AFC1 = 0;
unsigned int var_AFBE = 0;
int var_AFBF = 0;
int pv2_i_adc = 0;
unsigned int var_AFC4 = 0;
int pv1_i_adc = 0;
unsigned int var_AFC2 = 0;
int var_AFB9 = 0;
int pv1_i_avg = 0;
int var_AFB8 = 0;
int dci_adc = 0;
int var_AFB6 = 0;
unsigned int var_AFC3 = 0;
unsigned int var_AFBC = 0;
int var_AFBD = 0;
int var_AFBA = 0;
int var_AFBB = 0;
unsigned int bus_v_adc = 0;
int pv2_i_avg = 0;
int dcdc_i_avg = 0;
unsigned int iso_sample = 0;
int inv_i_avg = 0;
unsigned int var_AFD9 = 0;
unsigned int var_AFD7 = 0;
unsigned int var_AFD8 = 0;
unsigned int pv1_v_adc = 0;
int relay_v_adc = 0;
unsigned int hv_v_adc = 0;
int eps_v_adc = 0;
unsigned int batt_v_adc = 0;
unsigned int pv2_v_adc = 0;
unsigned int var_AFD6 = 0;
int inv_i_adc;
int var_AFCF = 0;
int grid_v_adc = 0;
unsigned int var_AF9D = 0;
int grid_phase = 0;
unsigned int var_AF9C = 0;
int inv_phase = 0;
unsigned int var_AF9A = 0;
unsigned int var_AFA2 = 0;
unsigned int var_AFA0 = 0;
unsigned int var_AFA1 = 0;
unsigned int var_AF9E = 0;
int inv_cmp_pos = 0;
int inv_cmp_neg = 0;
unsigned int var_AF93 = 0;
unsigned int var_AF90;
unsigned int var_AF91;
unsigned int var_AF9F = 0;
int grid_phase_q = 96;
int inv_phase_q = 0;
unsigned int var_AF95 = 0;
unsigned int var_AF96 = 0;
unsigned int var_AFB0 = 0;
unsigned int var_AFAE = 0;
unsigned int var_AFAF = 0;
unsigned int var_AFAC = 0;
unsigned int var_AFAD = 0;
int dcdc_i_adc = 0;
int var_AFB3 = 0;
int dci_trim = 0;
int var_AFB1 = 0;
unsigned int var_AFA7 = 0;
unsigned int var_AFA5 = 0;
unsigned int var_AFA6 = 0;
unsigned int var_AFA3 = 0;
unsigned int var_AFA4 = 0;
int var_AFB2 = 0;
unsigned int var_AFAA = 0;
unsigned int var_AFAB = 0;
unsigned int var_AFA8 = 0;
unsigned int var_AFA9 = 0;
long var_AFF6 = 0;
long var_AFE2 = 0;
long var_AFDE = 0;
long var_AFE0 = 0;
long var_AFDA = 0;
long var_AFDC = 0;
long var_AFF8 = 0;
long var_AFE8;
long var_AFEA;
long var_AFE4;
long var_AFE6 = 0;
long var_B012 = 0;
long var_B014 = 0;
long var_B00E = 0;
long var_B010 = 0;
long var_B020 = 0;
long var_B01C = 0;
long var_B01E = 0;
long var_B018 = 0;
long var_B004 = 0;
long var_B000 = 0;
long var_B002 = 0;
long var_AFFC = 0;
long var_AFFE = 0;
long var_B01A = 0;
unsigned long var_B00A = 0;
long var_B00C = 0;
long var_B006 = 0;
long var_B008 = 0;
unsigned long var_AFFA = 0;
long var_B016 = 0;
long var_AFEE = 0;
long var_AFEC = 0;
unsigned long var_AFF2 = 0;
unsigned long var_AFF0 = 0;
long pi_acc = 0;
unsigned long long var_B026 = 0;
unsigned long long var_B022 = 0;
// ebss-end

/* change-over to off-grid running when the grid voltage dips */
void ups_transfer(void)
{
    long long s4;
    s4 = 0;
    ups.v = grid_v_adc;
    ups_v_detect(&ups);
    var_A735 = ups.enable;
    if (grid_connected == 0 && run_mode == 1 && connect_step == 0) {
        var_AFA9++;
        if (var_AFA9 > 20) {
            var_AFA9 = 0;
            if ((pv_ok == 1 || batt_ok == 1) && bus_v_adc < bus_v_floor - 200) {
                if (batt_mode != 5) {
                    ups_force = 1;
                    set_batt_mode(5);
                }
            } else if (bus_ramp_state == 2 && discharge_bus_i <= -50 && pv_stage_on == 1 && batt_full == 0 && bus_v > bus_v_ref + 200 && hv_v_adc > 2800 && batt_ok == 1 && (batt_mode == 0 || batt_mode > 4)) {
                set_batt_mode(1);
            }
        }
    } else {
        var_AFA9 = 0;
    }
    if (ups.enable == 1 || ups_force == 1) {
        if ((ups.state == 1 && var_AF8E == 2 && inv_state != 2 && ups.active == 0 && hv_v > 2000) || (ups_force == 1 && ups.active == 0)) {
            if (ups_force == 1) {
                ups_force = 0;
                var_A733 = 1;
            }
            GpioDataRegs.GPBSET.bit.GPIO56 = 1;
            var_A732++;
            ups.active = 1;
            ups_run_time = 0;
            var_A728 = 0;
            var_A726 = 0;
            inv_i_active = 0;
            inv_i_max = 1800;
            phase_lead = 0;
            bus_ramp_state = 2;
            bus_ramp_drop = 0;
            var_A6F3 = 0;
            bus_ramp_done = 3;
            eps_v_err = 0;
            eps_v_err_last = 0;
            eps_i_ref = 0;
            eps_i_ref_rem = 0;
            eps_i_ref_last = 0;
            inv_i_err = 0;
            inv_i_err_last = 0;
            var_A6B9 = 0;
            inv_i_out = 0;
            inv_i_out_last = 0;
            var_A868 = 0;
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
            if (dcdc_mode != 2 || batt_mode != 5) {
                discharge_ctrl_clear();
                charge_ctrl_clear();
                EPwm5Regs.AQCSFRC.bit.CSFA = 1;
                EPwm5Regs.AQCSFRC.bit.CSFB = 1;
                EPwm7Regs.AQCSFRC.bit.CSFA = 1;
                EPwm7Regs.AQCSFRC.bit.CSFB = 1;
                EPwm8Regs.AQCSFRC.bit.CSFA = 1;
                EPwm8Regs.AQCSFRC.bit.CSFB = 1;
                EPwm7Regs.CMPA.half.CMPA = 1666;
                EPwm7Regs.CMPB = 0;
                EPwm5Regs.CMPA.half.CMPA = pwm_period;
                EPwm8Regs.CMPA.half.CMPA = 1666;
                EPwm8Regs.CMPB = 0;
                EPwm5Regs.CMPB = pwm_period;
            }
            if (batt_mode != 5) {
                dcdc_start_discharge();
                batt_mode = 5;
            }
            grid_connected = 0;
            if (var_A733 == 0) {
                eps_relay_a_set(1);
                eps_relay_b_set(1);
                output_relay_en = 0;
                relay_drive_set(0);
                output_permitted = 0;
                relay_pulse_cnt = 0;
            }
            run_mode = 1;
            connect_step = 0;
            power_limit = rated_power;
            charge_i_ref = 0;
            discharge_i_ref = 0;
            inv_state = 2;
            mppt_state = 0;
            dcdc_reset = 0;
            var_A734 = 0;
            trip_timer = 0;
            connect_countdown = 0;
        }
        var_AF8E = ups.state;
    }
}

/* three empty loops */
void short_delay(void)
{
    unsigned int s1 = 0;
    for (s1 = 0; s1 < 3; s1++) {
    }
}

/* ECAP1: grid period, PWM period and active frequency shift */
interrupt void grid_period_isr(void)
{
    unsigned long period;
    long now;
    now = ECap1Regs.CAP1;
    if (ECap1Regs.ECFLG.bit.CTROVF == 1) {
        ECap1Regs.ECCLR.bit.CTROVF;
        if (var_AFAA == 0) {
            var_AFAA++;
        }
    }
    period = now - var_B006;
    var_AFAA = 0;
    var_B006 = now;
    if (period >= 1285714) {
        if (grid_period_ok_cnt >= 10) {
            grid_present = 1;
            var_A86C = var_AFFC;
            var_A8D4 = var_B026;
            var_AFFC = 0;
            var_B026 = 0;
            var_A852 = var_B010;
            var_A84E = var_B020;
            var_A850 = var_B01E;
            var_B010 = 0;
            var_B020 = 0;
            var_B01E = 0;
            var_B004 = 0;
            var_A856 = var_B00E;
            var_B00E = 0;
            var_A8D8 = var_B022;
            var_B022 = 0;
            var_AF82 = 1;
            var_A85C = var_B008;
            var_B008 = 0;
            grid_samples = var_AFB0;
            var_AFB0 = 0;
            var_A882 = var_B002;
            var_B002 = 0;
            peak_samples = var_AF96;
            var_AF96 = 0;
            var_A848 = var_B000;
            var_B000 = 0;
            var_A858 = var_B00C;
            var_B00C = 0;
            var_A8B6 = 0;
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
            if (run_mode == 1 && grid_connected == 1) {
                if (freq_shift_on == 1) {
                    freq_shift_step++;
                    if (var_AFA6 < 150) {
                        var_AFA6++;
                    } else {
                        if (hr115 == 0) {
                            anti_island_off = 1;
                        }
                        freq_shift_on = 0;
                        var_A6AA = 0;
                        var_AFA6 = 0;
                        var_AFA8 = 0;
                        var_A6AE = 0;
                    }
                } else {
                    var_AFA6 = 0;
                    var_AFA8 = 0;
                    freq_shift_step = 16;
                    grid_period_ext[0] = grid_period;
                    grid_period_ext[9] = grid_period_ext[0];
                }
                if (freq_shift_step > 15) {
                    if (freq_shift_on == 1) {
                        var_AF93 = 24;
                    } else {
                        var_AF93 = 12;
                    }
                    if (grid_period_ext[9] < grid_period) {
                        grid_period_ext[9] = grid_period;
                    }
                    if (freq_shift_step == 30) {
                        freq_shift_step = 0;
                        if (var_AFA8 == 0) {
                            if (grid_period_ext[9] > grid_period_ext[0] && grid_period_ext[9] - grid_period_ext[0] > 5000) {
                                if (var_AFA8 < 4) {
                                    var_AFA8++;
                                }
                            } else {
                                var_AFA8 = 0;
                            }
                        } else if (grid_period_ext[9] > grid_period_ext[0] && grid_period_ext[9] - grid_period_ext[0] > 5000) {
                            if (var_AFA8 < 4) {
                                var_AFA8++;
                            }
                        } else {
                            var_AFA8 = 0;
                        }
                        grid_period_ext[0] = grid_period_ext[9];
                    }
                } else if (freq_shift_step != 0) {
                    if (freq_shift_on == 1) {
                        var_AF93 = 65512;
                    } else {
                        var_AF93 = 65524;
                    }
                    if (grid_period_ext[0] > grid_period) {
                        grid_period_ext[0] = grid_period;
                    }
                    if (freq_shift_step == 15) {
                        if (var_AFA8 == 0) {
                            if (grid_period_ext[9] > grid_period_ext[0] && grid_period_ext[9] - grid_period_ext[0] > 5000) {
                                if (var_AFA8 < 4) {
                                    var_AFA8++;
                                }
                            } else {
                                var_AFA8 = 0;
                            }
                        } else if (grid_period_ext[9] > grid_period_ext[0] && grid_period_ext[9] - grid_period_ext[0] > 5000) {
                            if (var_AFA8 < 4) {
                                var_AFA8++;
                            }
                        } else {
                            var_AFA8 = 0;
                        }
                        grid_period_ext[9] = grid_period_ext[0];
                    }
                }
                if (var_AFA8 >= 4 && var_A6AE == 0) {
                    mppt_state = 1;
                    dcdc_reset = 1;
                    var_A6AE = 1;
                }
            } else {
                var_AF93 = 0;
            }
            pwm_period += var_AF93;
            EPwm1Regs.TBPRD = pwm_period;
            EPwm3Regs.TBPRD = pwm_period;
            EPwm4Regs.TBPRD = pwm_period;
            EPwm5Regs.TBPRD = pwm_period;
        }
        os_post_isr(1, 1);
    }
    ECap1Regs.ECCLR.bit.CEVT1 = 1;
    ECap1Regs.ECCLR.bit.INT = 1;
    ECap1Regs.ECCTL2.bit.REARM = 1;
    PieCtrlRegs.PIEACK.all = 8;
}

/* ECAP2: off-grid period */
interrupt void ecap2_isr(void)
{
    unsigned long period;
    long now;
    now = ECap2Regs.CAP1;
    if (ECap2Regs.ECFLG.bit.CTROVF == 1) {
        ECap2Regs.ECCLR.bit.CTROVF;
        if (var_AFA7 == 0) {
            var_AFA7++;
        }
    }
    eps_zero_set(2);
    period = now - var_B01A;
    var_AFA7 = 0;
    var_B01A = now;
    if (period >= 1285714) {
        eps_period = period;
    }
    ECap2Regs.ECCLR.bit.CEVT1 = 1;
    ECap2Regs.ECCLR.bit.INT = 1;
    ECap2Regs.ECCTL2.bit.REARM = 1;
    PieCtrlRegs.PIEACK.all = 8;
}

/* inverter current loop */
interrupt void epwm3_isr(void)
{
    if (AdcRegs.ADCINTFLG.bit.ADCINT1 == 0) {
        AdcRegs.ADCSOCFRC1.all = 36828;
    }
    if (trip_timer != 0) {
        mppt_state = 1;
        dcdc_reset = 1;
    }
    ups_transfer();
    if (mppt_state == 1 && precharge_on == 0 && mppt_running == 1) {
        pv_stage_restart();
    }
    if (output_relay_en == 0) {
        output_relay_off();
    }
    if (grid_connected == 0) {
        ct_step_batt = 0;
    }
    if (inv_state == 0) {
        var_AFA0 = 0;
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
        var_AFAE = 0;
        var_AFAF = 0;
        inv_duty = 0;
    }
    if (ups.active == 1) {
        if (var_AF9C < 340) {
            var_AF9C++;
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
            bus_ramp_state = 2;
            bus_ramp_drop = 0;
            var_A6F3 = 0;
            bus_ramp_done = 3;
            eps_v_err = 0;
            eps_v_err_last = 0;
            eps_i_ref = 0;
            eps_i_ref_rem = 0;
            eps_i_ref_last = 0;
            inv_i_err = 0;
            inv_i_err_last = 0;
            var_A6B9 = 0;
            inv_i_out = 0;
            inv_i_out_last = 0;
            var_A868 = 0;
            inv_duty_rem = 0;
            inv_duty = 0;
            inv_i_ref = 0;
            react_peak = 0;
            react_peak_last = 0;
            grid_connected = 0;
            if (var_A733 == 0) {
                eps_relay_a_set(1);
                eps_relay_b_set(1);
                output_relay_en = 0;
                relay_drive_set(0);
                output_permitted = 0;
                relay_pulse_cnt = 0;
            }
            run_mode = 1;
            connect_step = 0;
            power_limit = rated_power;
            charge_i_ref = 0;
            discharge_i_ref = 0;
            var_A734 = 0;
            trip_timer = 0;
            trip_timer = 0;
            dcdc_mode = 2;
            dcdc_reset = 0;
            grid_connected = 0;
            discharge_i_ref = 1800;
            batt_mode = 5;
            connect_countdown = 0;
            var_A860 += 1;
        } else {
            var_A733 = 0;
            ups.active = 0;
            grid_connected = 0;
            inv_state = 2;
            mppt_state = 0;
            dcdc_reset = 0;
            run_mode = 1;
            trip_timer = 0;
            dcdc_mode = 2;
            dcdc_reset = 0;
            discharge_i_ref = 1800;
            batt_mode = 5;
            connect_step = 0;
            inv_i_max = 1800;
            connect_countdown = 0;
            if (var_A734 == 0) {
                var_AFA0 = 0;
                var_A734 = 1;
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
        var_AF9C = 0;
        var_A726 = 1;
    }
    if (relay_pulse_cnt >= 10) {
        if (var_AF9E < 2) {
            var_AF9E++;
            relay_drive_set(1);
        } else {
            var_AF9E = 0;
            relay_drive_set(0);
        }
    } else {
        var_AF9E = 0;
    }
    if (connect_countdown == 0 && connect_step == 0) {
        if (pv_ok == 1) {
            pv_stage_on = 1;
        }
        if (batt_ok == 1 && dcdc_mode == 0) {
            if (batt_mode != 0 && batt_mode <= 4) {
                dcdc_start_charge();
            } else if (batt_mode == 5) {
                dcdc_start_discharge();
            }
        }
    }
    while (AdcRegs.ADCINTFLG.bit.ADCINT1 == 0);
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
    var_AFB3 = AdcResult.ADCRESULT2;
    var_AFB1 = AdcResult.ADCRESULT3;
    iso_sample = AdcResult.ADCRESULT4;
    var_AFBF = AdcResult.ADCRESULT6;
    var_AFCF = AdcResult.ADCRESULT7;
    var_AFC1 = AdcResult.ADCRESULT8;
    leak_adc = AdcResult.ADCRESULT9;
    var_AFBD = AdcResult.ADCRESULT10;
    var_AFBB = AdcResult.ADCRESULT11;
    var_AFB2 = AdcResult.ADCRESULT15;
    if (var_AFF2 < 0x12C00 && arm_pages_seen == 127) {
        var_AFF2 += 1;
    }
    if (run_mode != 1 && var_AFF2 >= 0x12C00 && adc_zero_cnt < 768) {
        adc_zero_cnt += 1;
        var_AFDA += (long)var_AFCF;
        var_AFDE += (long)var_AFC1;
        var_AFE6 += (long)var_AFBF;
        var_AFDC += (long)var_AFBD;
        var_AFE2 += (long)var_AFBB;
        var_AFE0 += (long)var_AFB2;
        var_AFEC += (long)var_AFB3;
        var_AFEE += (long)var_AFB1;
    }
    var_AFB3 -= pv1_i_zero;
    if (var_AFB3 < 0) {
        var_AFB3 = 0;
    }
    var_AFB1 -= pv2_i_zero;
    if (var_AFB1 < 0) {
        var_AFB1 = 0;
    }
    var_AFBD -= grid_v_zero;
    var_AFBB -= eps_v_zero;
    var_AFBF -= relay_v_zero;
    var_AFCF -= inv_i_zero;
    var_AFB2 -= dcdc_i_zero;
    var_AFC1 -= dci_zero;
    inv_i_avg = (var_AFB6 + var_AFCF) >> 1;
    if (run_mode == 1) {
        if (var_AFFA < 57616) {
            var_AFFA += 1;
        }
        if (var_AFFA == 57616) {
            var_AFFA = 0;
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
        var_AFFA = 0;
    }
    grid_v_adc = (long)var_AFBD * 2104 >> 10;
    eps_v_adc = (long)var_AFBB * 2104 >> 10;
    relay_v_adc = (long)var_AFBF * 2104 >> 10;
    if ((unsigned long)fabs((float)grid_v_adc) > 4000 || (unsigned long)fabs((float)relay_v_adc) > 4000) {
        var_AFAB++;
        if (var_AFAB >= 2) {
            var_AFAB = 0;
            if (grid_connected == 1) {
                mppt_state = 1;
                dcdc_reset = 1;
            }
        }
    } else {
        var_AFAB = 0;
    }
    if (var_AFC1 > 2400) {
        var_AFC1 = 2400;
    }
    inv_i_adc = (long)inv_i_avg * 2146 >> 10;
    dci_adc = (long)var_AFC1 * 33500 >> 12;
    if (grid_connected == 1) {
        if (inv_i_adc > 4200 || inv_i_adc < -4200) {
            if (var_AFAC == 0) {
                var_AFAC++;
            } else {
                var_AFAC = 0;
                mppt_state = 1;
                dcdc_reset = 1;
            }
        } else {
            var_AFAC = 0;
        }
    } else {
        var_AFAC = 0;
    }
    inv_cmp_pos = 0;
    inv_cmp_neg = 0;
    if (inv_state != 0) {
        if (inv_state == 1) {
            if (inv_phase == 0 || inv_phase == 192) {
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
                        mppt_state = 1;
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
                if (fabs((float)inv_i_peak) < 300 || enable_60hz == 1) {
                    if ((hr176 & 2)) {
                        inv_kp = 36180;
                        inv_ki = 32770;
                    } else {
                        inv_kp = 37030;
                        inv_ki = 32770;
                    }
                } else if (fabs((float)inv_i_peak) < 800) {
                    if ((hr176 & 2)) {
                        inv_kp = 28770;
                        inv_ki = 26210;
                    } else {
                        inv_kp = 32900;
                        inv_ki = 29490;
                    }
                } else if ((hr176 & 2)) {
                    inv_kp = 27920;
                    inv_ki = 26210;
                } else {
                    inv_kp = 32050;
                    inv_ki = 29490;
                }
            }
            inv_i_active = (int)((long)inv_i_peak * sine_tbl[inv_phase] >> 14) - dci_trim;
            if (inv_phase == 0) {
                react_peak_last = react_peak;
            }
            if (reactive_on == 1 && inv_i_peak > 0) {
                if (pf_x1000 > 0) {
                    var_A7AA = 1000 - pf_x1000 - var_A77E;
                    if (var_A7AA < 0) {
                        var_A7AA = 0;
                    }
                    if (var_A7AA > 250) {
                        var_A7AA = 250;
                    }
                    if (pv_bus_mode_now == 0 && var_A7AA <= 250) {
                        react_peak = (long)inv_i_peak * pf_react_tbl[var_A7AA] >> 10;
                    }
                } else {
                    var_A7AA = 1000 - (var_A77E - pf_x1000);
                    if (var_A7AA < 0) {
                        var_A7AA = 0;
                    }
                    if (var_A7AA > 250) {
                        var_A7AA = 250;
                    }
                    if (pv_bus_mode_now == 0 && var_A7AA <= 250) {
                        react_peak = -(int)((long)inv_i_peak * pf_react_tbl[var_A7AA] >> 10);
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
            if (modulation_mode == 1 && (var_AF8B == 192 || var_AF8B == 0)) {
                inv_i_out = 0;
                inv_i_out_last = 0;
                var_A868 = 0;
                inv_i_err = 0;
                inv_i_err_last = 0;
                var_A6B9 = 0;
                inv_duty_rem = 0;
            }
            inv_i_ref = inv_i_active + ct_sign * inv_i_react;
        } else if (inv_state == 2) {
            i_sign = 1;
            eps_v_err_last = eps_v_err;
            if (connect_step == 0) {
                if (bus_v_adc < bus_v_min_ref - 150) {
                    if (eps_v_peak > 1238) {
                        eps_v_peak -= 2;
                    }
                } else if (eps_v_peak < 1514) {
                    eps_v_peak += 2;
                }
                eps_v_err = (int)((long)sine_tbl[inv_phase] * eps_v_peak >> 14) - var_AFBB;
            } else {
                eps_v_err = var_AFBD - var_AFBF;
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
        var_A6B9 = inv_i_err_last;
        inv_i_err_last = inv_i_err;
        inv_i_err = inv_i_ref - inv_i_avg;
        var_A868 = inv_i_out_last;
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
        if (inv_state == 1) {
            inv_duty = inv_i_out + ((long long)var_AFBD * (unsigned int)grid_ff_scale * grid_ff_gain >> 22);
        } else if (inv_state == 2) {
            inv_duty = inv_i_out;
        }
        inv_duty = (long)inv_duty * bus_scale >> 12;
        if (inv_duty > pwm_period || inv_duty < -pwm_period) {
            var_AFAD++;
            if (var_AFAD > 25) {
                var_AFAD = 0;
                if (grid_connected == 1) {
                    mppt_state = 1;
                    dcdc_reset = 1;
                }
            }
        } else {
            var_AFAD = 0;
        }
        if (inv_duty > pwm_period) {
            inv_duty = pwm_period;
        }
        if (inv_duty < -pwm_period) {
            inv_duty = -pwm_period;
        }
        if (modulation_mode == 1) {
            if (var_AF8B >= 0 && var_AF8B < 192) {
                if (inv_duty < 0) {
                    var_A6B9 = 0;
                    inv_i_out = 0;
                    inv_i_out_last = 0;
                    inv_i_err = 0;
                    inv_i_err_last = 0;
                    inv_duty_rem = 0;
                    var_A868 = 0;
                    inv_duty = 0;
                }
            } else if (inv_duty > 0) {
                var_A868 = 0;
                inv_i_out = 0;
                inv_i_out_last = 0;
                inv_i_err_last = 0;
                var_A6B9 = 0;
                inv_i_err = 0;
                inv_duty_rem = 0;
                inv_duty = 0;
            }
        }
        if (inv_duty > 0 || (inv_duty == 0 && var_AF8B >= 0 && var_AF8B < 192)) {
            inv_cmp_pos = inv_duty;
            inv_cmp_neg = 0;
            if (var_AF9F == 1) {
                var_AF9F = 0;
                if (inv_cmp_pos > pwm_period - 450) {
                    inv_cmp_pos = pwm_period - 450;
                }
            }
            if (modulation_mode == 1) {
                EPwm3Regs.DBCTL.bit.OUT_MODE = 0;
                EPwm3Regs.AQCSFRC.bit.CSFA = 0;
                EPwm3Regs.AQCSFRC.bit.CSFB = 1;
                var_AFAF = 0;
                if (var_AFAE == 0) {
                    short_delay();
                    var_AFAE = 1;
                }
                EPwm4Regs.DBCTL.bit.OUT_MODE = 3;
                EPwm4Regs.AQCSFRC.bit.CSFA = 0;
                EPwm4Regs.AQCSFRC.bit.CSFB = 0;
            }
        } else if (inv_duty < 0 || (inv_duty == 0 && var_AF8B >= 192)) {
            inv_cmp_pos = 0;
            inv_cmp_neg = (unsigned long)fabs((float)inv_duty);
            if (var_AF9F == 0) {
                var_AF9F = 1;
                if (inv_cmp_neg > pwm_period - 450) {
                    inv_cmp_neg = pwm_period - 450;
                }
            }
            if (modulation_mode == 1) {
                EPwm4Regs.DBCTL.bit.OUT_MODE = 0;
                EPwm4Regs.AQCSFRC.bit.CSFA = 0;
                EPwm4Regs.AQCSFRC.bit.CSFB = 1;
                var_AFAE = 0;
                if (var_AFAF == 0) {
                    short_delay();
                    var_AFAF = 1;
                }
                EPwm3Regs.DBCTL.bit.OUT_MODE = 3;
                EPwm3Regs.AQCSFRC.bit.CSFA = 0;
                EPwm3Regs.AQCSFRC.bit.CSFB = 0;
            }
        }
    }
    EPwm4Regs.CMPA.half.CMPA = inv_cmp_pos;
    EPwm3Regs.CMPA.half.CMPA = inv_cmp_neg;
    var_AFFC += (long)leak_adc;
    var_B026 += (unsigned long)leak_adc * leak_adc;
    var_B022 += (unsigned long)((long)inv_i_adc * inv_i_adc);
    var_B000 += (long)grid_v_adc * grid_v_adc;
    var_B00C += (long)eps_v_adc * eps_v_adc;
    var_B00E += (long)relay_v_adc * relay_v_adc;
    if (grid_present == 1) {
        var_B008 += (long)grid_v_adc * inv_i_adc;
    } else {
        var_B008 += (long)eps_v_adc * inv_i_adc;
    }
    var_B010 += (long)pv1_i_adc * pv1_i_adc;
    var_B020 += (long)pv2_i_adc * pv2_i_adc;
    var_B01E += (long)dcdc_i_adc;
    var_B004 += (long)dci_adc;
    var_AFB0++;
    if ((grid_phase >= 90 && grid_phase <= 94) || (grid_phase >= 282 && grid_phase <= 286)) {
        var_B002 += (unsigned long)fabs((float)grid_v_adc);
        var_AF96++;
    }
    if (inv_state != 0) {
        if (var_AFA0 == 0) {
            var_AFA0 = 1;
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

/* PV boost and battery converter loops */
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
    if (var_AF82 == 0 && grid_phase == 0 && grid_present == 1) {
        grid_phase = 0;
    } else {
        grid_phase++;
        if (var_AF82 == 1) {
            grid_phase = 1;
            var_AF82 = 0;
        }
    }
    if (grid_phase == 384) {
        grid_phase = 0;
        if (grid_present == 0) {
            if (enable_60hz == 0) {
                pwm_period = 2344;
            } else {
                pwm_period = 1953;
            }
            EPwm1Regs.TBPRD = pwm_period;
            EPwm3Regs.TBPRD = pwm_period;
            EPwm4Regs.TBPRD = pwm_period;
            EPwm5Regs.TBPRD = pwm_period;
            var_A852 = var_B010;
            var_A84E = var_B020;
            var_A850 = var_B01E;
            var_B010 = 0;
            var_B020 = 0;
            var_B01E = 0;
            var_A86C = var_AFFC;
            var_A8D4 = var_B026;
            var_AFFC = 0;
            var_B026 = 0;
            var_A848 = var_B000;
            var_B000 = 0;
            var_A858 = var_B00C;
            var_B00C = 0;
            var_A8B6 = var_B004;
            var_B004 = 0;
            var_A856 = var_B00E;
            var_B00E = 0;
            var_A85C = var_B008;
            var_B008 = 0;
            grid_samples = var_AFB0;
            var_AFB0 = 0;
            var_A882 = var_B002;
            var_B002 = 0;
            peak_samples = var_AF96;
            var_AF96 = 0;
            var_A8D8 = var_B022;
            var_B022 = 0;
            os_post_isr(1, 2);
        }
    }
    if (grid_phase == 2 && bus_ramp_state == 2 && inv_state == 0 && trip_timer == 0) {
        if (((mppt_running == 1 && pv_ok == 1) || pv_ok == 0) && relay_v_rms > 1600 && output_relay_en == 1 && grid_connected == 1) {
            inv_state = 1;
            grid_v_derate_start = grid_v_rms;
        } else if (((mppt_running == 1 && pv_ok == 1) || pv_ok == 0) && inv_state != 2 && grid_connected == 0 && dcdc_running == 1) {
            inv_state = 2;
        }
    }
    var_AF8B = grid_phase + phase_offset;
    if (var_AF8B >= 384) {
        var_AF8B -= 384;
    }
    inv_phase = grid_phase + phase_offset * (i_sign + 1) + phase_lead * i_sign;
    if (inv_phase < 0) {
        inv_phase += 384;
    }
    if (inv_phase >= 384) {
        inv_phase -= 384;
    }
    if ((inv_phase == 0 || inv_phase == 192) && run_mode == 1) {
        if (grid_connected == 1) {
            if (pv1_boost_on == 1 || pv2_boost_on == 1) {
                if (bus_ramp_state == 0) {
                    bus_ramp_from = bus_v;
                    if (bus_ramp_from < bus_v_min_ref + 100) {
                        bus_ramp_from = bus_v_min_ref + 100;
                    }
                    if (bus_ramp_from > bus_v_limit) {
                        bus_ramp_from = bus_v_limit;
                    }
                    bus_ramp_state = 1;
                }
                if (bus_v > bus_ramp_from) {
                    bus_ramp_state = 2;
                }
                if (bus_ramp_done < 3) {
                    if (pv_input_mode == 4 && (pv1_boost_on != 1 || pv2_boost_on != 1)) {
                        bus_ramp_done = 3;
                        bus_ramp_state = 2;
                    }
                    if (var_A6F3 == 0) {
                        if (bus_ramp_drop < 3000) {
                            bus_ramp_drop += 30;
                        } else {
                            bus_ramp_done = 3;
                            bus_ramp_state = 2;
                        }
                    }
                    if (var_A6F3 < 100) {
                        var_A6F3++;
                    }
                    if (var_A6F3 == 100) {
                        var_A6F3 = 0;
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
                bus_ramp_state = 2;
            }
        } else {
            bus_ramp_done = 3;
            bus_ramp_state = 2;
        }
    }
    if (var_AF8C < 15) {
        var_AF8C++;
    } else {
        var_AF8C = 0;
        if (0) {
            /* match: a disabled statement; what it was is not known */
            mppt_state = 1;
        }
    }
    if (inv_phase == 0 || inv_phase == 192) {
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
    inv_phase_q = grid_phase + (i_sign + 1) * phase_offset + phase_lead * i_sign + 96;
    if (inv_phase_q < 0) {
        inv_phase_q += 384;
    }
    if (inv_phase_q >= 384) {
        inv_phase_q -= 384;
    }
    if (inv_phase == 45 && output_relay_en == 1) {
        output_relay_on();
    }
    grid_phase_q = grid_phase + 96;
    if (grid_phase_q >= 384) {
        grid_phase_q -= 384;
    }
    while (AdcRegs.ADCINTFLG.bit.ADCINT1 == 0);
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
    var_AFC3 = AdcResult.ADCRESULT0;
    var_AFC4 = AdcResult.ADCRESULT1;
    var_AFB9 = AdcResult.ADCRESULT2;
    var_AFBA = AdcResult.ADCRESULT3;
    var_AFBC = AdcResult.ADCRESULT5;
    var_AFB6 = AdcResult.ADCRESULT7;
    var_AFC2 = AdcResult.ADCRESULT12;
    var_AFC0 = AdcResult.ADCRESULT14;
    var_AFB8 = AdcResult.ADCRESULT15;
    var_AFB9 -= pv1_i_zero;
    if (var_AFB9 < 0) {
        var_AFB9 = 0;
    }
    var_AFBA -= pv2_i_zero;
    if (var_AFBA < 0) {
        var_AFBA = 0;
    }
    var_AFB6 -= inv_i_zero;
    var_AFC0 -= 2048;
    if (var_AFC0 < 0) {
        var_AFC0 = 0;
    }
    var_AFB8 -= dcdc_i_zero;
    pv1_i_avg = (var_AFB9 + var_AFB3) >> 1;
    pv2_i_avg = (var_AFBA + var_AFB1) >> 1;
    dcdc_i_avg = (var_AFB8 + var_AFB2) >> 1;
    pv1_v_adc = (unsigned long)var_AFC3 * 1516 >> 10;
    pv2_v_adc = (unsigned long)var_AFC4 * 1516 >> 10;
    hv_v_adc = (unsigned long)var_AFC2 * 1516 >> 10;
    if (0) {
        /* match: a disabled statement; what it was is not known */
        mppt_state = 1;
    }
    batt_v_adc = (unsigned long)var_AFC0 * 3182 >> 10;
    pv1_i_adc = (long)pv1_i_avg * 827 >> 10;
    pv2_i_adc = (long)pv2_i_avg * 827 >> 10;
    dcdc_i_adc = (long)dcdc_i_avg * 980 >> 10;
    bus_v_adc = (unsigned long)var_AFBC * 1516 >> 10;
    if (bus_v_adc > 1000) {
        if (bus_v_adc > bus_v_limit + 100 && var_A7AF >= 5) {
            fault_set(FAULT_BUS_V);
            stop_trace |= 16;
        }
        if ((bus_v_adc > bus_v_ref + 500 || bus_v_adc > bus_v_limit + 50) && var_A7AF >= 5) {
            bus_high = 1;
            if (batt_mode != 0 && batt_mode <= 4 && charge_active == 1) {
                set_run_mode(0);
                set_batt_mode(0);
                stop_trace |= 8;
            }
        } else {
            bus_high = 0;
        }
    }
    if (grid_connected == 1 && inv_state != 0) {
        if (((pv_stage_on == 1 && mppt_running == 1) || (pv_stage_on == 0 && dcdc_running == 1)) && (batt_cal_request == 0 || (batt_cal_request == 1 && dcdc_running == 1))) {
            if (bus_v_floor > bus_v_adc + 350) {
                mppt_state = 1;
                dcdc_reset = 1;
            }
            if (bus_v_floor > bus_v + 150) {
                var_AFA3++;
                if (var_AFA3 >= 48000) {
                    mppt_state = 1;
                    dcdc_reset = 1;
                    var_AFA3 = 0;
                }
            } else {
                var_AFA3 = 0;
            }
        } else {
            var_AFA3 = 0;
            if (0) {
                /* match: a disabled statement; what it was is not known */
                mppt_state = 1;
            }
        }
    }
    if (batt_v_adc > 6000) {
        dcdc_reset = 1;
    }
    if (batt_v_adc > 6200) {
        warning_set(WARN_BATT_V);
    }
    if (pv_stage_on == 1 && mppt_running == 1) {
        if (pv1_boost_on == 1) {
            if (inv_phase == 0 || inv_phase == 192) {
                pv1_i_ref_last = pv1_i_ref;
                if (pv_bus_mode_now == 0) {
                    pv1_v_err_last = pv1_v_err;
                    if (0) {
                        /* match: a disabled statement; what it was is not known */
                        mppt_state = 1;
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
                } else if (pv_bus_mode_now == 11) {
                    if (inv_p_now < power_limit && pv1_i < pv_i_max) {
                        if (pv1_i_ref < pv1_i_max) {
                            pv1_i_ref += 2;
                        }
                    } else if ((inv_p_now > 200 + power_limit || pv1_i > pv_i_max + 20) && pv1_i_ref > -100) {
                        pv1_i_ref -= 2;
                    }
                } else if (pv_bus_mode_now == 31) {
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
                if (pv_input_mode == 3 && pv_bus_mode_now < 10) {
                    pv1_i_ref_use = pv1_i_ref >> 1;
                    if (pv_lead_input == 2) {
                        var_AF9D = 0;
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
            if (pv1_duty_out == 0 && (unsigned long)fabs((float)(int)(bus_v_ref_now - pv1_v)) < 100 && pv_bus_mode_now == 0) {
                if (var_AF9D < 1200) {
                    var_AF9D++;
                }
                if (var_AF9D >= 1200) {
                    pv1_boost_idle = 1;
                }
            } else {
                var_AF9D = 0;
            }
            pv1_duty = pv1_duty_out;
            if (pv_bus_mode_now > 10 && pv_bus_mode_now < 30 && pv1_i_ref == 0) {
                pv1_duty = 0;
            }
        } else {
            var_AF9D = 0;
        }
    } else {
        var_AF9D = 0;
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
            if (inv_phase == 0 || inv_phase == 192) {
                pv2_i_ref_last = pv2_i_ref;
                if (pv_bus_mode_now == 0) {
                    pv2_v_err_last = pv2_v_err;
                    if (0) {
                        /* match: a disabled statement; what it was is not known */
                        mppt_state = 1;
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
                } else if (pv_bus_mode_now == 21) {
                    if (inv_p_now < power_limit && pv2_i < pv_i_max) {
                        if (pv2_i_ref < pv2_i_max) {
                            pv2_i_ref += 2;
                        }
                    } else if ((inv_p_now > 200 + power_limit || pv2_i > pv_i_max + 20) && pv2_i_ref > -100) {
                        pv2_i_ref -= 2;
                    }
                } else if (pv_bus_mode_now == 31) {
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
                if (pv_input_mode == 3 && pv_bus_mode_now < 10) {
                    var_A6EE = pv2_i_ref >> 1;
                    if (pv_lead_input == 1) {
                        var_AFA4 = 0;
                        var_A6EE = pv1_i_ref >> 1;
                        var_A6EE += pv2_share_trim;
                    }
                } else {
                    var_A6EE = pv2_i_ref;
                }
            }
            if (var_A6EE < 0) {
                var_A6EE = 0;
            }
            var_A6EB = var_A6EC;
            var_A6EC = var_A6EE - pv2_i_avg;
            pv2_duty_last = pv2_duty_out;
            pi_acc = ((long)pv2_duty_out << 12) + (long)var_A6EC * boost_kp - (long)var_A6EB * boost_ki + (long)pv2_duty_rem;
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
            if (pv2_duty_out == 0 && (unsigned long)fabs((float)(int)(bus_v_ref_now - pv2_v)) < 100 && pv_bus_mode_now == 0) {
                if (var_AFA4 < 1200) {
                    var_AFA4++;
                }
                if (var_AFA4 >= 1200) {
                    pv2_boost_idle = 1;
                }
            } else {
                var_AFA4 = 0;
            }
            pv2_duty = pv2_duty_out;
            if (pv_bus_mode_now > 10 && pv_bus_mode_now < 30 && pv2_i_ref == 0) {
                pv2_duty = 0;
            }
        } else {
            var_AFA4 = 0;
        }
    } else {
        var_AFA4 = 0;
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
    if (dcdc_mode == 1 && dcdc_reset == 0 && bus_v_adc > bus_v_floor - 400 && trip_timer == 0 && ups.active != 1) {
        var_AFF0 = 0;
        discharge_ctrl_clear();
        if (var_B00A < 300) {
            var_B00A += 1;
        } else {
            charge_lv_duty++;
            var_B00A = 0;
        }
        if (charge_lv_duty > 766) {
            charge_lv_duty = 766;
        }
        if (charge_lv_duty == 766 && (dcdc_running == 1 || bus_v_adc > bus_v_floor - 50)) {
            batt_state_arm = 0;
            batt_low_v_raise = 0;
            dcdc_running = 1;
            if (inv_phase == 0 || inv_phase == 192) {
                if (grid_connected == 0) {
                    if (charge_bus_i == -10000) {
                        charge_bus_i = 0;
                    }
                    var_A687 = charge_bus_i;
                    var_A69A = var_A69B;
                    var_A69B = -bus_v_err;
                    pi_acc = ((long)charge_bus_i << 12) + (long)var_A69B * (-1700) + (long)var_A69A * 1500 + var_A684;
                    if (pi_acc >= 0) {
                        charge_bus_i = pi_acc >> 12;
                        var_A684 = pi_acc & 4095;
                    } else {
                        pi_acc = -pi_acc;
                        charge_bus_i = pi_acc >> 12;
                        var_A684 = pi_acc & 4095;
                        charge_bus_i = -charge_bus_i;
                        var_A684 = -var_A684;
                    }
                    if (charge_bus_i < charge_i_ref) {
                        charge_bus_i = charge_i_ref;
                    } else if (charge_bus_i > 50) {
                        charge_bus_i = 50;
                    }
                    if (charge_bus_i > var_A687 + 200) {
                        charge_bus_i = var_A687 + 200;
                    } else if (charge_bus_i < var_A687 - 200) {
                        charge_bus_i = var_A687 - 200;
                    }
                } else {
                    charge_bus_i = 55536;
                    if (inv_state == 0) {
                        charge_bus_i = 0;
                        charge_i_ref = 0;
                    }
                }
                var_A682 = charge_batt_i;
                var_A681 = charge_v_err;
                if (battery_type == 0) {
                    if (batt_mode <= 3) {
                        charge_v_err = batt_v - batt_high_v_limit;
                    } else {
                        charge_v_err = batt_v - batt_high_v_96pct;
                    }
                } else {
                    charge_v_err = batt_v - batt_v_target;
                }
                pi_acc = ((long)charge_batt_i << 12) + (long)charge_v_err * 500 - (long)var_A681 * 400 + (long)var_A683;
                if (pi_acc >= 0) {
                    charge_batt_i = pi_acc >> 12;
                    var_A683 = pi_acc & 4095;
                } else {
                    pi_acc = -pi_acc;
                    charge_batt_i = pi_acc >> 12;
                    var_A683 = pi_acc & 4095;
                    charge_batt_i = -charge_batt_i;
                    var_A683 = -var_A683;
                }
                if (charge_batt_i < charge_i_ref) {
                    charge_batt_i = charge_i_ref;
                } else if (charge_batt_i > 50) {
                    charge_batt_i = 50;
                }
                if (charge_batt_i > var_A682 + 200) {
                    charge_batt_i = var_A682 + 200;
                } else if (charge_batt_i < var_A682 - 200) {
                    charge_batt_i = var_A682 - 200;
                }
                if (charge_batt_i > charge_bus_i) {
                    charge_i_use = charge_batt_i;
                } else {
                    charge_i_use = charge_bus_i;
                }
            }
            var_A68C = charge_i_err;
            charge_i_err = dcdc_i_avg - charge_i_use;
            var_A68B = charge_duty_out;
            pi_acc = ((long)charge_duty_out << 12) + (long)charge_i_err * 200 - (long)var_A68C * 150 + (long)var_A689;
            if (pi_acc >= 0) {
                charge_duty_out = pi_acc >> 12;
                var_A689 = pi_acc & 4095;
            } else {
                pi_acc = -pi_acc;
                charge_duty_out = pi_acc >> 12;
                var_A689 = pi_acc & 4095;
                charge_duty_out = -charge_duty_out;
                var_A689 = -var_A689;
            }
            if (charge_duty_out > var_A68B + 300) {
                charge_duty_out = var_A68B + 300;
            } else if (charge_duty_out < var_A68B - 300) {
                charge_duty_out = var_A68B - 300;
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
        EPwm7Regs.CMPA.half.CMPA = 1666 - charge_lv_duty;
        EPwm7Regs.CMPB = charge_lv_duty;
        EPwm5Regs.CMPA.half.CMPA = pwm_period - charge_duty;
        EPwm8Regs.CMPA.half.CMPA = 1666;
        EPwm8Regs.CMPB = 0;
        EPwm5Regs.CMPB = pwm_period;
    } else if ((dcdc_mode == 2 && dcdc_reset == 0 && trip_timer == 0) || ups.active == 1 || (hv_v <= 2400 && dcdc_reset == 0 && trip_timer == 0 && ups.active == 0 && ups.enable == 1)) {
        var_B00A = 0;
        charge_ctrl_clear();
        if (grid_connected == 0 && dcdc_reset == 0 && bus_v_adc > 2900 && trip_timer == 0 && hv_v_adc < 2800 && hv_precharge_done == 0) {
            discharge_ctrl_clear();
            if (hv_v_adc < 2800) {
                var_AFA2 = 0;
                var_AFA1++;
                if (var_AFA1 != 0) {
                    var_AFA1 = 0;
                    hv_precharge_duty += 50;
                    GpioDataRegs.GPBTOGGLE.bit.GPIO41 = 1;
                }
            } else if (hv_v_adc > 2900) {
                var_AFA1 = 0;
                var_AFA2++;
                if (var_AFA2 != 0) {
                    var_AFA2 = 0;
                    if (hv_precharge_duty >= 10) {
                        hv_precharge_duty -= 10;
                    }
                }
                hv_precharge_done = 1;
                GpioDataRegs.GPBCLEAR.bit.GPIO41 = 1;
            } else {
                var_AFA2 = 0;
                var_AFA1 = 0;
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
            EPwm7Regs.CMPA.half.CMPA = 1666;
            EPwm7Regs.CMPB = 0;
            EPwm5Regs.CMPA.half.CMPA = pwm_period - hv_precharge_duty;
            EPwm8Regs.CMPA.half.CMPA = 1666;
            EPwm8Regs.CMPB = 0;
            EPwm5Regs.CMPB = pwm_period;
        } else {
            hv_precharge_duty = 0;
            hv_precharge_done = 1;
            GpioDataRegs.GPBCLEAR.bit.GPIO41 = 1;
            if (hv_v_adc >= 2500 && grid_connected == 0) {
                var_AFF0 = 100;
                if (discharge_lv_duty < 766) {
                    discharge_lv_duty += 10;
                } else {
                    discharge_lv_duty = 766;
                }
            } else if (var_AFF0 < 100) {
                var_AFF0 += 1;
            } else {
                discharge_lv_duty++;
                var_AFF0 = 0;
            }
            if (hv_v_adc < 1500 && discharge_lv_duty < 766 && ups.active != 1 && discharge_lv_duty > 30) {
                discharge_lv_duty = 30;
            }
            if (discharge_lv_duty > 766) {
                discharge_lv_duty = 766;
                var_A726 = 1;
            }
            if (discharge_lv_duty == 766 && (hv_v < bus_v + 120 || ups.active == 1)) {
                if (hv_v < bus_v + 120) {
                    ups.active = 0;
                }
                if (bus_v_adc > bus_v_floor - 50) {
                    dcdc_running = 1;
                }
                batt_full = 0;
                if (var_AFA5 < 15) {
                    var_AFA5++;
                } else {
                    var_AFA5 = 0;
                }
                if (run_mode == 1 && grid_connected == 1 && ups.active != 1) {
                    discharge_i_use = discharge_i_ref;
                    if (inv_state == 0) {
                        discharge_i_use = 0;
                        discharge_i_ref = 0;
                    }
                } else if (var_AFA5 == 1 || ups.active == 1) {
                    var_A697 = var_A694;
                    var_A694 = bus_v_ref - bus_v_adc;
                    var_A690 = discharge_bus_i;
                    pi_acc = ((long)discharge_bus_i << 12) + (long)var_A694 * 8000 - (long)var_A697 * 6000 + (long)var_A691;
                    if (pi_acc >= 0) {
                        discharge_bus_i = pi_acc >> 12;
                        var_A691 = pi_acc & 4095;
                    } else {
                        pi_acc = -pi_acc;
                        discharge_bus_i = pi_acc >> 12;
                        var_A691 = pi_acc & 4095;
                        discharge_bus_i = -discharge_bus_i;
                        var_A691 = -var_A691;
                    }
                    if (discharge_bus_i >= discharge_i_ref) {
                        discharge_bus_i = discharge_i_ref;
                    } else if (discharge_bus_i <= -50) {
                        discharge_bus_i = 65486;
                    }
                    discharge_i_use = discharge_bus_i;
                }
                var_A692 = discharge_i_err;
                discharge_i_err = discharge_i_use - dcdc_i_avg;
                var_A699 = discharge_duty_out;
                pi_acc = ((long)discharge_duty_out << 12) + (long)discharge_i_err * 700 - (long)var_A692 * 500 + (long)var_A69F;
                if (pi_acc >= 0) {
                    discharge_duty_out = pi_acc >> 12;
                    var_A69F = pi_acc & 4095;
                } else {
                    pi_acc = -pi_acc;
                    discharge_duty_out = pi_acc >> 12;
                    var_A69F = pi_acc & 4095;
                    discharge_duty_out = -discharge_duty_out;
                    var_A69F = -var_A69F;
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
            EPwm7Regs.CMPA.half.CMPA = 1666;
            EPwm7Regs.CMPB = 0;
            EPwm5Regs.CMPA.half.CMPA = pwm_period;
            EPwm8Regs.CMPA.half.CMPA = 1666 - discharge_lv_duty;
            EPwm8Regs.CMPB = discharge_lv_duty;
            if (bus_high == 1) {
                discharge_duty_out = 0;
                discharge_duty = 0;
            }
            EPwm5Regs.CMPB = pwm_period - discharge_duty;
        }
    } else {
        dcdc_running = 0;
        var_AFA5 = 0;
        if (dcdc_reset == 1) {
            dcdc_reset = 0;
            if (dcdc_mode != 0 && mppt_running == 0) {
                inv_ctrl_clear();
            }
        }
        var_AFF0 = 0;
        var_B00A = 0;
        discharge_ctrl_clear();
        charge_ctrl_clear();
        EPwm5Regs.AQCSFRC.bit.CSFA = 1;
        EPwm5Regs.AQCSFRC.bit.CSFB = 1;
        EPwm7Regs.AQCSFRC.bit.CSFA = 1;
        EPwm7Regs.AQCSFRC.bit.CSFB = 1;
        EPwm8Regs.AQCSFRC.bit.CSFA = 1;
        EPwm8Regs.AQCSFRC.bit.CSFB = 1;
        EPwm7Regs.CMPA.half.CMPA = 1666;
        EPwm7Regs.CMPB = 0;
        EPwm5Regs.CMPA.half.CMPA = pwm_period;
        EPwm8Regs.CMPA.half.CMPA = 1666;
        EPwm8Regs.CMPB = 0;
        EPwm5Regs.CMPB = pwm_period;
    }
    var_AFF8 += (long)pv1_v_adc;
    var_B018 += (long)pv2_v_adc;
    var_AFF6 += (long)bus_v_adc;
    var_B014 += (long)hv_v_adc;
    var_B016 += (long)batt_v_adc;
    var_AFD7++;
    if (inv_phase == 96 || inv_phase == 288) {
        var_A880 = var_AFF8;
        var_A87A = var_B018;
        var_A870 = var_AFF6;
        var_A87C = var_B014;
        var_A88C = var_B016;
        dc_samples = var_AFD7;
        var_AFF8 = 0;
        var_B018 = 0;
        var_AFF6 = 0;
        var_B014 = 0;
        var_B016 = 0;
        var_AFD7 = 0;
        os_post_isr(3, 1);
    }
    if (var_AFD8 < 1152) {
        var_AFD8++;
        var_AFFE += (long)iso_sample;
    } else if (var_AFD8 == 1152) {
        iso_samples = var_AFD8;
        var_AFD8 = 0;
        var_A8BA = var_AFFE;
        var_AFFE = 0;
    }
    EPwm4Regs.ETCLR.bit.INT = 1;
    PieCtrlRegs.PIEACK.all = 4;
}


