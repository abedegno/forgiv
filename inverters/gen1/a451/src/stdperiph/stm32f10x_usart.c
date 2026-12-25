/* at: USART_DeInit 0x080257C4, USART_Init 0x0802584A, USART_StructInit 0x0802591C, USART_ClockInit 0x08025934, USART_ClockStructInit 0x08025956, USART_Cmd 0x08025962, USART_ITConfig 0x0802597A, USART_DMACmd 0x080259C4, USART_SetAddress 0x080259D6, USART_WakeUpConfig 0x080259E8, USART_ReceiverWakeUpCmd 0x080259FA, USART_LINBreakDetectLengthConfig 0x08025A12, USART_LINCmd 0x08025A24, USART_SendData 0x08025A3C, USART_ReceiveData 0x08025A44, USART_SendBreak 0x08025A4E, USART_SetGuardTime 0x08025A58, USART_SetPrescaler 0x08025A68, USART_SmartCardCmd 0x08025A78, USART_SmartCardNACKCmd 0x08025A90, USART_HalfDuplexCmd 0x08025AA8, USART_OverSampling8Cmd 0x08025AC0, USART_OneBitMethodCmd 0x08025AD6, USART_IrDAConfig 0x08025AEE, USART_IrDACmd 0x08025B00, USART_GetFlagStatus 0x08025B18, USART_ClearFlag 0x08025B32, USART_GetITStatus 0x08025B44, USART_ClearITPendingBit 0x08025B98 */
/* opts: --cpu Cortex-M3 -O0 -DSTM32F10X_CL -DUSE_STDPERIPH_DRIVER -I{root}/lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/inc -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/CoreSupport -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x -I{root}/lib/stdperiph35/Project/STM32F10x_StdPeriph_Template */
/* ST STM32F10x Standard Peripheral Library V3.5.0, stm32f10x_usart.c: the USART driver.
   The file includes ST's source from lib/stdperiph35 and compiles it whole.
   Job in this firmware: the four serial ports: USART1 (auxiliary), USART2 (RS485 to the meter), USART3
   (RS485 Modbus slave) and UART4 (the link to the DSP), in board.c, uart.c, monitor.c and
   the interrupt handlers in stm32f10x_it.c.
   Changes: none. The included file is V3.5.0 as shipped, built with STM32F10X_CL and
   USE_STDPERIPH_DRIVER.
   match: built without --split_sections, as the vendor's build was: the driver is one section,
   so armlink keeps every function in it, and the image holds functions nothing calls. The at:
   line gives each function's address for the proof.
   name: original. The function names and their order are ST's; the gate proves the file whole. */
#include "../../lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_usart.c"
