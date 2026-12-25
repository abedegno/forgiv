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

/* The least of thirteen. */
long min13(long first, long v2, long v3, long v4, long v5, long v6, long v7, long v8, long v9, long v10, long v11, long v12, long v13)
{
    long least;
    least = 0;
    least = first;
    if (v2 < least) {
        least = v2;
    }
    if (v3 < least) {
        least = v3;
    }
    if (v4 < least) {
        least = v4;
    }
    if (v5 < least) {
        least = v5;
    }
    if (v6 < least) {
        least = v6;
    }
    if (v7 < least) {
        least = v7;
    }
    if (v8 < least) {
        least = v8;
    }
    if (v9 < least) {
        least = v9;
    }
    if (v10 < least) {
        least = v10;
    }
    if (v11 < least) {
        least = v11;
    }
    if (v12 < least) {
        least = v12;
    }
    if (v13 < least) {
        least = v13;
    }
    return least;
}

/* The largest of three. */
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

/* The middle one of three. */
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

/* value, kept between low and high. */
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

/* gain, or 1024 (a gain of 1) outside 512 to 1536. No caller in the image. */
unsigned int cal_gain_check(unsigned int gain)
{
    if (gain < 512 || gain > 1536) {
        return 1024;
    } else {
        return gain;
    }
}

/* (value * gain + offset) / 1024: the offset is divided too, so callers scale it up. */
unsigned int cal_apply(long offset, int value, unsigned int gain)
{
    unsigned int v;
    v = 0;
    v = ((long)value * gain + offset) / 1024;
    return v;
}

/* value * gain / 1024 + offset: here the offset is not divided. */
long cal_apply_l(long value, unsigned int gain, long offset)
{
    long v;
    v = 0;
    v = (long)gain * value / 1024 + offset;
    return v;
}

/* grid_freq (0.01 Hz) from the median of the last three periods; under 38.00 Hz it is 0.
   PERIOD_LOST is put in for a period that does not come. */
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
    grid_period = PERIOD_LOST;
}

/* eps_freq, the same way from the off-grid period. */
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
    eps_period = PERIOD_LOST;
}

/* Turns freq_shift_on on when the last 10 frequencies spread by more than 0.12 Hz, after 250 passes
   of running on grid. */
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
    if (run_mode == RUN_ON && grid_connected == 1) {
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

/* The square root of sum / count: five Newton steps from an estimate by size. */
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

/* The same for a 64-bit sum. */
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

/* sum / count, 0 for a count of 0. */
unsigned int mean_u(unsigned long sum, unsigned int count)
{
    if (count == 0) {
        return 0;
    } else {
        return (unsigned int)(sum / count);
    }
}

/* The same for a signed sum. */
unsigned int mean_i(long sum, unsigned int count)
{
    if (count == 0) {
        return 0;
    } else {
        return (int)(sum / (long)count);
    }
}

/* adc x ref / 2^13 x gain / 1000. No caller in the image. */
unsigned int scale_adc(unsigned int adc, unsigned int gain, unsigned int ref)
{
    long v;
    v = (long)adc;
    v = (long)(unsigned int)((unsigned long)ref * v >> 13);
    adc = (unsigned long)gain * v / 1000;
    return adc;
}

/* sum / n x ref / 2^13 x gain / 10000. No caller in the image. */
long scale_adc_mean(long sum, unsigned int n, unsigned int gain, unsigned int ref)
{
    long v;
    v = 0;
    if (n == 0 || sum <= 0) {
        return 0;
    } else {
        v = sum;
        v = (unsigned long)v / n;
        v = (unsigned long)ref * v >> 13;
        v = (unsigned long)gain * v / 10000;
        return v;
    }
}

/* Sets bits of fault_word and stops the inverter and the battery (unless a warning already did). */
void fault_set(unsigned long bits)
{
    DINT;
    fault_word |= bits;
    set_run_mode(RUN_FAULT);
    if (warning_any() == 0) {
        set_batt_mode(BATT_IDLE);
    }
    pv1_boost_on = 0;
    pv2_boost_on = 0;
    inv_state = INV_OFF;
    stop_trace |= STOP_FAULT;
    EINT;
}

/* Clears bits of fault_word; does nothing with HR176_KEEP_FAULTS. */
void fault_clear(unsigned long bits)
{
    DINT;
    if ((hr176 & HR176_KEEP_FAULTS) == 0) {
        fault_word &= ~bits;
    }
    EINT;
}

/* 1 when one of the bits is set. */
unsigned int fault_test(unsigned long bits)
{
    if ((fault_word & bits) != 0) {
        return 1;
    } else {
        return 0;
    }
}

/* 1 with any fault. */
unsigned int fault_any(void)
{
    if (fault_word == 0) {
        return 0;
    } else {
        return 1;
    }
}

/* Sets bits of batt_warning and enters BATT_STOPPED. */
void warning_set(long bits)
{
    DINT;
    batt_warning |= bits;
    set_batt_mode(BATT_STOPPED);
    EINT;
}

/* Clears bits of batt_warning; does nothing with HR176_KEEP_FAULTS. */
void warning_clear(long bits)
{
    DINT;
    if ((hr176 & HR176_KEEP_FAULTS) == 0) {
        batt_warning &= ~bits;
    }
    EINT;
}

/* 1 when one of the bits is set. */
unsigned int warning_test(long bits)
{
    if ((bits & (long)batt_warning) != 0) {
        return 1;
    } else {
        return 0;
    }
}

/* 1 with any warning. */
unsigned int warning_any(void)
{
    if (batt_warning == 0) {
        return 0;
    } else {
        return 1;
    }
}

/* Zeroes the inverter's loops and the bus ramp, and turns the bridge off. */
void inv_ctrl_clear(void)
{
    inv_i_active = 0;
    inv_i_max = 200;
    phase_lead = 0;
    bus_ramp_state = BUS_RAMP_OFF;
    bus_ramp_drop = 0;
    bus_ramp_div = 0;
    bus_ramp_done = 0;
    inv_state = INV_OFF;
    bus_loop_clear();
    eps_loop_clear();
    current_loop_clear();
}

/* PV1 boost: duty 0. */
void pv1_boost_off(void)
{
    pv1_duty = 0;
    pv1_duty_last = 0;
    EPwm1Regs.CMPA.half.CMPA = pwm_period << 1;
}

/* PV2 boost: duty 0. */
void pv2_boost_off(void)
{
    pv2_duty = 0;
    pv2_duty_last = 0;
    EPwm1Regs.CMPB = pwm_period << 1;
}

/* Zeroes both PV inputs' loops and turns the boosts off. */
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

/* Drops the output relay. */
void output_relay_off(void)
{
    relay_pulse_cnt = 0;
    relay_drive_set(0);
}

/* Turns the output relay on at its phase for ten grid periods; then epwm3_isr goes on pulsing it. */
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

/* Starts the connection countdown again, in units of 0.5 s: start_delay before the first run,
   restart_delay after it, 1200 (600 s) with low_power_starts at 3 (nothing in the image raises it),
   2 off grid. */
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

/* Writes value x 10^exponent as decimal digits, one character a word, and returns the length. No
   caller in the image. */
unsigned int num_to_ascii(unsigned int value, int exponent, unsigned int *out)
{
    unsigned long rest;
    unsigned int rev[8];
    unsigned int len;
    int i;
    int d;
    len = 0;
    i = 0;
    if (value == 0 || (value != 0 && exponent < -6)) {
        *out = 48;
        len = 1;
    } else {
        rest = value;
        for (d = 0; d < (int)(unsigned int)exponent; d++) {
            if (rest <= 9999999) {
                rest = rest * 10;
            } else {
                rest = 0x5F5E0FF;
            }
        }
        while (rest != 0 || exponent < 0) {
            d = rest % 10;
            rest = rest / 10;
            rev[i] = d + 48;
            i++;
            exponent++;
            if (exponent == 0) {
                rev[i] = 46;
                i++;
                if (rest == 0) {
                    rev[i] = 48;
                    i++;
                }
            }
        }
        len = 0;
        for (i--; i >= 0; i--) {
            out[len] = rev[i];
            len++;
        }
    }
    return len;
}

/* Compares the voltage behind the relays with what the step expects: above 160.0 V closed, below it
   open; an off-grid side under 100.0 V is wrong too. Five wrong results set FAULT_RELAY, each one
   before that stops the start. */
void relay_weld_check(unsigned int closed)
{
    if ((module_h & MODH_NO_RELAY)) {
        fault_clear(FAULT_RELAY);
    } else if ((relay_v_rms < 1600 && closed == 1) || (relay_v_rms > 1600 && closed == 0) || eps_v_rms < 1000) {
        relay_fail_cnt++;
        if (relay_fail_cnt >= 5) {
            fault_set(FAULT_RELAY);
        } else {
            set_run_mode(RUN_WAIT);
            set_batt_mode(BATT_IDLE);
            stop_trace |= STOP_RELAY_CHECK;
        }
    }
}

/* Clears the change-over detector, ups.enable as well. */
void ups_clear(void)
{
    ups.unused = 0;
    ups.v = 0;
    ups.v_avg = 0;
    ups.state = 0;
    ups.enable = 0;
    ups.active = 0;
}
