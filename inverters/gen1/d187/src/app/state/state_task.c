// cflags: -Ooff
#include "app.h"

/* 3EE70D */
void task0_state_machine(void)
{
    state_init();
    for (;;) {
        switch (var_CF90) {
        case 0:
            state0_idle();
            break;
        case 1:
            state1_start();
            break;
        case 5:
            state5_grid_pv();
            break;
        case 6:
            state6_grid_batt();
            break;
        case 7:
            state7_eps_pv();
            break;
        case 8:
            state8_eps_batt();
            break;
        case 3:
            state3_fault();
            break;
        case 4:
            state4_update();
            break;
        default:
            state0_idle();
            break;
        }
    }
}
