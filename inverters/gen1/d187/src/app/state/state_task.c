// cflags: -Ooff
#include "app.h"

/* Task 0, the state machine: each state's function returns when op_state has changed. */
void task0_state_machine(void)
{
    state_init();
    for (;;) {
        switch (op_state) {
        case OP_IDLE:
            state0_idle();
            break;
        case OP_START:
            state1_start();
            break;
        case OP_GRID_PV:
            state5_grid_pv();
            break;
        case OP_GRID_BATT:
            state6_grid_batt();
            break;
        case OP_EPS_PV:
            state7_eps_pv();
            break;
        case OP_EPS_BATT:
            state8_eps_batt();
            break;
        case OP_FAULT:
            state3_fault();
            break;
        case OP_UPDATE:
            state4_update();
            break;
        default:
            state0_idle();
            break;
        }
    }
}
