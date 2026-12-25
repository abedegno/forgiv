/* run_state.h: the operating state, the start sequences and watchdogs (state/run_state.c,
   state/connect.c) and the set-up of the peripherals (init/system_init.c) */
#ifndef RUN_STATE_H
#define RUN_STATE_H

/* run_mode (telemetry byte 1), named after the run_modeN function that task0 runs in each */
#define RUN_WAIT   0
#define RUN_ON     1
#define RUN_FAULT  3
#define RUN_UPDATE 4 /* the ARM asks for it in byte 1 of its frame: the firmware update (enter_update) */

/* the argument of the output pin functions, relay_drive_set and the like */
#define PIN_CLEAR  0
#define PIN_SET    1
#define PIN_TOGGLE 2

extern unsigned int var_A71D;                /* only cleared; nothing reads it */
extern unsigned int var_A726;                /* 0 from the start of a change-over, 1 without one; nothing reads it */
extern unsigned int relay_pulse_cnt;         /* pulses given */
extern unsigned int run_enable;              /* conditions to run are met */
extern unsigned int output_permitted;        /* frame byte 9 */
extern unsigned int output_relay_en;         /* output_relay_on allowed */
extern unsigned int power_check_on;          /* task7 sets it after 8 ticks; task3 calls power_down_check when it is 1 */
extern unsigned int connect_step;            /* step of the relay sequence */
extern unsigned int has_run;                 /* 1 after the first start */
extern unsigned int run_mode;                /* frame byte 1: 0 waiting, 1 running, 3 fault, 4 update */
extern unsigned int connect_countdown;       /* telemetry page 0, in half seconds */
extern unsigned int var_A7E4;                /* 0 for the known models, 1 in the other modulation mode; nothing reads it */
extern unsigned int temp_cal_offset;         /* temp_sensor_cal */
extern int temp_cal_slope;                   /* temp_sensor_cal */
/* connect_bad_cnt: connect_tick: passes with the grid outside the connection window (HR79 to HR82), up to 4 */
extern unsigned int connect_bad_cnt;
extern unsigned int connect_good_cnt;        /* connect_tick: passes inside it, up to 4 */
extern unsigned int link_loss_cnt;           /* link_loss_watch: passes with FAULT_ARM_LINK, 120 restart */
extern unsigned int power_check_wait;        /* task7: ticks before power_check_on, 8 */
extern unsigned int update_end_cnt;          /* update_watch: passes with END in update_tail, 10 restart */
extern unsigned int relay_fail_cnt;          /* five set fault 0x20000 */
extern unsigned int bms_present_copy;        /* task0 copies bms_present here; nothing reads it */
extern unsigned int run_pv_ok_last;          /* task0: pv_ok of the pass before */
extern unsigned int power_down_cnt;          /* power_down_check: passes with every source gone */
extern unsigned int run_grid_last;           /* task0: grid_connected of the pass before */
extern unsigned int run_batt_ok_last;        /* task0: batt_ok of the pass before */
extern unsigned int version;                 /* app_header.c: 452 */

void init_system(void);
void adc_setup(void);
void gpio_setup(void);
void rs485_dir_set(unsigned int level);
void relay_drive_set(unsigned int level);
void eps_relay_a_set(unsigned int level);
void eps_relay_b_set(unsigned int level);
void leak_test_set(unsigned int level);
void restart_pin_set(unsigned int level);
void led_set(unsigned int level);
void eps_zero_set(unsigned int level);
void sci_setup(void);
void timer2_init(void);
void ecap_setup(void);
void pwm_setup(void);
void trip_setup_grid(void);
void trip_setup_eps(void);
void temp_sensor_cal(void);
int temp_sensor_read(unsigned int raw);
void run_mode0_wait(void);
void pv1_loop_clear(void);
void pv2_loop_clear(void);
void bus_loop_clear(void);
void eps_loop_clear(void);
void current_loop_clear(void);
void pv_stage_stop(void);
void inv_stage_stop(void);
void pv_stage_restart(void);
void run_mode1_run(void);
void set_run_mode(unsigned int mode);
void run_mode3_fault(void);
void enter_update(void);
void power_down_check(void);
void connect_grid_step(unsigned int step);
void run_start(void);
void connect_eps_step(unsigned int step);
void connect_tick(void);
unsigned int lowest_bit(long word);
void update_watch(void);
void link_loss_watch(void);

#endif
