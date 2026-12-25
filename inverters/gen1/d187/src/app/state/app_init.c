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

extern void arm_run_mode_set(unsigned int);
extern unsigned int run_mode_req_get(void);

/* 3EFCBC */
void app_vars_init(void)
{
    ring_reset(0, 150);
    ring_reset(1, 150);
    var_C012 = 0;
    var_C013 = 0;
    var_C014 = 0;
    var_D721 = 0;
    var_D729 = 0;
    var_D34E.all &= 65532;
    var_C23C = 1;
    var_D08E = 3800.0f;
}

/* 3EFD75 */
void app_init(void)
{
    inv_off();
    relay_test_abort();
    app_vars_init();
    settings_defaults();
    init_defaults();
    rcmu_init();
}

/* 3F016B */
void arm_run_mode_set(unsigned int a1)
{
    var_D72B = a1;
}

/* 3F0172 */
unsigned int run_mode_req_get(void)
{
    return var_D72A;
}
