// cflags: -Ooff
/* util.c: Small helpers: limits, calibration, square roots, frequency; the fault and warning bits; and
   functions that clear the control loops. */
#include "globals.h"

// ebss-begin
unsigned int grid_period_idx = 0;
unsigned int eps_period_idx = 0;
unsigned long grid_period_hist[3] = {
    1200000, 1200000, 1200000};
unsigned long eps_period_hist[3] = {
    1200000, 1200000, 1200000};
unsigned int freq_hist[10] = {0};
// ebss-end

/* least of thirteen */
long min13(long first, long sa4, long sa6, long sa8, long sa10, long sa12, long sa14, long sa16, long sa18, long sa20, long sa22, long sa24, long sa26)
{
    long least;
    least = 0;
    least = first;
    if (sa4 < least) {
        least = sa4;
    }
    if (sa6 < least) {
        least = sa6;
    }
    if (sa8 < least) {
        least = sa8;
    }
    if (sa10 < least) {
        least = sa10;
    }
    if (sa12 < least) {
        least = sa12;
    }
    if (sa14 < least) {
        least = sa14;
    }
    if (sa16 < least) {
        least = sa16;
    }
    if (sa18 < least) {
        least = sa18;
    }
    if (sa20 < least) {
        least = sa20;
    }
    if (sa22 < least) {
        least = sa22;
    }
    if (sa24 < least) {
        least = sa24;
    }
    if (sa26 < least) {
        least = sa26;
    }
    return least;
}

/* largest of three */
int max3(int a, int b, int c)
{
    if (a >= b && a >= c) {
        return a;
    } else if (b >= a && b >= c) {
        return b;
    } else {
        return c;
    }
}

/* middle of three */
unsigned long median3(unsigned long a, unsigned long b, unsigned long c)
{
    if ((a >= b && a <= c) || (a <= b && a >= c)) {
        return a;
    } else if ((b >= a && b <= c) || (b <= a && b >= c)) {
        return b;
    } else {
        return c;
    }
}

/* low, value, high */
unsigned int clamp(int low, unsigned int value, int high)
{
    int v;
    v = 0;
    v = value;
    if (v < low) {
        v = low;
    }
    if (v > high) {
        v = high;
    }
    return v;
}

/* 1024 unless 512 to 1536; no caller in the image */
unsigned int cal_gain_check(unsigned int gain)
{
    if (gain < 512 || gain > 1536) {
        return 1024;
    } else {
        return gain;
    }
}

/* gain over 1024 plus offset, unsigned */
unsigned int cal_apply(long offset, int value, unsigned int gain)
{
    unsigned int v;
    v = 0;
    v = ((long)value * gain + offset) / 1024;
    return v;
}

/* gain over 1024 plus offset, long */
long cal_apply_l(long value, unsigned int gain, long offset)
{
    long v;
    v = 0;
    v = (long)gain * value / 1024 + offset;
    return v;
}

/* median of three periods */
void grid_freq_update(void)
{
    grid_period_idx++;
    if (grid_period_idx >= 3) {
        grid_period_idx = 0;
    }
    grid_period_hist[grid_period_idx] = grid_period;
    grid_period_med = median3(grid_period_hist[0], grid_period_hist[1], grid_period_hist[2]);
    if (grid_period_med == 0) {
        grid_freq = 0;
    } else {
        grid_freq = (unsigned long long)clock_trim * 9000000000LL / (unsigned long long)grid_period_med >> 10;
    }
    if (grid_freq < 3800) {
        grid_freq = 0;
    }
    grid_period = 2432432;
}

/* median of three periods */
void eps_freq_update(void)
{
    eps_period_idx++;
    if (eps_period_idx >= 3) {
        eps_period_idx = 0;
    }
    eps_period_hist[eps_period_idx] = eps_period;
    eps_period_med = median3(eps_period_hist[0], eps_period_hist[1], eps_period_hist[2]);
    if (eps_period_med == 0) {
        eps_freq = 0;
    } else {
        eps_freq = (unsigned long long)clock_trim * 9000000000LL / (unsigned long long)eps_period_med >> 10;
    }
    if (eps_freq < 3800) {
        eps_freq = 0;
    }
    eps_period = 2432432;
}

/* frequency spread above 0.12 Hz */
void freq_jump_check(void)
{
    unsigned int i;
    unsigned int high;
    unsigned int low;
    i = 0;
    high = 0;
    low = 0;
    i = 9;
    if (i != 0) {
        do {
            freq_hist[i] = freq_hist[i - 1];
            i--;
        } while (i != 0);
    }
    freq_hist[i] = (unsigned long long)clock_trim * 9000000000LL / (long long)grid_period >> 10;
    if (run_mode == 1 && grid_connected == 1) {
        if (freq_check_wait < 250) {
            freq_check_wait++;
        } else if (freq_shift_on != 1) {
            high = freq_hist[0];
            low = high;
            i = 0;
            while (i < 10) {
                if (high < freq_hist[i]) {
                    high = freq_hist[i];
                }
                i++;
            }
            i = 0;
            while (i < 10) {
                if (low > freq_hist[i]) {
                    low = freq_hist[i];
                }
                i++;
            }
            if ((unsigned long)fabs((float)(long)(high - low)) > 12 && anti_island_off == 0) {
                freq_shift_on = 1;
            }
        }
    }
}

/* square root of a mean */
unsigned int rms32(unsigned long sum, unsigned int count)
{
    unsigned long root;
    unsigned int i;
    if (sum == 0 || count == 0) {
        return 0;
    } else {
        sum = sum / count;
        if (sum <= 0x400000) {
            root = (sum >> 10) + 63;
        } else if (sum <= 0x8000000) {
            root = (sum >> 12) + 255;
        } else {
            root = (sum >> 14) + 1023;
        }
        i = 0;
        if (i < 5) {
            do {
                root = (sum / root + root) >> 1;
                i++;
            } while (i < 5);
        }
        return root;
    }
}

/* square root of a 64-bit mean */
unsigned int rms64(unsigned long long sum, unsigned int count)
{
    unsigned long root;
    unsigned int i;
    if (sum == 0 || count == 0) {
        return 0;
    }
    sum = sum / count;
    if (sum <= 0x400000) {
        root = (sum >> 10) + 63;
    } else if (sum <= 0x8000000) {
        root = (sum >> 12) + 255;
    } else {
        root = (sum >> 14) + 1023;
    }
    for (i = 0; i < 5; i++) {
        root = (root + sum / root) >> 1;
    }
    return root;
}

/* sum over count */
unsigned int mean_u(unsigned long sum, unsigned int count)
{
    if (count == 0) {
        return 0;
    } else {
        return (unsigned int)(sum / count);
    }
}

/* signed sum over count */
unsigned int mean_i(long sum, unsigned int count)
{
    if (count == 0) {
        return 0;
    } else {
        return (int)(sum / (long)count);
    }
}

/* no caller in the image */
unsigned int scale_adc(unsigned int a1, unsigned int a2, unsigned int a3)
{
    long s2;
    s2 = (long)a1;
    s2 = (long)(unsigned int)((unsigned long)a3 * s2 >> 13);
    a1 = (unsigned long)a2 * s2 / 1000;
    return a1;
}

/* no caller in the image */
long scale_adc_mean(long a1, unsigned int a2, unsigned int a3, unsigned int sa3)
{
    long s4;
    s4 = 0;
    if (a2 == 0 || a1 <= 0) {
        return 0;
    } else {
        s4 = a1;
        s4 = (unsigned long)s4 / a2;
        s4 = (unsigned long)sa3 * s4 >> 13;
        s4 = (unsigned long)a3 * s4 / 10000;
        return s4;
    }
}

/* sets fault_word bits and stops */
void fault_set(unsigned long bits)
{
    DINT;
    fault_word |= bits;
    set_run_mode(3);
    if (warning_any() == 0) {
        set_batt_mode(0);
    }
    pv1_boost_on = 0;
    pv2_boost_on = 0;
    inv_state = 0;
    stop_trace |= 2;
    EINT;
}

/* clears fault_word bits unless HR176 bit 0 is set */
void fault_clear(unsigned long bits)
{
    DINT;
    if ((hr176 & 1) == 0) {
        fault_word &= ~bits;
    }
    EINT;
}

/* tests fault_word bits */
unsigned int fault_test(unsigned long bits)
{
    if ((fault_word & bits) != 0) {
        return 1;
    } else {
        return 0;
    }
}

/* any fault */
unsigned int fault_any(void)
{
    if (fault_word == 0) {
        return 0;
    } else {
        return 1;
    }
}

/* sets batt_warning bits and batt_mode 6 */
void warning_set(long bits)
{
    DINT;
    batt_warning |= bits;
    set_batt_mode(6);
    EINT;
}

/* clears batt_warning bits unless HR176 bit 0 is set */
void warning_clear(long bits)
{
    DINT;
    if ((hr176 & 1) == 0) {
        batt_warning &= ~bits;
    }
    EINT;
}

/* tests batt_warning bits */
unsigned int warning_test(long bits)
{
    if ((bits & (long)batt_warning) != 0) {
        return 1;
    } else {
        return 0;
    }
}

/* any warning */
unsigned int warning_any(void)
{
    if (batt_warning == 0) {
        return 0;
    } else {
        return 1;
    }
}

/* zeroes the inverter's loops */
void inv_ctrl_clear(void)
{
    inv_i_active = 0;
    inv_i_max = 200;
    phase_lead = 0;
    bus_ramp_state = 0;
    bus_ramp_drop = 0;
    bus_ramp_div = 0;
    bus_ramp_done = 0;
    inv_state = 0;
    bus_loop_clear();
    eps_loop_clear();
    current_loop_clear();
}

/* duty 0 */
void pv1_boost_off(void)
{
    pv1_duty = 0;
    pv1_duty_last = 0;
    EPwm1Regs.CMPA.half.CMPA = pwm_period << 1;
}

/* duty 0 */
void pv2_boost_off(void)
{
    pv2_duty = 0;
    pv2_duty_last = 0;
    EPwm1Regs.CMPB = pwm_period << 1;
}

/* zeroes both PV inputs' loops */
void pv_ctrl_clear(void)
{
    pv1_duty = 0;
    pv1_duty_last = 0;
    pv2_duty = 0;
    pv2_duty_last = 0;
    pv1_p_last = 0;
    pv1_boost_on = 0;
    pv1_mppt_clear();
    pv2_p_last = 0;
    pv2_boost_on = 0;
    pv2_mppt_clear();
    pv1_loop_clear();
    pv2_loop_clear();
    mppt_running = 0;
    pv1_i_cap = 0;
    pv2_i_cap = 0;
    EPwm1Regs.CMPB = pwm_period << 1;
    EPwm1Regs.CMPA.half.CMPA = pwm_period << 1;
}

/* drops relay_drive_set */
void output_relay_off(void)
{
    relay_pulse_cnt = 0;
    relay_drive_set(0);
}

/* ten pulses, then epwm3_isr keeps it going */
void output_relay_on(void)
{
    if ((mppt_running == 1 && pv_ok == 1) || pv_ok == 0) {
        if (relay_pulse_cnt < 10) {
            relay_pulse_cnt++;
            relay_drive_set(1);
        }
    } else {
        relay_drive_set(1);
    }
}

/* restarts connect_countdown */
void connect_restart(void)
{
    connect_step = 0;
    output_relay_en = 0;
    output_permitted = 0;
    if (has_run == 1) {
        connect_countdown = restart_delay;
        if (low_power_starts >= 3) {
            connect_countdown = 1200;
        }
    } else {
        connect_countdown = start_delay;
    }
    if (grid_connected == 0 && batt_state_arm == 0) {
        connect_countdown = 2;
    }
    if (connect_countdown < 2) {
        connect_countdown = 2;
    }
}

/* no caller in the image */
unsigned int num_to_ascii(unsigned int value, int exponent, unsigned int *out)
{
    unsigned long s4;
    unsigned int s12[8];
    unsigned int s15;
    int s16;
    int s17;
    s15 = 0;
    s16 = 0;
    if (value == 0 || (value != 0 && exponent < -6)) {
        *out = 48;
        s15 = 1;
    } else {
        s4 = value;
        for (s17 = 0; s17 < (int)(unsigned int)exponent; s17++) {
            if (s4 <= 9999999) {
                s4 = s4 * 10;
            } else {
                s4 = 0x5F5E0FF;
            }
        }
        while (s4 != 0 || exponent < 0) {
            s17 = s4 % 10;
            s4 = s4 / 10;
            s12[s16] = s17 + 48;
            s16++;
            exponent++;
            if (exponent == 0) {
                s12[s16] = 46;
                s16++;
                if (s4 == 0) {
                    s12[s16] = 48;
                    s16++;
                }
            }
        }
        s15 = 0;
        for (s16--; s16 >= 0; s16--) {
            out[s15] = s12[s16];
            s15++;
        }
    }
    return s15;
}

/* voltage after the relays against the step; fault 0x20000 */
void relay_weld_check(unsigned int closed)
{
    if ((module_h & 8)) {
        fault_clear(FAULT_RELAY);
    } else if ((relay_v_rms < 1600 && closed == 1) || (relay_v_rms > 1600 && closed == 0) || eps_v_rms < 1000) {
        relay_fail_cnt++;
        if (relay_fail_cnt >= 5) {
            fault_set(FAULT_RELAY);
        } else {
            set_run_mode(0);
            set_batt_mode(0);
            stop_trace |= 512;
        }
    }
}

/* clears the change-over detector */
void ups_clear(void)
{
    ups.unused = 0;
    ups.v = 0;
    ups.v_avg = 0;
    ups.state = 0;
    ups.enable = 0;
    ups.active = 0;
}
