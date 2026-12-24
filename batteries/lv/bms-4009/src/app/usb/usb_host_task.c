/* USB host task; the core and host objects share this original zero-init unit. */
/* at: usb_restart_step 0x20000054, usb_class 0x20000057, USR_cb 0x20000230, usb_initialized_class 0x2000027A, USBH_MSC_cb 0x2000074C, CDC_cb 0x20000774, USB_OTG_Core 0x200030EC, USB_Host 0x2000369C, task_tbl 0x20007AD8, task_heartbeat_ticks 0x20000BA0 */
/* at: usb_host_task 0x080178D0, crc_table_initialize 0x0801530C, os_flags_pend 0x08032FBC, USBH_Init 0x08036324, USBH_Process 0x08036754 */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* I follow USB host scheduling and class selection here.
   usb_host_task owns the host/core zero-initialized buffers and dispatches the host callbacks.
   name: I use a descriptive filename; I have no original vendor filename evidence. */
#include "../../include/ghidra_types.h"
#include "../../include/stdperiph_types.h"
extern uchar usb_restart_step[];
extern uchar usb_class[];
extern uchar USR_cb[];
extern uchar usb_initialized_class[];
extern uchar USBH_MSC_cb[];
extern uchar CDC_cb[];
uchar USB_OTG_Core[0x5B0];
uchar USB_Host[0x94];
extern uchar task_tbl[];
extern ushort task_heartbeat_ticks[6];
void crc_table_initialize(uint);
uint os_flags_pend(ushort);
void USBH_Init(void *, int, void *, void *, void *);
void USBH_Process(void *, void *);

/* The USB task. It starts the host library for the attached device class (2 serial, 8 storage)
   and then runs it on every pass. */
void usb_host_task(void) {

    crc_table_initialize(0x28411562);
    do {
        os_flags_pend(0);
        if (usb_restart_step[0] == 0x11) {
            USB_Host[0] = 3;
            usb_restart_step[0] = 0x12;
        }
        if (usb_restart_step[0] >= 0x14) {
            usb_restart_step[0] = 0;
            usb_initialized_class[0] = '\0';
        }
        if (usb_initialized_class[0] != usb_class[0]) {
            usb_initialized_class[0] = usb_class[0];
            if (usb_class[0] == '\x02') {
                USBH_Init(USB_OTG_Core, 1, USB_Host, CDC_cb, USR_cb);
            } else if (usb_class[0] == '\b') {
                USBH_Init(USB_OTG_Core, 1, USB_Host, USBH_MSC_cb, USR_cb);
            }
        } else {
            USBH_Process(USB_OTG_Core, USB_Host);
        }
        task_heartbeat_ticks[5] = 0;
        (*(ushort *)(task_tbl + 112)) = 0;
        (*(ushort *)(task_tbl + 110)) = 1;
    } while (true);
}
