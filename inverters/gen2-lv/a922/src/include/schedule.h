/* schedule.h: charge and discharge scheduling, the 500 ms tick and CRC-32
   (control/schedule_p1.c, control/schedule_p3.c). The g_ counters belong to sys_tick_1s,
   energy_accumulate and task_schedule.
   name: descriptive (readability step 1). */
#ifndef SCHEDULE_H
#define SCHEDULE_H

#include "ghidra_types.h"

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
extern uchar g_200000EC[];
extern ushort g_200000F4;
extern uchar g_20000106;
extern uchar g_20000107;
extern ushort g_20000108;
extern uchar g_2000010A;
extern uchar g_2000010B;
extern uchar g_2000010C;
extern uchar g_2000010D;
extern ushort g_2000010E;
extern uchar g_20000110;
extern uchar g_20000111;
extern ushort g_20000112;
extern ushort g_20000114;
extern uchar g_200001B6;
extern uchar night_charge_active;
extern ushort night_charge_qual;
extern ushort night_charge_timer; /* passes of the recovery charge, up to HR108 x 120 */

/* functions */
uint bit_reflect(uint value, int bit_count);
void crc32_init(undefined4 *crc);
void crc32_table_init(int polynomial);
void crc32_update(uint *crc, byte *data, int length);
int max3_u32(int first, int second, int third);
void sched_charge_discharge_eval();
void sched_charge_slots_eval();
void sched_discharge_slots_eval();
void sched_export_slots_eval();
void sched_window_value();
void status_outputs_update();
void sys_tick_1s();
void task_schedule();

#endif
