/* faults.h: the fault and warning words, the traces that say why the inverter stopped, and the
   functions that set and clear them (util.c) */
#ifndef FAULTS_H
#define FAULTS_H

/* bits of fault_word (telemetry bytes 3 to 6), named after the check that sets each. Bits 6 to 11
   come from the ARM (task4). */
#define FAULT_OVERLOAD     8          /* task2, bus_v_check */
#define FAULT_RELAY        0x20000    /* relay_weld_check */
#define FAULT_LEAK_TEST    0x80000    /* leak_check, the self test */
#define FAULT_SENSOR       0x100000   /* dci_check: zero of a current sensor, or 3 DC injection faults */
#define FAULT_ARM_LINK     0x200000   /* task4 */
#define FAULT_BUS_V        0x400000   /* bus_v_check, control_isr */
#define FAULT_GRID_LOST    0x1000000  /* only cleared (grid_voltage_check); nothing sets it */
#define FAULT_ISOLATION    0x2000000  /* iso_test_pv1, iso_test_pv2 */
#define FAULT_LEAK         0x4000000  /* leak_check */
#define FAULT_DCI          0x8000000  /* dci_check */
#define FAULT_PV_V         0x10000000 /* pv_over_v_check */
#define FAULT_GRID_V       0x20000000 /* grid_voltage_check */
#define FAULT_GRID_F       0x40000000 /* grid_freq_check */
#define FAULT_HEATSINK     0x80000000 /* heatsink_protect */
#define FAULT_DSP_BITS     0xFFFFF03F /* the bits that task4 keeps when it takes the ARM's */

/* bits of batt_warning (telemetry byte 8); the high byte is the BMS alarm word */
#define WARN_BATT_V        2   /* batt_over_v_check, control_isr */
#define WARN_BMS_STATUS    8   /* task2: the low two bits of the BMS status are 0 */
#define WARN_BATT_TEMP     64  /* batt_temp_check */
#define WARN_CHARGER_TEMP  128 /* charger_temp_check */

/* bits of stop_trace, named after the place that sets each. No telemetry page has it; the ARM can
   read it with peek_addr. */
#define STOP_CAL_CHANGE    1      /* task2: batt_cal_request changed */
#define STOP_FAULT         2      /* fault_set */
#define STOP_BUS_HIGH      8      /* control_isr: bus voltage high in a forced charge */
#define STOP_BUS_OVER_V    16     /* control_isr: bus over-voltage */
#define STOP_GRID_START    32     /* connect_tick: a step of the start on grid; not a stop */
#define STOP_SOURCE_CHANGE 64     /* task0: one of the three changes below */
#define STOP_NOT_ENABLED   128    /* task0: the conditions to run are not met */
#define STOP_RESTART_PIN   256    /* restart_pin_set */
#define STOP_RELAY_CHECK   512    /* relay_weld_check */
#define STOP_BUS_LOW_START 1024   /* connect_grid_step: bus voltage low at the start */
#define STOP_BUS_SAG       2048   /* bus_v_check */
#define STOP_GRID_CHANGE   0x1000 /* task0: grid_connected */
#define STOP_BATT_CHANGE   0x2000 /* task0: batt_ok */
#define STOP_PV_CHANGE     0x4000 /* task0: pv_ok */
#define STOP_GRID_LOST     0x8000 /* grid_voltage_check */

/* bits of overload_trace: which limit set FAULT_OVERLOAD (task2; the first is bus_v_check) */
#define OVL_BUS_SAG 1
#define OVL_200     2 /* 200 % of discharge_p_ref, or the off-grid output below 170.0 V */
#define OVL_150     4
#define OVL_110     8

extern unsigned int overload_trace;          /* which overload rule fired */
extern unsigned int stop_trace;              /* one bit for each reason to stop */
extern unsigned int batt_warning;            /* low byte of the warning word (IR57) */
extern unsigned int fault_code;              /* telemetry page 3 byte 13 */
extern unsigned int leak_at_fault;           /* telemetry page 3 */
extern unsigned int iso_at_fault;            /* telemetry page 3 */
extern unsigned int temp_at_fault;           /* telemetry page 3 */
extern unsigned int dci_at_fault;            /* telemetry page 3 */
extern unsigned int grid_v_at_fault;         /* telemetry page 3 */
extern unsigned int pv_v_at_fault;           /* telemetry page 3 */
extern unsigned int grid_freq_at_fault;      /* telemetry page 3 */
extern unsigned long fault_word;             /* frame bytes 3 to 6 */

void fault_set(unsigned long bits);
void fault_clear(unsigned long bits);
unsigned int fault_test(unsigned long bits);
unsigned int fault_any(void);
unsigned int warning_test(long bits);
unsigned int warning_any(void);

#endif
