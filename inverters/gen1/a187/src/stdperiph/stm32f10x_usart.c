/* at: USART_DeInit 0x08027BBC, USART_Init 0x08027C42, USART_StructInit 0x08027D14, USART_ClockInit 0x08027D2C, USART_ClockStructInit 0x08027D4E, USART_Cmd 0x08027D5A, USART_ITConfig 0x08027D72, USART_DMACmd 0x08027DBC, USART_SetAddress 0x08027DCE, USART_WakeUpConfig 0x08027DE0, USART_ReceiverWakeUpCmd 0x08027DF2, USART_LINBreakDetectLengthConfig 0x08027E0A, USART_LINCmd 0x08027E1C, USART_SendData 0x08027E34, USART_ReceiveData 0x08027E3C, USART_SendBreak 0x08027E46, USART_SetGuardTime 0x08027E50, USART_SetPrescaler 0x08027E60, USART_SmartCardCmd 0x08027E70, USART_SmartCardNACKCmd 0x08027E88, USART_HalfDuplexCmd 0x08027EA0, USART_OverSampling8Cmd 0x08027EB8, USART_OneBitMethodCmd 0x08027ECE, USART_IrDAConfig 0x08027EE6, USART_IrDACmd 0x08027EF8, USART_GetFlagStatus 0x08027F10, USART_ClearFlag 0x08027F2A, USART_GetITStatus 0x08027F3C, USART_ClearITPendingBit 0x08027F90 */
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
