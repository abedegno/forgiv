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

extern void eps_vctl_init(void);

/* 3F0199 */
void eps_vctl_init(void)
{
    unsigned int loc1;
    var_CB50 = 0.0f;
    var_CB60 = 0.0f;
    var_CB5E = 0.0f;
    var_CB5C = 0.0f;
    var_CB72 = 0.0f;
    var_CB70 = 0.0f;
    var_CB6E = 0.0f;
    var_CB7C = 0.0f;
    var_C750 = 0.0f;
    var_CB78 = 0.0f;
    var_CB7A = 0.0f;
    var_CB7E = 0.0f;
    var_C760 = 0.78f;
    var_C762 = 0.16f;
    var_C75E = 0.5f;
    var_C75A = 30.0f;
    var_C75C = -30.0f;
    var_CB52 = 0.4f;
    var_CB54 = 0.0f;
    var_CB56 = 0.0f;
    var_CB64 = 1.9f;
    var_CB66 = 0.0f;
    var_CB68 = 0.0f;
    var_CB58 = 370.0f;
    var_CB5A = -370.0f;
    var_C74C = 370.0f;
    var_CB6A = 700.0f;
    var_CB6C = -700.0f;
    var_C754 = 0;
    if (6000.0f == var_D6C4) {
        var_CB80 = 320;
    } else {
        var_CB80 = 384;
    }
    var_CB81 = 0;
    for (loc1 = 0; loc1 < 500; loc1++) {
        var_C768[loc1] = 0.0f;
    }
}
