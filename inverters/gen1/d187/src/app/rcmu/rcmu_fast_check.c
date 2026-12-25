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



struct rcmu_fast_check_loc0 { unsigned int r0[4]; float f4; };
/* 3F3461 */
void rcmu_fast_check(void)
{
    struct rcmu_fast_check_loc0 *loc0;
    loc0 = var_D9AE;
    if (var_D9A4 == 1 && var_D9A6 == 1 && var_D9A5 == 1 && var_D9B4 >= 1100 && fabsf(loc0->f4 - var_D9B2) > 0.135f) {
        var_D9C2.all = 1;
    }
    var_CF98.bit.b6 = var_D9C3.bit.b0 | var_D9C2.bit.b0;
}
