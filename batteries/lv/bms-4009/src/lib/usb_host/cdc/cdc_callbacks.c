/* at: CDC_cb 0x20000774 */
/* at: CDC_InterfaceInit 0x08037B90, CDC_InterfaceDeInit 0x08037C88, CDC_ClassRequest 0x08037CD4, CDC_Handle 0x08037E66 */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* CDC class callback table, kept in a data-only source unit. */
#include "bms_cdc_port.h"
USBH_Class_cb_TypeDef CDC_cb = {
    CDC_InterfaceInit,
    CDC_InterfaceDeInit,
    CDC_ClassRequest,
    (uchar (*)(void *,void *))CDC_Handle
};
