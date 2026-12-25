/* at: USART_DeInit 0x080255AC, USART_Init 0x08025632, USART_StructInit 0x08025704, USART_ClockInit 0x0802571C, USART_ClockStructInit 0x0802573E, USART_Cmd 0x0802574A, USART_ITConfig 0x08025762, USART_DMACmd 0x080257AC, USART_SetAddress 0x080257BE, USART_WakeUpConfig 0x080257D0, USART_ReceiverWakeUpCmd 0x080257E2, USART_LINBreakDetectLengthConfig 0x080257FA, USART_LINCmd 0x0802580C, USART_SendData 0x08025824, USART_ReceiveData 0x0802582C, USART_SendBreak 0x08025836, USART_SetGuardTime 0x08025840, USART_SetPrescaler 0x08025850, USART_SmartCardCmd 0x08025860, USART_SmartCardNACKCmd 0x08025878, USART_HalfDuplexCmd 0x08025890, USART_OverSampling8Cmd 0x080258A8, USART_OneBitMethodCmd 0x080258BE, USART_IrDAConfig 0x080258D6, USART_IrDACmd 0x080258E8, USART_GetFlagStatus 0x08025900, USART_ClearFlag 0x0802591A, USART_GetITStatus 0x0802592C, USART_ClearITPendingBit 0x08025980 */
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
