// cflags: -Ooff
/* TI's InitFlash: the flash pipeline, wait states and standby times, run from RAM. */
#include "F2806x_SysCtrl.h"
#include "F2806x_GlobalPrototypes.h"

#pragma CODE_SECTION(InitFlash, "ramfuncs");
/* TI's InitFlash with OTPWAIT 3; must run from RAM, as it changes the flash timing. */
void InitFlash(void)
{
    EALLOW;
    FlashRegs.FOPT.bit.ENPIPE = 1;
    FlashRegs.FBANKWAIT.bit.PAGEWAIT = 3;
    FlashRegs.FBANKWAIT.bit.RANDWAIT = 3;
    FlashRegs.FOTPWAIT.bit.OTPWAIT = 5;
    FlashRegs.FSTDBYWAIT.bit.STDBYWAIT = 0x01FF;
    FlashRegs.FACTIVEWAIT.bit.ACTIVEWAIT = 0x01FF;
    EDIS;
    asm(" RPT #7 || NOP");
}
