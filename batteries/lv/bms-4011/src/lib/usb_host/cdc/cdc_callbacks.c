/* at: CDC_cb 0x20000800 */
/* at: CDC_InterfaceInit 0x080397F8, CDC_InterfaceDeInit 0x080398F0, CDC_ClassRequest 0x0803993C, CDC_Handle 0x08039ACE */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* CDC class callback table, kept in a data-only source unit. */
#include "bms_cdc_port.h"
USBH_Class_cb_TypeDef CDC_cb = {
    CDC_InterfaceInit,
    CDC_InterfaceDeInit,
    CDC_ClassRequest,
    (uchar (*)(void *,void *))CDC_Handle
};
