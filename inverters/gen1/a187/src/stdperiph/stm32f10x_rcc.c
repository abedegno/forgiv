/* at: RCC_DeInit 0x08026758, RCC_HSEConfig 0x080267A6, RCC_GetFlagStatus 0x080267EC, RCC_WaitForHSEStartUp 0x08026824, RCC_AdjustHSICalibrationValue 0x0802685C, RCC_HSICmd 0x08026870, RCC_PLLConfig 0x08026876, RCC_PLLCmd 0x0802688E, RCC_PREDIV1Config 0x08026894, RCC_PREDIV2Config 0x080268AC, RCC_PLL2Config 0x080268BE, RCC_PLL2Cmd 0x080268D0, RCC_PLL3Config 0x080268D6, RCC_PLL3Cmd 0x080268E8, RCC_SYSCLKConfig 0x080268EE, RCC_GetSYSCLKSource 0x08026900, RCC_HCLKConfig 0x0802690A, RCC_PCLK1Config 0x0802691C, RCC_PCLK2Config 0x0802692E, RCC_ITConfig 0x08026942, RCC_OTGFSCLKConfig 0x0802695C, RCC_ADCCLKConfig 0x08026964, RCC_I2S2CLKConfig 0x08026976, RCC_I2S3CLKConfig 0x0802697C, RCC_LSEConfig 0x08026984, RCC_LSICmd 0x080269B6, RCC_RTCCLKConfig 0x080269BC, RCC_RTCCLKCmd 0x080269C8, RCC_GetClocksFreq 0x080269D0, RCC_AHBPeriphClockCmd 0x08026B74, RCC_APB2PeriphClockCmd 0x08026B8E, RCC_APB1PeriphClockCmd 0x08026BA8, RCC_AHBPeriphResetCmd 0x08026BC2, RCC_APB2PeriphResetCmd 0x08026BDC, RCC_APB1PeriphResetCmd 0x08026BF6, RCC_BackupResetCmd 0x08026C10, RCC_ClockSecuritySystemCmd 0x08026C16, RCC_MCOConfig 0x08026C1C, RCC_ClearFlag 0x08026C22, RCC_GetITStatus 0x08026C30, RCC_ClearITPendingBit 0x08026C44, APBAHBPrescTable 0x200004B5, ADCPrescTable 0x200004C5 */
/* opts: --cpu Cortex-M3 -O0 -DSTM32F10X_CL -DUSE_STDPERIPH_DRIVER -DHSE_VALUE=8000000 -I{root}/lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/inc -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/CoreSupport -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x -I{root}/lib/stdperiph35/Project/STM32F10x_StdPeriph_Template */
/* ST STM32F10x Standard Peripheral Library V3.5.0, stm32f10x_rcc.c: the reset and clock control driver.
   The file includes ST's source from lib/stdperiph35 and compiles it whole.
   Job in this firmware: peripheral clock enables (board.c, panel_led.c, usb_bsp.c), the LSE and RTC clock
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
