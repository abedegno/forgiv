/* External SPI NOR flash (Winbond W25Q family) on SPI1: the firmware update stores the new
   image here before it is copied into the MCU flash (usb_update_check and the relay polls in
   usbh_usr.c). The chip select is the AFE chip-select line's routine in board_peripherals.c.
   4010: new. The code follows the common W25QXX example driver: an SPI byte transfer with a
   retry count, status-register reads and writes, the 0x90 manufacturer/device ID, 4-byte
   addressing for the 32 MB part (ID 0xEF18), page and sector writes through a 4 KB sector
   buffer, and sector, 64 KB block and chip erases. The address bytes are sent by one helper.
   name: I use a descriptive filename; I have no original vendor filename evidence. */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast -DSTM32F10X_CL -I{root}/lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/inc -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/CoreSupport -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x */
/* at: ext_flash_transfer 0x08031510, ext_flash_write_status 0x08031568, ext_flash_write_enable 0x080315A2, ext_flash_read_status 0x080315BA, ext_flash_read_id 0x080315F4, ext_flash_initialize 0x08031630, ext_flash_wait_busy 0x08031674, ext_flash_send_address 0x08031694, ext_flash_read 0x080316C2, ext_flash_write_page 0x080316FA, ext_flash_write_no_check 0x08031736, ext_flash_erase_sector 0x08031772, ext_flash_write 0x0803179C, ext_flash_erase_chip 0x0803183A, ext_flash_erase_block 0x0803185C, ext_flash_type 0x20000742, ext_flash_sector_buffer 0x20004D30, board_set_afe_chip_select_active 0x08023BCA, SPI_I2S_SendData 0x080336E0, SPI_I2S_ReceiveData 0x080336E4, SPI_I2S_GetFlagStatus 0x08033778 */
#include "stm32f10x_spi.h"

#define EXT_FLASH_W25Q256 0xEF18

void board_set_afe_chip_select_active(int active);

/* The chip ID read at start-up; the initial value is never used before that. */
uint16_t ext_flash_type = 0x5217;
uint8_t ext_flash_sector_buffer[4096];

/* Send one byte and return the byte received, or 0 when the SPI flags time out. */
uint8_t ext_flash_transfer(uint8_t data) {
    uint16_t retry = 0;

    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET) {
        retry++;
        if (retry > 2000)
            return 0;
    }
    SPI_I2S_SendData(SPI1, data);
    retry = 0;
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET) {
        retry++;
        if (retry > 2000)
            return 0;
    }
    return SPI_I2S_ReceiveData(SPI1);
}

/* Write status register 1, 2 or 3. */
void ext_flash_write_status(uint8_t reg, uint8_t value) {
    uint8_t command = 0;

    switch (reg) {
    case 1:
        command = 0x01;
        break;
    case 2:
        command = 0x31;
        break;
    case 3:
        command = 0x11;
        break;
    default:
        command = 0x01;
        break;
    }
    board_set_afe_chip_select_active(0);
    ext_flash_transfer(command);
    ext_flash_transfer(value);
    board_set_afe_chip_select_active(1);
}

/* Send the write enable command, 0x06. */
void ext_flash_write_enable(void) {
    board_set_afe_chip_select_active(0);
    ext_flash_transfer(0x06);
    board_set_afe_chip_select_active(1);
}

/* Read status register 1, 2 or 3. */
uint8_t ext_flash_read_status(uint8_t reg) {
    uint8_t value = 0;
    uint8_t command = 0;

    switch (reg) {
    case 1:
        command = 0x05;
        break;
    case 2:
        command = 0x35;
        break;
    case 3:
        command = 0x15;
        break;
    default:
        command = 0x05;
        break;
    }
    board_set_afe_chip_select_active(0);
    ext_flash_transfer(command);
    value = ext_flash_transfer(0xff);
    board_set_afe_chip_select_active(1);
    return value;
}

/* Manufacturer and device ID (command 0x90). */
uint16_t ext_flash_read_id(void) {
    uint16_t id = 0;

    board_set_afe_chip_select_active(0);
    ext_flash_transfer(0x90);
    ext_flash_transfer(0x00);
    ext_flash_transfer(0x00);
    ext_flash_transfer(0x00);
    id = ext_flash_transfer(0xff) << 8;
    id |= ext_flash_transfer(0xff);
    board_set_afe_chip_select_active(1);
    return id;
}

/* Read the chip ID; on the 32 MB part switch to 4-byte addresses (ADP bit in status 3). */
void ext_flash_initialize(void) {
    uint8_t status;

    ext_flash_type = ext_flash_read_id();
    if (ext_flash_type == EXT_FLASH_W25Q256) {
        status = ext_flash_read_status(3);
        if ((status & 0x01) == 0) {
            ext_flash_write_enable();
            status |= 1 << 1;
            ext_flash_write_status(3, status);
            board_set_afe_chip_select_active(0);
            ext_flash_transfer(0xb7);
            board_set_afe_chip_select_active(1);
        }
    }
}

/* Wait while the BUSY bit is set, at most 6400 polls. */
void ext_flash_wait_busy(void) {
    uint16_t polls = 0;

    while ((ext_flash_read_status(1) & 0x01) == 0x01) {
        if (polls++ >= 6400)
            break;
    }
}

/* The address bytes of a read, program or erase command, four on the 32 MB part. */
void ext_flash_send_address(uint32_t address) {
    if (ext_flash_type == EXT_FLASH_W25Q256)
        ext_flash_transfer((uint8_t)(address >> 24));
    ext_flash_transfer((uint8_t)(address >> 16));
    ext_flash_transfer((uint8_t)(address >> 8));
    ext_flash_transfer((uint8_t)address);
}

/* Read length bytes from address with command 0x03. */
void ext_flash_read(uint8_t *buffer, uint32_t address, uint16_t length) {
    uint16_t i;

    board_set_afe_chip_select_active(0);
    ext_flash_transfer(0x03);
    ext_flash_send_address(address);
    for (i = 0; i < length; i++)
        buffer[i] = ext_flash_transfer(0xff);
    board_set_afe_chip_select_active(1);
}

/* Program up to one 256-byte page. */
void ext_flash_write_page(uint8_t *buffer, uint32_t address, uint16_t length) {
    uint16_t i;

    ext_flash_write_enable();
    board_set_afe_chip_select_active(0);
    ext_flash_transfer(0x02);
    ext_flash_send_address(address);
    for (i = 0; i < length; i++)
        ext_flash_transfer(buffer[i]);
    board_set_afe_chip_select_active(1);
    ext_flash_wait_busy();
}

/* Program erased flash, split at page boundaries. */
void ext_flash_write_no_check(uint8_t *buffer, uint32_t address, uint16_t length) {
    uint16_t page_remain;

    page_remain = 256 - address % 256;
    if (length <= page_remain)
        page_remain = length;
    while (1) {
        ext_flash_write_page(buffer, address, page_remain);
        if (length == page_remain)
            break;
        else {
            buffer += page_remain;
            address += page_remain;
            length -= page_remain;
            if (length > 256)
                page_remain = 256;
            else
                page_remain = length;
        }
    }
}

/* Erase one 4 KB sector (sector number). */
void ext_flash_erase_sector(uint32_t sector) {
    sector *= 4096;
    ext_flash_write_enable();
    ext_flash_wait_busy();
    board_set_afe_chip_select_active(0);
    ext_flash_transfer(0x20);
    ext_flash_send_address(sector);
    board_set_afe_chip_select_active(1);
    ext_flash_wait_busy();
}

/* Write anywhere: each 4 KB sector is read; if the target bytes are not all erased the
   sector is erased and written back from the buffer with the new bytes in it. */
void ext_flash_write(uint8_t *buffer, uint32_t address, uint16_t length) {
    uint32_t sector;
    uint16_t offset;
    uint16_t remain;
    uint16_t i;
    uint8_t *sector_buffer;

    sector_buffer = ext_flash_sector_buffer;
    sector = address / 4096;
    offset = address % 4096;
    remain = 4096 - offset;
    if (length <= remain)
        remain = length;
    while (1) {
        ext_flash_read(sector_buffer, sector * 4096, 4096);
        for (i = 0; i < remain; i++) {
            if (sector_buffer[offset + i] != 0xff)
                break;
        }
        if (i < remain) {
            ext_flash_erase_sector(sector);
            for (i = 0; i < remain; i++)
                sector_buffer[i + offset] = buffer[i];
            ext_flash_write_no_check(sector_buffer, sector * 4096, 4096);
        } else
            ext_flash_write_no_check(buffer, address, remain);
        if (length == remain)
            break;
        else {
            sector++;
            offset = 0;
            buffer += remain;
            address += remain;
            length -= remain;
            if (length > 4096)
                remain = 4096;
            else
                remain = length;
        }
    }
}

/* Erase the whole chip with command 0xC7 and wait until it is done. */
void ext_flash_erase_chip(void) {
    ext_flash_write_enable();
    ext_flash_wait_busy();
    board_set_afe_chip_select_active(0);
    ext_flash_transfer(0xc7);
    board_set_afe_chip_select_active(1);
    ext_flash_wait_busy();
}

/* Erase one 64 KB block (block number). */
void ext_flash_erase_block(uint32_t block) {
    block *= 65536;
    ext_flash_write_enable();
    ext_flash_wait_busy();
    board_set_afe_chip_select_active(0);
    ext_flash_transfer(0xd8);
    ext_flash_send_address(block);
    board_set_afe_chip_select_active(1);
    ext_flash_wait_busy();
}
