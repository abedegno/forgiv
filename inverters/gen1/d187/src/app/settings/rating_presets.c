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

extern void grid_freq_setup(unsigned int);
extern void preset_2kw(void);
extern void preset_3k6w(void);
extern void preset_3kw(void);
extern void preset_4k6w(void);
extern void preset_5kw(void);
extern void preset_none(void);

/* 3EFDC9 */
void preset_5kw(void)
{
    var_D6CA = 50000.0f;
    var_D6CC = 50000.0f;
    var_D6CE = 2300.0f;
    var_D6C0 = 25000.0f;
    var_D6C8 = var_D6C0 * 10.0f / 2300.0f;
    var_D6D0 = 500000.0f / var_D6CE;
    var_D0C4 = 1350.0f;
    var_D11A = 1350.0f;
    var_D6DC = 7500000.0f;
    var_D6DE = var_D6DC;
    var_D6E0 = 3400.0f;
    var_D6E8 = 5700.0f;
    var_D702 = 5800.0f;
    var_D6E2 = 5200.0f;
    var_D6F2 = 880.0f;
    var_D6F4 = 820.0f;
    var_D6EE = 880.0f;
    var_D6F0 = 820.0f;
    var_D6EA = 1000.0f;
    var_D6EC = 950.0f;
    var_D6F6 = 2200.0f;
}

/* 3EFE52 */
void preset_4k6w(void)
{
    var_D6CA = 46000.0f;
    var_D6CC = 46000.0f;
    var_D6CE = 2300.0f;
    var_D6C0 = 25000.0f;
    var_D6C8 = var_D6C0 * 10.0f / 2300.0f;
    var_D6D0 = 460000.0f / var_D6CE;
    var_D0C4 = 1350.0f;
    var_D11A = 1350.0f;
    var_D6DC = 6900000.0f;
    var_D6DE = var_D6DC;
    var_D6E0 = 3400.0f;
    var_D6E8 = 5700.0f;
    var_D702 = 5800.0f;
    var_D6E2 = 5200.0f;
    var_D6F2 = 880.0f;
    var_D6F4 = 820.0f;
    var_D6EE = 800.0f;
    var_D6F0 = 750.0f;
    var_D6EA = 1000.0f;
    var_D6EC = 950.0f;
    var_D6F6 = 2200.0f;
}

/* 3EFEDD */
void preset_3k6w(void)
{
    var_D6CA = 36000.0f;
    var_D6CC = 36000.0f;
    var_D6CE = 2300.0f;
    var_D6C0 = 25000.0f;
    var_D6C8 = var_D6C0 * 10.0f / 2300.0f;
    var_D6D0 = 360000.0f / var_D6CE;
    var_D0C4 = 1350.0f;
    var_D11A = 1350.0f;
    var_D6DC = 5400000.0f;
    var_D6DE = var_D6DC;
    var_D6E0 = 3400.0f;
    var_D6E8 = 5700.0f;
    var_D702 = 5800.0f;
    var_D6E2 = 5200.0f;
    var_D6F2 = 880.0f;
    var_D6F4 = 820.0f;
    var_D6EE = 800.0f;
    var_D6F0 = 750.0f;
    var_D6EA = 1000.0f;
    var_D6EC = 950.0f;
    var_D6F6 = 2200.0f;
}

/* 3EFF68 */
void preset_3kw(void)
{
    var_D6CA = 30000.0f;
    var_D6CC = 30000.0f;
    var_D6CE = 2300.0f;
    var_D6C0 = 25000.0f;
    var_D6C8 = var_D6C0 * 10.0f / 2300.0f;
    var_D6D0 = 300000.0f / var_D6CE;
    var_D0C4 = 1350.0f;
    var_D11A = 1350.0f;
    var_D6DC = 2300000.0f;
    var_D6DE = var_D6DC;
    var_D6E0 = 3400.0f;
    var_D6E8 = 5700.0f;
    var_D702 = 5800.0f;
    var_D6E2 = 5200.0f;
    var_D6F2 = 880.0f;
    var_D6F4 = 820.0f;
    var_D6EE = 800.0f;
    var_D6F0 = 750.0f;
    var_D6EA = 1000.0f;
    var_D6EC = 950.0f;
    var_D6F6 = 2200.0f;
}

/* 3EFFF3 */
void preset_2kw(void)
{
    var_D6CA = 20000.0f;
    var_D6CC = 20000.0f;
    var_D6CE = 2300.0f;
    var_D6C0 = 20000.0f;
    var_D6C8 = var_D6C0 * 10.0f / 2300.0f;
    var_D6D0 = 200000.0f / var_D6CE;
    var_D0C4 = 1350.0f;
    var_D11A = 1350.0f;
    var_D6DC = 3000000.0f;
    var_D6DE = var_D6DC;
    var_D6E0 = 3400.0f;
    var_D6E8 = 5700.0f;
    var_D702 = 5800.0f;
    var_D6E2 = 5200.0f;
    var_D6F2 = 880.0f;
    var_D6F4 = 820.0f;
    var_D6EE = 800.0f;
    var_D6F0 = 750.0f;
    var_D6EA = 1000.0f;
    var_D6EC = 950.0f;
    var_D6F6 = 2200.0f;
}

/* 3F007E */
void preset_none(void)
{

}

/* 3F007F */
void init_defaults(void)
{
    var_D6CA = 50000.0f;
    var_D6CC = 50000.0f;
    var_D6CE = 2300.0f;
    var_D6C0 = 25000.0f;
    var_D6C4 = 5000.0f;
    var_D6C6 = 6.2831855f * var_D6C4 / 19200.0f / 100.0f;
    var_D6C2 = 2300.0f;
    var_D6E6 = var_D6C2 * 0.9f;
    var_D6E4 = var_D6C2 * 0.87f;
    var_D6C8 = var_D6C0 * 10.0f / var_D6C2;
    var_D6DC = 7500000.0f;
    var_D6DE = var_D6DC;
    var_D6E0 = 3400.0f;
    var_D6E8 = 5700.0f;
    var_D702 = 5800.0f;
    var_D6E2 = 5200.0f;
    var_D6D0 = var_D6CA * 10.0f / var_D6CE;
    var_D0C4 = 1350.0f;
    var_D11A = 1350.0f;
    var_D6F2 = 880.0f;
    var_D6F4 = 820.0f;
    var_D6EE = 800.0f;
    var_D6F0 = 750.0f;
    var_D6EA = 1000.0f;
    var_D6EC = 950.0f;
    var_D600.bit.b9 = 1;
    var_D72D = 0;
    var_D6F6 = 2200.0f;
    var_D707 = 100;
    var_D709 = 4;
    var_D706 = 50;
    var_D705 = 50;
    var_D704 = 10;
    var_D70E = 0;
    var_D720 = 120;
    var_D71F = 420;
    var_D71E = 560;
    var_D6D2 = 25000.0f;
    var_D6D4 = 25000.0f;
    grid_freq_setup(var_D72D);
}
