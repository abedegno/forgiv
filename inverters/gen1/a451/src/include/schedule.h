/* schedule.h: charge and discharge scheduling, the 500 ms tick and CRC-32
   (comm/crc32_helpers.c, control/scheduler.c). The *_ticks counters belong to
   scheduler_periodic_update, energy_accumulate and task_schedule.
   name: descriptive (readability step 1). */
#ifndef SCHEDULE_H
#define SCHEDULE_H

#include "firmware_types.h"

/* data */
extern uchar charge_active;           /* sent to the DSP: frame byte 4 and page 0 */
extern uchar charge_status;           /* DSP frame byte 2 (IR14) */
extern uint crc32_table[256];         /* never built (crc32_table_init is dead): all zero */
extern uchar discharge_active;        /* sent to the DSP: frame byte 4 and page 0 */
extern uchar discharge_min_soc_now;   /* stop SOC of the eco discharge */
extern uchar battery_power_mode_now;  /* page 0 */
extern ushort sched_charge_hhmm;      /* the clock as HHMM, one copy per slot function */
extern ushort sched_discharge_hhmm;
extern uchar discharge_slot_1_active;
extern uchar discharge_slot_2_active;
extern ushort sched_export_hhmm;
extern uchar export_slot_1_active;
extern uchar export_slot_2_active;
extern uchar energy_day_changed[];
extern ushort energy_save_ticks;
extern uchar energy_new_day; /* set at a new day, never read */
extern uchar energy_new_day_2; /* cleared at a new day, never read */
extern uchar fault_recovery_ticks;
extern uchar dsp_command_hold_ticks;
extern ushort periodic_save_ticks;
extern uchar rtc_write_wait_ticks;
extern uchar usb_reset_wait_ticks;
extern uchar rtc_poll_phase;
extern uchar status_output_start_ticks;
extern uchar rtc_init_retries;
extern uchar bms_update_start_ticks;
extern ushort bms_hr3_request_ticks;
extern uchar phase_power_limit; /* phase_balance_limit: %, sent on page 0 */
extern ushort phase_balance_ticks;
extern ushort phase_data_age_ticks;
extern uchar phase_poll_due;
extern ushort phase_power_hi; /* HR170, until HR171 completes the 32-bit power */
extern uchar phase_rx_step;   /* 1 after HR169, 2 after HR170, 0 after HR171 */
extern uchar phase_rx_count;
extern uchar phase1_fault;
extern uchar phase2_fault;
extern uchar phase3_fault;
extern uint phase1_power;
extern uint phase2_power;
extern uint phase3_power;
extern uchar rtc_init_finished;
extern ushort charge_target_hhmm;  /* charge_target_window_eval's copy of the clock */
extern ushort soc_zero_ticks;
extern ushort soc_zero_charge;     /* 1 turns charge_active on: a lithium pack at SOC 0 */
extern ushort night_window_ticks;
extern ushort night_window_charge; /* written, never read */
extern uchar night_window_unused;  /* cleared, never read */
extern uchar eco_discharge_state;  /* batt_night_recovery_charge: discharge_active outside the slots */
extern ushort eco_discharge_on_ticks;
extern ushort eco_discharge_off_ticks;
extern uchar night_charge_active;
extern ushort night_charge_qual;
extern ushort night_charge_timer; /* passes of the recovery charge, up to HR108 x 120 */

/* functions */
uint bit_reflect(uint value, int bit_count);
void crc32_init(uint *crc);
void crc32_table_init(int polynomial);
void crc32_update(uint *crc, byte *data, int length);
uint max3_u32(uint first, ushort second, ushort third);
void phase_balance_limit();
void charge_target_window_eval();
void sched_charge_discharge_eval();
void sched_charge_slots_eval();
void sched_discharge_slots_eval();
void sched_export_slots_eval();
int batt_line_resistance_check();
void status_outputs_update();
void scheduler_periodic_update();
void task_schedule();

#endif
