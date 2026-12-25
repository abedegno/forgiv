/* at: RCC_DeInit 0x08024360, RCC_HSEConfig 0x080243AE, RCC_GetFlagStatus 0x080243F4, RCC_WaitForHSEStartUp 0x0802442C, RCC_AdjustHSICalibrationValue 0x08024464, RCC_HSICmd 0x08024478, RCC_PLLConfig 0x0802447E, RCC_PLLCmd 0x08024496, RCC_PREDIV1Config 0x0802449C, RCC_PREDIV2Config 0x080244B4, RCC_PLL2Config 0x080244C6, RCC_PLL2Cmd 0x080244D8, RCC_PLL3Config 0x080244DE, RCC_PLL3Cmd 0x080244F0, RCC_SYSCLKConfig 0x080244F6, RCC_GetSYSCLKSource 0x08024508, RCC_HCLKConfig 0x08024512, RCC_PCLK1Config 0x08024524, RCC_PCLK2Config 0x08024536, RCC_ITConfig 0x0802454A, RCC_OTGFSCLKConfig 0x08024564, RCC_ADCCLKConfig 0x0802456C, RCC_I2S2CLKConfig 0x0802457E, RCC_I2S3CLKConfig 0x08024584, RCC_LSEConfig 0x0802458C, RCC_LSICmd 0x080245BE, RCC_RTCCLKConfig 0x080245C4, RCC_RTCCLKCmd 0x080245D0, RCC_GetClocksFreq 0x080245D8, RCC_AHBPeriphClockCmd 0x0802477C, RCC_APB2PeriphClockCmd 0x08024796, RCC_APB1PeriphClockCmd 0x080247B0, RCC_AHBPeriphResetCmd 0x080247CA, RCC_APB2PeriphResetCmd 0x080247E4, RCC_APB1PeriphResetCmd 0x080247FE, RCC_BackupResetCmd 0x08024818, RCC_ClockSecuritySystemCmd 0x0802481E, RCC_MCOConfig 0x08024824, RCC_ClearFlag 0x0802482A, RCC_GetITStatus 0x08024838, RCC_ClearITPendingBit 0x0802484C, APBAHBPrescTable 0x200004DD, ADCPrescTable 0x200004ED */
/* opts: --cpu Cortex-M3 -O0 -DSTM32F10X_CL -DUSE_STDPERIPH_DRIVER -DHSE_VALUE=8000000 -I{root}/lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/inc -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/CoreSupport -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x -I{root}/lib/stdperiph35/Project/STM32F10x_StdPeriph_Template */
/* ST STM32F10x Standard Peripheral Library V3.5.0, stm32f10x_rcc.c: the reset and clock control driver.
   The file includes ST's source from lib/stdperiph35 and compiles it whole.
   Job in this firmware: peripheral clock enables (board.c, usb_bsp.c), the LSE and RTC clock
   (rtc.c), the USB OTG FS clock divider (usb_bsp.c). USART_Init gets the bus clocks from
   RCC_GetClocksFreq here.
   Changes: none in the file. HSE_VALUE is 8000000 (an 8 MHz crystal) where V3.5.0's
   stm32f10x.h sets 25000000 for STM32F10X_CL: RCC_GetClocksFreq loads 8000000 for the HSE
   and PREDIV1 cases and its pool has no 25000000. A project define (the -DHSE_VALUE in the
   opts line) and an edit of the HSE_VALUE line in stm32f10x.h give the same bytes, so I
   cannot tell which the vendor did (a316/docs/matching.md, round 4).
   match: built without --split_sections, as the vendor's build was: the driver is one section,
   so armlink keeps every function in it, and the image holds functions nothing calls. The at:
   line gives each function's address for the proof.
   name: original. The function names and their order are ST's; the gate proves the file whole. */
#include "../../lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_rcc.c"
