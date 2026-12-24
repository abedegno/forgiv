/* USB host task; the core and host objects share this original zero-init unit. */
/* at: g_20000050 0x20000054, g_20000053 0x20000057, g_200001C8 0x20000230, g_20000212 0x2000027A, USBH_MSC_cb 0x2000074C, CDC_cb 0x20000774, g_20002D1C 0x200030EC, g_200032CC 0x2000369C, g_2000748C 0x20007AD8, task_heartbeat_ticks 0x20000BA0 */
/* at: usb_host_task 0x080178D0, crc_table_initialize 0x0801530C, os_flags_pend 0x08032FBC, USBH_Init 0x08036324, USBH_Process 0x08036754 */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* I follow USB host scheduling and class selection here.
   usb_host_task owns the host/core zero-initialized buffers and dispatches the host callbacks.
   name: I use a descriptive filename; I have no original vendor filename evidence. */
#include "../../include/ghidra_types.h"
#include "../../include/stdperiph_types.h"
extern uchar g_20000050[];
typedef uchar T_g_20000050_v;
#define g_20000050_v (*(T_g_20000050_v *)(g_20000050 + 0))
extern uchar g_20000053[];
typedef uchar T_g_20000053_v;
#define g_20000053_v (*(T_g_20000053_v *)(g_20000053 + 0))
extern uchar g_200001C8[];
typedef uchar T_g_200001C8_v;
#define g_200001C8_v (*(T_g_200001C8_v *)(g_200001C8 + 0))
extern uchar g_20000212[];
typedef uchar T_g_20000212_v;
#define g_20000212_v (*(T_g_20000212_v *)(g_20000212 + 0))
extern uchar USBH_MSC_cb[];
typedef uchar T_g_20000654_v;
#define g_20000654_v (*(T_g_20000654_v *)(USBH_MSC_cb + 0))
extern uchar CDC_cb[];
typedef uchar T_g_2000067C_v;
#define g_2000067C_v (*(T_g_2000067C_v *)(CDC_cb + 0))
uchar g_20002D1C[0x5B0];
typedef uchar T_g_20002D1C_v;
#define g_20002D1C_v (*(T_g_20002D1C_v *)(g_20002D1C + 0))
uchar g_200032CC[0x94];
typedef uchar T_g_200032CC_v;
#define g_200032CC_v (*(T_g_200032CC_v *)(g_200032CC + 0))
extern uchar g_2000748C[];
typedef ushort T_DAT_200074e6;
#define DAT_200074e6 (*(T_DAT_200074e6 *)(g_2000748C + 110))
typedef ushort T_DAT_200074e8;
#define DAT_200074e8 (*(T_DAT_200074e8 *)(g_2000748C + 112))
extern ushort task_heartbeat_ticks[6];
void crc_table_initialize(uint);
uint os_flags_pend(ushort);
void USBH_Init(void *, int, void *, void *, void *);
void USBH_Process(void *, void *);

void usb_host_task(void) {

    crc_table_initialize(0x28411562);
    do {
        os_flags_pend(0);
        if (g_20000050_v == 0x11) {
            g_200032CC_v = 3;
            g_20000050_v = 0x12;
        }
        if (g_20000050_v >= 0x14) {
            g_20000050_v = 0;
            g_20000212_v = '\0';
        }
        if (g_20000212_v != g_20000053_v) {
            g_20000212_v = g_20000053_v;
            if (g_20000053_v == '\x02') {
                USBH_Init(&g_20002D1C_v, 1, &g_200032CC_v, &g_2000067C_v, &g_200001C8_v);
            } else if (g_20000053_v == '\b') {
                USBH_Init(&g_20002D1C_v, 1, &g_200032CC_v, &g_20000654_v, &g_200001C8_v);
            }
        } else {
            USBH_Process(&g_20002D1C_v, &g_200032CC_v);
        }
        task_heartbeat_ticks[5] = 0;
        DAT_200074e8 = 0;
        DAT_200074e6 = 1;
    } while (true);
}
