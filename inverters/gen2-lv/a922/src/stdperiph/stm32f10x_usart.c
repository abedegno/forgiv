/* at: USART_DeInit 0x0802B3E4, USART_Init 0x0802B46A, USART_StructInit 0x0802B53C, USART_ClockInit 0x0802B554, USART_ClockStructInit 0x0802B576, USART_Cmd 0x0802B582, USART_ITConfig 0x0802B59A, USART_DMACmd 0x0802B5E4, USART_SetAddress 0x0802B5F6, USART_WakeUpConfig 0x0802B608, USART_ReceiverWakeUpCmd 0x0802B61A, USART_LINBreakDetectLengthConfig 0x0802B632, USART_LINCmd 0x0802B644, USART_SendData 0x0802B65C, USART_ReceiveData 0x0802B664, USART_SendBreak 0x0802B66E, USART_SetGuardTime 0x0802B678, USART_SetPrescaler 0x0802B688, USART_SmartCardCmd 0x0802B698, USART_SmartCardNACKCmd 0x0802B6B0, USART_HalfDuplexCmd 0x0802B6C8, USART_OverSampling8Cmd 0x0802B6E0, USART_OneBitMethodCmd 0x0802B6F6, USART_IrDAConfig 0x0802B70E, USART_IrDACmd 0x0802B720, USART_GetFlagStatus 0x0802B738, USART_ClearFlag 0x0802B752, USART_GetITStatus 0x0802B764, USART_ClearITPendingBit 0x0802B7B8 */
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
