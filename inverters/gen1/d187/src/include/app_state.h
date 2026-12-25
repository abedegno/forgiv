/* app_state.h: the operating state and the fault words */
#ifndef APP_STATE_H
#define APP_STATE_H

#include "F2806x_Device.h"
#include "util.h"

/* The operating states (op_state), from task0_state_machine, which calls one function for each.
   There is no state 2. The same numbers are the run mode asked for (run_mode_req, select_state)
   and the ARM's run command 4 (arm_run_command); conv_mode holds one of the last four, or 0. */
#define OP_IDLE      0
#define OP_START     1 /* the start sequence of the mode asked for */
#define OP_FAULT     3
#define OP_UPDATE    4 /* firmware update: ends in the boot loader */
#define OP_GRID_PV   5 /* on the grid, with PV */
#define OP_GRID_BATT 6 /* on the grid, battery only */
#define OP_EPS_PV    7 /* off the grid, with PV */
#define OP_EPS_BATT  8 /* off the grid, battery only */
#define CONV_OFF     0 /* conv_mode: the DC/DC stage is off */

/* The battery soft start (soft_start_state), from soft_start; and soft_start_phase, which tells
   iso_dcdc_pwm to drive the isolated stage: it does so in SSP_RAMP and SSP_DONE. */
#define SS_OFF    0
#define SS_ARMED  1
#define SS_RAMP   2 /* the duty rises until hv_v is near 5.5 x batt_v */
#define SS_DONE   3
#define SSP_OFF   0
#define SSP_ARMED 2
#define SSP_RAMP  4
#define SSP_DONE  50

/* The bus rise from PV (power_limits.precharge_step), from pv_boost_precharge and control_isr */
#define PRECHARGE_START 0
#define PRECHARGE_BOOST 1 /* the boost duty rises */
#define PRECHARGE_READY 2 /* bus voltage near its reference */
#define PRECHARGE_RUN   3 /* control_isr has taken over: pv1_ctrl and pv2_ctrl run */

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

/* Grid faults. has_grid_fault counts the high byte only, has_fast_fault the low byte; task 3
   clears the low byte when it asks for an MPPT rescan. */
union fault_grid1_u {
    Uint16 all;
    struct {
        Uint16 rsvd1 : 3;
        Uint16 b3 : 1; /* read and cleared, set nowhere: while set, pv1_ctrl and pv2_ctrl do not run */
        Uint16 tz_trip : 1; /* b4: tz_trip_isr: the hardware trip zone fired */
        Uint16 rsvd2 : 7;
        Uint16 grid_volt : 1; /* b12: the grid voltage left its limits */
        Uint16 rsvd3 : 2;
        Uint16 grid_freq : 1; /* b15: the grid frequency left its limits */
    } bit;
    struct word_bytes byte;
};

/* Grid faults, both bytes counted by has_grid_fault. */
union fault_grid2_u {
    Uint16 all;
    struct {
        Uint16 rsvd1 : 15;
        Uint16 grid_lost : 1; /* b15: no zero crossings; set at start-up until the grid is measured */
    } bit;
    struct word_bytes byte;
};
/* masks where the code tests the whole word; the bit form compiles to other instructions */
#define FG2_GRID_LOST_M 0x8000

/* EPS faults: has_eps_fault counts the high byte. A low byte would count as a grid fault, but no
   code sets one. */
union fault_eps_u {
    Uint16 all;
    struct {
        Uint16 rsvd1 : 8;
        Uint16 eps_under_v : 1; /* b8: eps_output_check: the EPS output voltage is low */
        Uint16 rsvd2 : 2;
        Uint16 eps_bus_low : 1; /* b11: eps_bus_voltage_check: the DC bus is too low for the EPS output */
        Uint16 eps_overload : 1; /* b12: eps_output_check */
        Uint16 eps_over_v : 1; /* b13: eps_output_check: the EPS output voltage is high */
        Uint16 rsvd3 : 2;
    } bit;
    struct word_bytes byte;
};

/* Battery faults: any bit makes has_batt_fault true, which withdraws the DC/DC soft start. */
union fault_batt_u {
    Uint16 all;
    struct {
        Uint16 rsvd1 : 1;
        Uint16 v_mismatch : 1; /* b1: measured and BMS voltages over 5.0 V apart; without a BMS, under 20.0 V */
        Uint16 under_v : 1; /* b2: under the low limit; set at start-up */
        Uint16 cal_end : 1; /* b3: the calibration request ended; cleared by a timer */
        Uint16 dcdc_ratio : 1; /* b4: the DC/DC high side does not follow the battery voltage */
        Uint16 start_or_hv_ov : 1; /* b5: the soft start timed out, or fast_fault_check saw hv_v over 400.0 V */
        Uint16 over_v : 1; /* b6: over the high limit */
        Uint16 rsvd2 : 1;
        Uint16 bms_alarm : 1; /* b8: one of BMS alarm_flags b0, b3, b5, b8 and b12, which nothing sets */
        Uint16 bms_lost : 1; /* b9: no good BMS reply for too long */
        Uint16 rsvd3 : 5;
        Uint16 hr19_or_window : 1; /* b15: BMS HR19 bit 4, or sched_window 3 (HR318) */
    } bit;
    struct word_bytes byte;
};
#define FB_V_MISMATCH_M 0x2
#define FB_BMS_LOST_M 0x200

/* PV faults. */
union fault_pv_u {
    Uint16 all;
    struct {
        Uint16 rsvd1 : 5;
        Uint16 no_pv : 1; /* b5: both inputs under the start voltage; set at start-up */
        Uint16 rsvd2 : 10;
    } bit;
    struct word_bytes byte;
};

/* Stop faults: any bit makes has_stop_fault true and sends the state machine to OP_FAULT. */
union fault_stop1_u {
    Uint16 all;
    struct {
        Uint16 dci : 1; /* b0: dci_control: DC injection into the grid */
        Uint16 insulation : 1; /* b1: pv_iso_check: the insulation test failed */
        Uint16 ntc_temp : 1; /* b2: cannot be set: the check compares a constant */
        Uint16 bus_ov : 1; /* b3: bus_voltage_check: DC bus over-voltage */
        Uint16 pv_ov : 1; /* b4: PV over-voltage */
        Uint16 rsvd1 : 1;
        Uint16 charger_ot : 1; /* b6: charger over-temperature */
        Uint16 heatsink_ot : 1; /* b7: heatsink over-temperature */
        Uint16 eps_short : 1; /* b8: eps_output_check: low EPS voltage with a high current */
        Uint16 autotest_failed : 1; /* b9: arm_link_frame: the auto test ended in result 3 or 4 */
        Uint16 no_rating : 1; /* b10: the ARM sent an unknown rating code */
        Uint16 relay_test : 1; /* b11: relay_test_check: the fifth failed relay test */
        Uint16 rsvd2 : 2;
        Uint16 pv1_short : 1; /* b14: PV1 low voltage with a high current */
        Uint16 pv2_short : 1; /* b15: PV2 low voltage with a high current */
    } bit;
    struct word_bytes byte;
};

/* Stop faults in the low byte (has_stop_fault). The high byte makes select_state request run
   mode 3 (OP_FAULT). */
union fault_stop2_u {
    Uint16 all;
    struct {
        Uint16 rsvd1 : 2;
        Uint16 arm_link_lost : 1; /* b2: 300 passes without a good ARM frame; set at start-up */
        Uint16 rsvd2 : 3;
        Uint16 residual_current : 1; /* b6: rcmu_fast_check: the residual current monitor tripped */
        Uint16 rsvd3 : 1;
        Uint16 arm_aux_link : 1; /* b8: ARM frame byte 2 bit 2: the ARM's fault flag 0x40 (FAULT_AUX_LINK in A187) */
        Uint16 arm_flag_100 : 1; /* b9: ARM frame byte 2 bit 4: the ARM's fault flag 0x100, set only by dead code in A187 */
        Uint16 rsvd4 : 6;
    } bit;
    struct word_bytes byte;
};
#define FS2_ARM_LINK_LOST_M 0x4

/* What the battery power command may not do. Not a fault word. */
union batt_blocks_u {
    Uint16 all;
    struct {
        Uint16 rsvd1 : 2;
        Uint16 meter_lost : 1; /* b2: ARM page 4 byte 28: the meter does not answer (meter_link_state in A187) */
        Uint16 rsvd2 : 4;
        Uint16 overload : 1; /* b7: output over the rating: the EPS output or the grid output */
        Uint16 batt_full : 1; /* b8: soc_floor: no charging */
        Uint16 force_charge : 1; /* b9: soc_floor: SoC at the floor, charge with at least 300 W */
        Uint16 status2_b11 : 1; /* b10: follows BMS status2 b11, which nothing sets; no reader but the ARM frame */
        Uint16 no_discharge : 1; /* b11: soc_floor: SoC near the floor */
        Uint16 rsvd3 : 4;
    } bit;
    struct word_bytes byte;
};

/* Flags of the state machine and the measuring tasks. */
union state_flags_u {
    Uint16 all;
    struct {
        Uint16 grid_fault : 1; /* b0: task 3: a grid fault is present */
        Uint16 pv_fault : 1; /* b1: task 3: a PV fault is present */
        Uint16 rsvd1 : 1;
        Uint16 relay_test_done : 1; /* b3: the relay test ran to its end */
        Uint16 check_relay_closed : 1; /* b4: relay_test_check: the inverter and grid voltages must agree */
        Uint16 check_relay_open : 1; /* b5: relay_test_check: inverter side at most 160.0 V, EPS side at least 160.0 V */
        Uint16 iso_offset_on : 1; /* b6: grid over 120.0 V: a fixed offset is taken off iso_level, and pv_iso_check
                                   uses its second formula */
        Uint16 rsvd2 : 1;
        Uint16 grid_lost : 1; /* b8: grid_loss_watchdog: no grid cycles */
        Uint16 rsvd3 : 3;
        Uint16 bridge_start_eps : 1; /* b12: tells control_isr to switch the bridge on, from states 7 and 8 */
        Uint16 bridge_start_grid : 1; /* b13: the same, from states 5 and 6 */
        Uint16 rsvd4 : 1;
        Uint16 bridge_test : 1; /* b15: control_isr drives the bridge from the grid voltage; only ever cleared */
    } bit;
    struct word_bytes byte;
};

struct fault_words_t {
    union fault_grid1_u fault_grid1;
    union fault_grid2_u fault_grid2;
    union fault_eps_u fault_eps;
    union fault_batt_u fault_batt;
    union fault_pv_u fault_pv;
    union fault_stop1_u fault_stop1;
    union fault_stop2_u fault_stop2;
    union batt_blocks_u batt_blocks;
}; /* 0xCF92, 8 words */
extern struct fault_words_t fault_words;

extern unsigned int soft_start_step;
extern unsigned int soft_start_duty;
extern unsigned int idle_wait_count;
extern unsigned int hw_version_pins;
extern unsigned int precharge_cmp;
extern unsigned int idle_cal_wait_count;
extern unsigned int soft_start_timeout;
extern union state_flags_u state_flags;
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
