/* stubs.c: the USB, FatFs and boot-loader code the simulator does not build (src/lib,
   src/app/usb, src/board/usb). The built firmware calls these few entry points. They do
   nothing and report success, except the boot-loader's flash write: a simulated battery must
   never reach it, so the run stops there. */
#include <stdio.h>
#include <stdlib.h>

/* The USB OTG interrupt (OTG_FS_IRQHandler) and the USB timer (TIM2_IRQHandler calls
   USB_OTG_BSP_TimerIRQ, at 0x08015A76 in usb_timing.c's at comment, by the name
   sub_08015A76). */
unsigned int USBH_OTG_ISR_Handler(void *core) {
    (void)core;
    return 0;
}
void sub_08015A76(void) {}

/* The firmware relay to the other packs over RS485 from a USB stick (usbh_usr.c). Without a
   stick it has nothing to send. */
void firmware_relay_poll(void) {}

/* runtime_task calls this when g_20000052 is set. With g_20000052 at 1 the real function
   clears the boot-loader's marker word in flash and resets into the boot-loader. */
extern unsigned char g_20000052;
void firmware_clear_marker_and_reset(void) {
    if (g_20000052 == 1) {
        fprintf(stderr, "sim: the firmware asked to write the boot-loader word in flash\n");
        abort();
    }
}
