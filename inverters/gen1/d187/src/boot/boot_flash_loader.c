// cflags: -Ooff
/* The boot loader's update routine. It runs from RAM at 0x0400, sets the clocks, PIE, flash wait
   states, SCI-A and GPIO27 itself, and then takes frames from SCI-A by polling.
     frame  0x0A, len, cmd, len data bytes, sum high, sum low; sum = the 16-bit sum of what is
            before it
     reply  0x0A, 0, code, sum high, sum low; code 0x4F done, 0x43 bad sum, else the flash API's
            status
   Commands: erase, set address, program 64 words, hello, end. End raises GPIO27 and waits for a
   reset. It never returns. */
#include "F2806x_Device.h"
#include "F2806x_SysCtrl.h"
#include "F2806x_PieCtrl.h"
#include "F2806x_Gpio.h"
#include "F2806x_Sci.h"
#include "Flash2806x_API_Library.h"
#include "boot.h"
#include "util.h"

// ebss-begin
Uint16 boot_rx_active = 0;
FLASH_ST FlashStatus;
Uint16 boot_reply[5] = {0};
Uint16 boot_prog_buf[70] = {0};
Uint16 boot_rx_frame[140] = {0};
// ebss-end

#pragma CODE_SECTION(boot_flash_loader, "ramfuncs");
/* The update routine (see the file header). The reply code is a Uint16 of its own (r); the
   flash API's status goes to the 32-bit loop counter i first. */
void boot_flash_loader(void)
{
    Uint32 timeout;
    Uint32 i;
    Uint32 addr;
    Uint32 off;
    Uint16 c;
    Uint16 r;
    Uint16 n;
    Uint16 sum;
    Uint16 len;
    Uint16 reset;

    timeout = 0;
    i = 0;
    sum = 0;
    for (i = 0; i < 140; i++) boot_rx_frame[i] = 0;
    for (i = 0; i < 70; i++) boot_prog_buf[i] = 0;
    n = 0;
    c = 0;
    reset = 0;

    EALLOW;
    SysCtrlRegs.CLKCTL.bit.XTALOSCOFF = 0;
    for (i = 0; i < 20000; i++) {
    }
    i = 0;
    SysCtrlRegs.CLKCTL.bit.XCLKINOFF = 1;
    SysCtrlRegs.CLKCTL.bit.OSCCLKSRC2SEL = 0;
    SysCtrlRegs.CLKCTL.bit.OSCCLKSRCSEL = 1;
    SysCtrlRegs.CLKCTL.bit.WDCLKSRCSEL = 0;
    SysCtrlRegs.CLKCTL.bit.INTOSC2OFF = 1;
    SysCtrlRegs.CLKCTL.bit.INTOSC1OFF = 0;
    EDIS;

    if (SysCtrlRegs.PLLSTS.bit.MCLKSTS != 0) {
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.MCLKCLR = 1;
        EDIS;
        asm(" ESTOP0");
    }
    if (SysCtrlRegs.PLLSTS.bit.DIVSEL != 0) {
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.DIVSEL = 0;
        EDIS;
    }
    if (SysCtrlRegs.PLLCR.bit.DIV != 9) {
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.MCLKOFF = 1;
        SysCtrlRegs.PLLCR.bit.DIV = 9;
        EDIS;
        while (SysCtrlRegs.PLLSTS.bit.PLLLOCKS != 1) {
        }
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.MCLKOFF = 0;
        EDIS;
    }
    EALLOW;
    SysCtrlRegs.PLLSTS.bit.DIVSEL = 2;
    EDIS;

    EALLOW;
    SysCtrlRegs.LOSPCP.all = 0x0002;
    SysCtrlRegs.XCLK.bit.XCLKOUTDIV = 2;
    SysCtrlRegs.PCLKCR0.bit.SCIAENCLK = 1;
    EDIS;

    DINT;
    PieCtrlRegs.PIECTRL.bit.ENPIE = 0;
    PieCtrlRegs.PIEIER1.all = 0;
    PieCtrlRegs.PIEIER2.all = 0;
    PieCtrlRegs.PIEIER3.all = 0;
    PieCtrlRegs.PIEIER4.all = 0;
    PieCtrlRegs.PIEIER5.all = 0;
    PieCtrlRegs.PIEIER6.all = 0;
    PieCtrlRegs.PIEIER7.all = 0;
    PieCtrlRegs.PIEIER8.all = 0;
    PieCtrlRegs.PIEIER9.all = 0;
    PieCtrlRegs.PIEIER10.all = 0;
    PieCtrlRegs.PIEIER11.all = 0;
    PieCtrlRegs.PIEIER12.all = 0;
    PieCtrlRegs.PIEIFR1.all = 0;
    PieCtrlRegs.PIEIFR2.all = 0;
    PieCtrlRegs.PIEIFR3.all = 0;
    PieCtrlRegs.PIEIFR4.all = 0;
    PieCtrlRegs.PIEIFR5.all = 0;
    PieCtrlRegs.PIEIFR6.all = 0;
    PieCtrlRegs.PIEIFR7.all = 0;
    PieCtrlRegs.PIEIFR8.all = 0;
    PieCtrlRegs.PIEIFR9.all = 0;
    PieCtrlRegs.PIEIFR10.all = 0;
    PieCtrlRegs.PIEIFR11.all = 0;
    PieCtrlRegs.PIEIFR12.all = 0;
    IER = 0x0000;
    IFR = 0x0000;

    EALLOW;
    FlashRegs.FOPT.bit.ENPIPE = 1;
    FlashRegs.FBANKWAIT.bit.PAGEWAIT = 3;
    FlashRegs.FBANKWAIT.bit.RANDWAIT = 3;
    FlashRegs.FOTPWAIT.bit.OTPWAIT = 5;
    FlashRegs.FSTDBYWAIT.bit.STDBYWAIT = 0x01FF;
    FlashRegs.FACTIVEWAIT.bit.ACTIVEWAIT = 0x01FF;
    EDIS;
    asm(" RPT #7 || NOP");

    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO28 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO29 = 0;
    GpioCtrlRegs.GPAQSEL2.bit.GPIO28 = 3;
    GpioCtrlRegs.GPAMUX2.bit.GPIO28 = 1;
    GpioCtrlRegs.GPAMUX2.bit.GPIO29 = 1;
    EDIS;

    SciaRegs.SCICTL1.all = 0x0023;
    SciaRegs.SCICCR.all = 0x0007;
    SciaRegs.SCICTL1.all = 0x0003;
    SciaRegs.SCICTL2.bit.TXINTENA = 0;
    SciaRegs.SCICTL2.bit.RXBKINTENA = 0;
    SciaRegs.SCIHBAUD = 0x0001;
    SciaRegs.SCILBAUD = 0x0024;
    SciaRegs.SCICTL1.all = 0x0023;

    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO27 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO27 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO27 = 1;
    GpioDataRegs.GPASET.bit.GPIO27 = 0;  /* writing 0 to a SET bit does nothing */
    Flash_CPUScaleFactor = SCALE_FACTOR;
    Flash_CallbackPtr = 0;
    EDIS;

    for (;;) {
        while (SciaRegs.SCIRXST.bit.RXRDY == 0) {
            if (SciaRegs.SCIRXST.bit.RXERROR == 1) {
                SciaRegs.SCICTL1.all = 0x0003;
                SciaRegs.SCICTL2.all = 0x0003;
                SciaRegs.SCICTL1.bit.RXERRINTENA = 1;
                SciaRegs.SCICTL1.all = 0x0023;
            }
            timeout++;
            if (timeout > 20000000) {
                for (i = 0; i < 140; i++) boot_rx_frame[i] = 0;
                for (i = 0; i < 70; i++) boot_prog_buf[i] = 0;
                n = 0;
                c = 0;
                timeout = 0;
                boot_rx_active = 0;
            }
        }
        timeout = 0;
        boot_rx_active = 1;
        if (SciaRegs.SCIRXST.bit.RXRDY == 1) c = SciaRegs.SCIRXBUF.all & 0xFF;
        boot_rx_frame[n] = c;
        if (n == 0) {
            if (boot_rx_frame[0] != 0x0A) continue;
        } else if (n == 1) {
            if (boot_rx_frame[1] < 140) {
                if (boot_rx_active == 0 && boot_rx_frame[1] != 0) {  /* never true: set to 1 above */
                    n = 0;
                    r = 0;
                    continue;
                }
                len = boot_rx_frame[1];
            } else {
                n = 0;
                r = 0;
                continue;
            }
        } else if (n == 2) {
            if (boot_rx_active == 0 && boot_rx_frame[2] != BOOT_CMD_HELLO) {  /* never true */
                n = 0;
                r = 0;
                continue;
            }
            boot_rx_active = 1;
        }
        if (n == len + 4) {
            sum = 0;
            for (i = 0; i < len + 3; i++) sum += boot_rx_frame[i];
            if (sum == (boot_rx_frame[n - 1] << 8) + boot_rx_frame[n]) {
                n = 0;
                r = 0;
            } else {
                n = 0;
                r = BOOT_REPLY_BAD_SUM;
            }
        } else {
            n++;
            continue;
        }
        if (r == 0) {
            switch (boot_rx_frame[2]) {
            case BOOT_CMD_HELLO:
                r = BOOT_REPLY_OK;
                break;
            case BOOT_CMD_ERASE:
                i = Flash_Erase(0xFE, &FlashStatus);  /* sectors B..H; sector A (this loader) stays */
                if (i == 0)
                    r = BOOT_REPLY_OK;
                else
                    r = i;
                break;
            case BOOT_CMD_ADDR:
                addr = (((Uint32)boot_rx_frame[3] << 24) + ((Uint32)boot_rx_frame[4] << 16) + ((Uint32)boot_rx_frame[5] << 8) + boot_rx_frame[6]);
                r = BOOT_REPLY_OK;
                break;
            case BOOT_CMD_DATA:
                off = (Uint32)((boot_rx_frame[3] << 8) + boot_rx_frame[4]) << 6;
                if (off + addr < 0x3F4000) {  /* only the first word is checked, and len is not */
                    for (i = 0; i < 64; i++) boot_prog_buf[i] = (boot_rx_frame[2 * i + 5] << 8) + boot_rx_frame[2 * i + 6];
                    i = Flash_Program((Uint16 *)(off + addr), boot_prog_buf, 64, &FlashStatus);
                } else
                    i = 0;
                if (i == 0)
                    r = BOOT_REPLY_OK;
                else
                    r = i;
                break;
            case BOOT_CMD_END:
                r = BOOT_REPLY_OK;
                reset = 1;
                break;
            }
        }
        boot_reply[0] = 0x0A;
        boot_reply[1] = 0;
        boot_reply[2] = r;
        sum = boot_reply[0] + boot_reply[1] + boot_reply[2];
        boot_reply[3] = sum >> 8;
        boot_reply[4] = sum & 0xFF;
        for (i = 0; i < 5; i++) {
            SciaRegs.SCITXBUF = boot_reply[i];
            while (SciaRegs.SCICTL2.bit.TXRDY == 0) {
            }
        }
        r = 0;
        if (reset == 1) {
            for (i = 0; i < 50000; i++) {
            }
            GpioDataRegs.GPASET.bit.GPIO27 = 1;
            for (;;) {
            }
        }
    }
}
