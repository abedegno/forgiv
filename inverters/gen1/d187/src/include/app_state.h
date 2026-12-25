/* app_state.h: the operating state and the fault words */
#ifndef APP_STATE_H
#define APP_STATE_H

#include "F2806x_Device.h"
#include "util.h"

struct power_limits_t {
    unsigned int precharge_step;
    unsigned int grid_start_done;
    float lim_soft_start;
    float lim_over_freq;
    float lim_volt_watt;
    float lim_spare;
    float lim_temp;
    float lim_dc_side;
    float lim_export;
    float x10;
    float out_power_limit;
    float lim_by_q;
    float lim_active_rate;
    float rate_limit_prev;
}; /* 0xCF9A, 26 words */
extern struct power_limits_t power_limits;

struct fault_words_t {
    union bits16_u fault_grid1;
    union bits16_u fault_grid2;
    union bits16_u fault_eps;
    union bits16_u fault_batt;
    union bits16_u fault_pv;
    union bits16_u fault_stop1;
    union bits16_u fault_stop2;
    union bits16_u batt_blocks;
}; /* 0xCF92, 8 words */
extern struct fault_words_t fault_words;

/* a 32-bit word read bit by bit */
union bits32_u { unsigned long all; struct { unsigned int b0:1; unsigned int b1:1; unsigned int b2:1; unsigned int b3:1; unsigned int b4:1; unsigned int b5:1; unsigned int b6:1; unsigned int b7:1; unsigned int b8:1; unsigned int b9:1; unsigned int b10:1; unsigned int b11:1; unsigned int b12:1; unsigned int b13:1; unsigned int b14:1; unsigned int b15:1; unsigned int b16:1; unsigned int b17:1; unsigned int b18:1; unsigned int b19:1; unsigned int b20:1; unsigned int b21:1; unsigned int b22:1; unsigned int b23:1; unsigned int b24:1; unsigned int b25:1; unsigned int b26:1; unsigned int b27:1; unsigned int b28:1; unsigned int b29:1; unsigned int b30:1; unsigned int b31:1; } bit; };

extern unsigned int soft_start_step;
extern unsigned int soft_start_duty;
extern unsigned int idle_wait_count;
extern unsigned int hw_version_pins;
extern unsigned int precharge_cmp;
extern unsigned int idle_cal_wait_count;
extern unsigned int soft_start_timeout;
extern union bits16_u state_flags;
extern unsigned int op_state;
extern unsigned int soft_start_state;

/* app_init.c */
void app_vars_init(void);
void app_init(void);
void arm_run_mode_set(unsigned int a1);
unsigned int run_mode_req_get(void);

/* op_states.c */
void state0_idle(void);
void state1_start(void);
void state5_grid_pv(void);
void state6_grid_batt(void);
void state7_eps_pv(void);
void state8_eps_batt(void);
void state3_fault(void);
void state4_update(void);
void converters_stop(void);
unsigned int start_grid_pv(void);
unsigned int start_grid_batt(void);
unsigned int start_eps_pv(void);
unsigned int start_eps_batt(void);
void state_init(void);
void relay_test_step(void);
void pv_boost_precharge(void);
unsigned int grid_in_range(void);
unsigned int has_pv_fault(void);
unsigned int has_grid_fault(void);
unsigned int has_stop_fault(void);
unsigned int has_fast_fault(void);
unsigned int has_eps_fault(void);
unsigned int has_batt_fault(void);
void set_grid_fault_flag(unsigned int a1);
void set_pv_fault_flag(unsigned int a1);
unsigned int soft_start(void);
void relay_test_abort(void);

/* state_task.c */
void task0_state_machine(void);

#endif
