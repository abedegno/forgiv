/* at: FLASH_SetLatency 0x0802397C, FLASH_HalfCycleAccessCmd 0x0802398E, FLASH_PrefetchBufferCmd 0x080239A4, FLASH_Unlock 0x080239BA, FLASH_UnlockBank1 0x080239C6, FLASH_Lock 0x080239D2, FLASH_LockBank1 0x080239E0, FLASH_GetBank1Status 0x080239EE, FLASH_WaitForLastOperation 0x08023A1E, FLASH_ErasePage 0x08023A44, FLASH_EraseAllPages 0x08023A8C, FLASH_WaitForLastBank1Operation 0x08023AD0, FLASH_EraseAllBank1Pages 0x08023AF6, FLASH_GetReadOutProtectionStatus 0x08023B3A, FLASH_EraseOptionBytes 0x08023B4E, FLASH_ProgramWord 0x08023BE4, FLASH_ProgramHalfWord 0x08023C4A, FLASH_ProgramOptionByteData 0x08023C86, FLASH_EnableWriteProtection 0x08023CCE, FLASH_ReadOutProtection 0x08023D96, FLASH_UserOptionByteConfig 0x08023E32, FLASH_GetUserOptionByte 0x08023E8A, FLASH_GetWriteProtectionOptionByte 0x08023E92, FLASH_GetPrefetchBufferStatus 0x08023E98, FLASH_ITConfig 0x08023EAC, FLASH_GetFlagStatus 0x08023EC6, FLASH_ClearFlag 0x08023EF0, FLASH_GetStatus 0x08023EF6 */
/* opts: --cpu Cortex-M3 -O0 -DSTM32F10X_CL -DUSE_STDPERIPH_DRIVER -I{root}/lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/inc -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/CoreSupport -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x -I{root}/lib/stdperiph35/Project/STM32F10x_StdPeriph_Template */
/* ST STM32F10x Standard Peripheral Library V3.5.0, stm32f10x_flash.c: the flash memory driver.
   The file includes ST's source from lib/stdperiph35 and compiles it whole.
   Job in this firmware: usbh_usr.c unlocks and programs the internal flash when it takes ARMStore.bin
   from a USB stick (FLASH_Unlock, FLASH_ClearFlag, FLASH_ProgramWord).
   Changes: none. The included file is V3.5.0 as shipped, built with STM32F10X_CL and
   USE_STDPERIPH_DRIVER.
   match: built without --split_sections, as the vendor's build was: the driver is one section,
   so armlink keeps every function in it, and the image holds functions nothing calls. The at:
   line gives each function's address for the proof.
   name: original. The function names and their order are ST's; the gate proves the file whole. */
#include "../../lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_flash.c"
