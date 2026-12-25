// cflags: -Ooff
/* The boot loader's CSM unlock (TI's code with this image's password as the key) and the step
   that moves the update routine to RAM. boot_copy_run ignores CsmUnlock's result. */
#include "F2806x_Device.h"
#include "F2806x_SysCtrl.h"
#include "boot.h"
#include "F2806x_GlobalPrototypes.h"
#include "util.h"

#define STATUS_FAIL     0
#define STATUS_SUCCESS  1

/* TI's CsmUnlock: writes the keys, reads the password locations and returns STATUS_SUCCESS (1)
   when the CSM is open, else STATUS_FAIL (0). */
Uint16 CsmUnlock(void)
{
    volatile Uint16 temp;

    EALLOW;
    CsmRegs.KEY0 = 0xFFFF;
    CsmRegs.KEY1 = 0xFFFF;
    CsmRegs.KEY2 = 0xFFFF;
    CsmRegs.KEY3 = 0xFFFF;
    CsmRegs.KEY4 = 0xF5F4;
    CsmRegs.KEY5 = 0xF0F3;
    CsmRegs.KEY6 = 0xF5F2;
    CsmRegs.KEY7 = 0xF2F1;
    EDIS;

    temp = CsmPwl.PSWD0;
    temp = CsmPwl.PSWD1;
    temp = CsmPwl.PSWD2;
    temp = CsmPwl.PSWD3;
    temp = CsmPwl.PSWD4;
    temp = CsmPwl.PSWD5;
    temp = CsmPwl.PSWD6;
    temp = CsmPwl.PSWD7;

    if (CsmRegs.CSMSCR.bit.SECURE == 0) return STATUS_SUCCESS;
    else return STATUS_FAIL;
}

/* Unlocks the CSM, copies the update routine from flash (0x3F5004 .. 0x3F5225) to RAM at
   0x0400 and runs it there. It does not return. */
void boot_copy_run(void)
{
    CsmUnlock();
    MemCopy(BootRamfuncsLoadStart, BootRamfuncsLoadEnd, BootRamfuncsRunStart);
    boot_flash_loader();
}
