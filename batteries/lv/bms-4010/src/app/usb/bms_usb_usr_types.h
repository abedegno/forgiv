#ifndef BMS_USB_USR_TYPES_H
#define BMS_USB_USR_TYPES_H
#include "../../lib/fatfs/ff.h"
typedef unsigned char uchar, byte, undefined1, undefined;
typedef unsigned short ushort, undefined2;
typedef unsigned int uint, undefined4;
typedef int bool;
#define true 1
#define CONCAT11(a, b) (((uint)(uchar)(a) << 8) | (uchar)(b))
/* match: unprototyped, as in the 3022 source; the calls pass promoted arguments. */
char *strcpy(char *, const char *);
uint board_set_pb2();
uint board_set_pa8();
uint USART_ITConfig();
uint serial_rx_initialize();
uint serial_send();
uint __aeabi_f2uiz(float);
uint os_task_delay();
uint OS_ENTER_CRITICAL();
uint FLASH_Unlock();
uint FLASH_ClearFlag();
uint FLASH_ProgramWord();
uint OS_EXIT_CRITICAL();
#endif
