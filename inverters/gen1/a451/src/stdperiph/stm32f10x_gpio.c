/* at: GPIO_DeInit 0x08023F38, GPIO_AFIODeInit 0x08023FE4, GPIO_Init 0x08023FF8, GPIO_StructInit 0x0802410E, GPIO_ReadInputDataBit 0x0802411E, GPIO_ReadInputData 0x08024130, GPIO_ReadOutputDataBit 0x08024138, GPIO_ReadOutputData 0x0802414A, GPIO_SetBits 0x08024152, GPIO_ResetBits 0x08024156, GPIO_WriteBit 0x0802415A, GPIO_Write 0x08024164, GPIO_PinLockConfig 0x08024168, GPIO_EventOutputConfig 0x0802417A, GPIO_EventOutputCmd 0x08024194, GPIO_PinRemapConfig 0x0802419A, GPIO_EXTILineConfig 0x08024224, GPIO_ETH_MediaInterfaceConfig 0x08024266 */
/* opts: --cpu Cortex-M3 -O0 -DSTM32F10X_CL -DUSE_STDPERIPH_DRIVER -I{root}/lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/inc -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/CoreSupport -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x -I{root}/lib/stdperiph35/Project/STM32F10x_StdPeriph_Template */
/* ST STM32F10x Standard Peripheral Library V3.5.0, stm32f10x_gpio.c: the GPIO driver.
   The file includes ST's source from lib/stdperiph35 and compiles it whole.
   Job in this firmware: every pin set-up and most pin writes: board.c, i2c.c, eeprom.c and
   stm32f10x_it.c.
   Changes: none. The included file is V3.5.0 as shipped, built with STM32F10X_CL and
   USE_STDPERIPH_DRIVER.
   match: built without --split_sections, as the vendor's build was: the driver is one section,
   so armlink keeps every function in it, and the image holds functions nothing calls. The at:
   line gives each function's address for the proof.
   name: original. The function names and their order are ST's; the gate proves the file whole. */
#include "../../lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_gpio.c"
