/* meas.h: measurements. The interrupts add up samples: xxx_smp is the ADC result less its zero, xxx_adc
   the scaled sample, xxx_sum the running sum, xxx_done the sum of the last full period, xxx_zero
   the zero found at start. task1 and task3 make the values without a suffix of them. Units: 0.1 V
   (battery 0.01 V), 0.01 A, 0.1 W, 0.01 Hz */
#ifndef MEAS_H
#define MEAS_H

extern unsigned int grid_period_ok_cnt;      /* good periods in a row, up to 10 */
extern unsigned int adc_zero_ready;          /* ADC zero offsets measured */
extern unsigned int grid_i_rms;              /* telemetry page 1 */
extern unsigned int eps_freq;                /* telemetry page 1 */
extern unsigned int relay_v_rms;             /* voltage on ADC channel 6, tested by relay_weld_check */
extern unsigned int eps_v_rms;               /* telemetry page 1 */
extern unsigned int grid_freq;               /* telemetry page 1 */
extern unsigned int grid_v_rms;              /* telemetry page 1 */
extern unsigned int grid_v_peak;             /* mean of samples around the peak */
extern unsigned int pv1_i;                   /* telemetry page 0 */
extern unsigned int bus_v;                   /* telemetry page 1 */
extern int dcdc_i;                           /* converter current */
extern int batt_p_now;                       /* battery power before averaging */
extern int batt_i;                           /* telemetry page 0 */
extern unsigned int pv2_i;                   /* telemetry page 0 */
extern int batt_p;                           /* telemetry page 0 */
extern unsigned int pv2_i_raw;               /* before calibration */
extern unsigned int pv1_i_raw;               /* before calibration */
extern unsigned int hv_v;                    /* telemetry page 1: high bus voltage */
extern unsigned int pv2_v;                   /* telemetry page 0 */
extern unsigned int batt_v;                  /* telemetry page 0 */
extern unsigned int grid_v_10min;            /* mean of the 200 entries of grid_v_hist, compared with v10min_limit (HR83) */
extern unsigned int pv1_v;                   /* telemetry page 0 */
extern int iso_samples;                      /* 1152 */
extern unsigned int grid_samples;            /* samples in the last period */
extern int peak_samples;                     /* samples of grid_v_peak */
extern unsigned int dc_samples;              /* samples in the last half period */
extern unsigned int pv2_i_zero;              /* ADC zero */
extern int dci_mean;                         /* DC injection */
extern unsigned int dci_zero;                /* ADC zero */
extern unsigned int relay_v_zero;            /* ADC zero */
extern unsigned int pv1_i_zero;              /* ADC zero */
extern unsigned int dcdc_i_zero;             /* ADC zero */
extern int leak_rms;                         /* telemetry page 3 */
extern int leak_mean;                        /* corrected */
extern unsigned int leak_rms_raw;            /* leakage current */
extern unsigned int inv_i_zero;              /* ADC zero */
extern unsigned int clock_trim;              /* 1024 */
extern unsigned int eps_v_zero;              /* ADC zero */
extern unsigned int grid_v_zero;             /* ADC zero */
extern unsigned int leak_mean_raw;           /* leakage current, mean */
extern unsigned int iso_adc;                 /* insulation test reading */
extern unsigned int load_percent;            /* telemetry page 0 byte 17, as D187 sends there */
extern unsigned int load_percent_5k;         /* load against 5 kW */
extern unsigned int power_avg_cnt;           /* task1: passes in inv_p_avg_sum and inv_s_avg_sum, 50 for a mean */
extern int pv_p_avg_cnt;                     /* passes in pv1_p_avg_sum and pv2_p_avg_sum, at most 100; task7 takes the mean */
extern long pv2_p_now;                       /* PV2 power */
extern long grid_v_sq_done;                  /* sum of the last period */
extern unsigned long adc_zero_cnt;           /* 768 samples */
extern long pv2_i_sq_done;                   /* sum of the last period */
extern long dcdc_i_done;                     /* sum of the last period */
extern long pv1_i_sq_done;                   /* sum of the last period */
extern long inv_p_now;                       /* inverter power before averaging */
extern long relay_v_sq_done;                 /* sum of the last period */
extern long eps_v_sq_done;                   /* sum of the last period */
extern long pv1_p_now;                       /* PV1 power */
extern long inv_p_done;                      /* sum of the last period */
extern long leak_done;                       /* sum of the last period */
extern long bus_v_done;                      /* sum of the last half period */
extern long pv2_v_done;                      /* sum of the last half period */
extern long hv_v_done;                       /* sum of the last half period */
extern long pv1_v_done;                      /* sum of the last half period */
extern long grid_v_peak_done;                /* sum of the last period */
extern long dcdc_p;                          /* hv_v times dcdc_i */
extern long batt_v_done;                     /* sum of the last half period */
extern unsigned long pv1_p;                  /* telemetry page 0 */
extern unsigned long pv2_p;                  /* telemetry page 2 */
extern unsigned long apparent_p;             /* telemetry page 1 */
extern long inverter_p;                      /* telemetry page 1 */
extern long inv_p_avg_sum;                   /* task1: sum of inv_p_now for inverter_p */
extern unsigned long reactive_p;             /* telemetry page 2 byte 17 */
extern long inv_q_now;                       /* reactive power before averaging */
extern unsigned long inv_s_now;              /* apparent power before averaging */
extern unsigned long eps_period_med;         /* eps_freq_update: median of eps_period_hist, 90 MHz counts */
extern unsigned long grid_period_med;        /* grid_freq_update: median of grid_period_hist, 90 MHz counts */
extern unsigned long inv_s_avg_sum;          /* task1: sum of inv_s_now for apparent_p */
extern long pv1_p_avg_sum;                   /* task3 adds pv1_p_now; task7 makes pv1_p of it */
extern long dci_done;                        /* sum of the last period; grid_period_isr sets it to 0 */
extern long iso_done;                        /* sum of 1152 samples */
extern long grid_period;                     /* 90 MHz counts */
extern long eps_period;                      /* 90 MHz counts */
extern long pv2_p_avg_sum;                   /* task3 adds pv2_p_now; task7 makes pv2_p of it */
extern unsigned long long leak_sq_done;      /* sum of the last period */
extern unsigned long long inv_i_sq_done;     /* sum of the last period */
extern long grid_period_ext[];               /* [0] shortest and [9] longest period */
extern unsigned int leak_adc;                /* ADC channel 9 */
extern int i_sign;                           /* sign of inv_i_peak */
extern unsigned int peak_sample_cnt;         /* samples summed */
extern unsigned int ecap2_ovf_cnt;           /* ecap2_isr: capture overflows since the last edge, at most 1 */
extern unsigned int ecap1_ovf_cnt;           /* grid_period_isr: capture overflows since the last edge, at most 1 */
extern unsigned int sample_cnt;              /* samples summed */
extern int pv2_i_smp;                        /* ADC channel 3 in epwm3_isr */
extern int dcdc_i_smp;                       /* ADC channel 15 in epwm3_isr */
extern int pv1_i_smp;                        /* ADC channel 2 in epwm3_isr */
extern int dci_trim;                         /* taken from the current reference */
extern int dci_adc;                          /* DC injection */
extern int inv_i_smp2;                       /* ADC channel 7 in control_isr */
extern int pv1_i_avg;                        /* mean of two samples */
extern int dcdc_i_smp2;                      /* ADC channel 15 in control_isr */
extern int pv1_i_smp2;                       /* ADC channel 2 in control_isr */
extern int pv2_i_smp2;                       /* ADC channel 3 in control_isr */
extern int eps_v_smp;                        /* ADC channel 11 */
extern unsigned int bus_v_smp;               /* ADC channel 5 */
extern int grid_v_smp;                       /* ADC channel 10 */
extern int relay_v_smp;                      /* ADC channel 6 */
extern int batt_v_smp;                       /* ADC channel 14 */
extern int dci_smp;                          /* ADC channel 8 */
extern unsigned int hv_v_smp;                /* ADC channel 12 */
extern unsigned int pv1_v_smp;               /* ADC channel 0 */
extern unsigned int pv2_v_smp;               /* ADC channel 1 */
extern int pv1_i_adc;                        /* amperes times a hundred */
extern int pv2_i_adc;                        /* amperes times a hundred */
extern unsigned int batt_v_adc;              /* volts times a hundred */
extern unsigned int pv2_v_adc;               /* volts times ten */
extern unsigned int hv_v_adc;                /* volts times ten */
extern int eps_v_adc;                        /* volts times ten */
extern int relay_v_adc;                      /* volts times ten */
extern int grid_v_adc;                       /* volts times ten */
extern int dcdc_i_adc;                       /* amperes times a hundred */
extern int inv_i_adc;                        /* amperes times a hundred */
extern int inv_i_smp;                        /* ADC channel 7 in epwm3_isr */
extern unsigned int iso_sample;              /* ADC channel 4 */
extern int inv_i_avg;                        /* mean of two samples */
extern int pv2_i_avg;                        /* mean of two samples */
extern int dcdc_i_avg;                       /* mean of two samples */
extern unsigned int bus_v_adc;               /* volts times ten */
extern unsigned int pv1_v_adc;               /* volts times ten */
extern unsigned int dc_sample_cnt;           /* samples summed */
extern unsigned int iso_sample_cnt;          /* up to 1152 */
extern long inv_i_zero_sum;                  /* 768 samples */
extern long grid_v_zero_sum;                 /* 768 samples */
extern long dci_zero_sum;                    /* 768 samples */
extern long dcdc_i_zero_sum;                 /* 768 samples */
extern long eps_v_zero_sum;                  /* 768 samples */
extern long relay_v_zero_sum;                /* 768 samples */
extern long pv1_i_zero_sum;                  /* 768 samples */
extern long pv2_i_zero_sum;                  /* 768 samples */
extern unsigned long adc_zero_wait;          /* passes before the zero offsets are taken */
extern long bus_v_sum;                       /* sum */
extern long pv1_v_sum;                       /* sum */
extern unsigned long dci_trim_div;           /* 57616 passes a step */
extern long leak_sum;                        /* sum */
extern long iso_sum;                         /* sum */
extern long grid_v_sq_sum;                   /* sum of squares */
extern long grid_v_peak_sum;                 /* sum */
extern long dci_sum;                         /* sum */
extern long ecap1_last;                      /* grid_period_isr: capture time of the edge before */
extern long inv_p_sum;                       /* sum of voltage times current */
extern long eps_v_sq_sum;                    /* sum of squares */
extern long relay_v_sq_sum;                  /* sum of squares */
extern long pv1_i_sq_sum;                    /* sum of squares */
extern long hv_v_sum;                        /* sum */
extern long batt_v_sum;                      /* sum */
extern long pv2_v_sum;                       /* sum */
extern long ecap2_last;                      /* ecap2_isr: capture time of the edge before */
extern long dcdc_i_sum;                      /* sum */
extern long pv2_i_sq_sum;                    /* sum of squares */
extern unsigned long long inv_i_sq_sum;      /* sum of squares */
extern unsigned long long leak_sq_sum;       /* sum of squares */

#endif
