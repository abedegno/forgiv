/* boot_vars.c: the variables of the boot loader's flash update. The boot loader itself (entry
   0x3F52EA) is not in this image: the flash from 0x3F4000 to 0x3F7F7F is all 0xFFFF here. Its
   variables and their .cinit records are in the image, because the project was linked with it.
   The names, types and sizes are those of D187's boot_flash_loader.c, whose .ebss has the same
   layout; nothing in this image reads or writes them. */
#include "F2806x_Device.h"
#include "Flash2806x_API_Library.h"

// ebss-begin
Uint16 boot_rx_active = 0;
FLASH_ST FlashStatus;
Uint16 boot_reply[5] = {0};
Uint16 boot_prog_buf[70] = {0};
Uint16 boot_rx_frame[140] = {0};
// ebss-end
