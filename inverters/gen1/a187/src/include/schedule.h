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
extern uchar discharge_min_soc_now;   /* written, never read */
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
extern ushort forced_state_low_soc_ticks;
extern uchar rtc_init_finished;
extern uchar night_charge_active;
extern ushort night_charge_qual;
extern ushort night_charge_timer; /* passes of the recovery charge, up to HR108 x 120 */

/* functions */
uint bit_reflect(uint value, int bit_count);
void crc32_init(uint *crc);
void crc32_table_init(int polynomial);
void crc32_update(uint *crc, byte *data, int length);
int max3_u32(int first, int second, int third);
void sched_charge_discharge_eval();
void sched_charge_slots_eval();
void sched_discharge_slots_eval();
void sched_export_slots_eval();
int batt_line_resistance_check();
void status_outputs_update();
void scheduler_periodic_update();
void task_schedule();

#endif
