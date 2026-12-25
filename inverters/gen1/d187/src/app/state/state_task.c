// cflags: -Ooff
#include <string.h>
#include "F2806x_Device.h"
#include "F2806x_SysCtrl.h"
#include "F2806x_PieCtrl.h"
#include "F2806x_PieVect.h"
#include "F2806x_CpuTimers.h"
#include "F2806x_Sci.h"
#include "F2806x_Adc.h"
#include "F2806x_Gpio.h"
#include "F2806x_EPwm.h"
#include "F2806x_ECap.h"
#include "F2806x_Dma.h"
#include "F2806x_GlobalPrototypes.h"
#include "util.h"
#include "os.h"
#include "sci.h"
#include "init.h"
#include "boot.h"
#include "ram.h"

extern void state0_idle(void);
extern void state1_start(void);
extern void state3_fault(void);
extern void state4_update(void);
extern void state5_grid_pv(void);
extern void state6_grid_batt(void);
extern void state7_eps_pv(void);
extern void state8_eps_batt(void);
extern void state_init(void);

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
