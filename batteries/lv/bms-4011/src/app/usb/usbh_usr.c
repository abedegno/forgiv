/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* at: usb_user_initialize 0x080161A4, usb_user_device_attached 0x080161B2, usb_user_unrecovered_error 0x080161B4, usb_user_device_disconnected 0x080161B6, usb_user_reset_device 0x080161D0, usb_user_speed_detected 0x080161D2, usb_user_device_descriptor 0x080161D4, usb_user_address_assigned 0x080161D6, usb_user_configuration 0x080161D8, usb_user_manufacturer_string 0x080161F2, usb_user_product_string 0x080161F4, usb_user_serial_number 0x080161F6, usb_user_enumeration_done 0x080161F8, usb_user_device_not_supported 0x08016200, usb_user_input 0x08016202, usb_user_overcurrent 0x08016206, usb_get_filesystem_space 0x08016208, usb_write_record_dump 0x08016236, usb_validate_firmware_file 0x08016420, usb_user_application 0x0801654C, usb_update_check 0x0801693C, ext_flash_initialize 0x080318D4, ext_flash_erase_block 0x08031B00, ext_flash_write 0x08031A40, ext_flash_read 0x08031966, pb5_output_state 0x20000063, GPIO_ReadInputDataBit 0x08033110, usb_user_deinitialize 0x08016E20, firmware_clear_marker_and_reset 0x08016E2A, firmware_request 0x20000057, firmware_find_first_ready_peer 0x08016F22, firmware_find_next_ready_peer 0x08016F46, firmware_check_zh01 0x08016F70, firmware_can_ack 0x08017048, firmware_can_relay_poll 0x080170DE, firmware_flash_can_relay_poll 0x08017632, firmware_relay_poll 0x08017B96, firmware_flash_relay_poll 0x0801803E, usr_appstate 0x200001C8, usr_record_dump 0x200001C9, usr_init 0x200001CA, flash_erased 0x200001CB, can_ack_count 0x200001CC, can_last_ack 0x200001CD, can_start_ticks 0x200001CE, can_frame_phase 0x200001CF, can2_start_ticks 0x200001D0, can2_frame_phase 0x200001D1, relay_start_ticks 0x200001D2, relay_end_count 0x200001D3, relay2_start_ticks 0x200001D4, relay2_end_count 0x200001D5, record_dump_index 0x200001D6, usr_file_wait 0x200001D8, usr_reply 0x200001DA, flash_wait 0x200001DC, flash_reply 0x200001DE, can_ack_peer 0x200001E0, can_relay_state 0x200001E2, can_block_length 0x200001E4, can_sent 0x200001E6, can_block_index 0x200001E8, can_peer 0x200001EA, can_last_peer 0x200001EC, can_end_wait 0x200001EE, can_crc 0x200001F0, can_frame_length 0x200001F2, can_ack_timeout 0x200001F4, can_retries 0x200001F6, can2_relay_state 0x200001F8, can2_block_length 0x200001FA, can2_sent 0x200001FC, can2_block_index 0x200001FE, can2_relay_peer 0x20000200, can2_last_peer 0x20000202, can2_end_wait 0x20000204, can2_crc 0x20000206, can2_frame_length 0x20000208, can2_ack_timeout 0x2000020A, can2_retries 0x2000020C, relay_state 0x2000020E, relay_peer 0x20000210, relay_last_peer 0x20000212, relay_wait 0x20000214, relay_retries 0x20000216, relay2_state 0x20000218, relay2_peer 0x2000021A, relay2_last_peer 0x2000021C, relay2_wait 0x2000021E, relay2_retries 0x20000220, record_file_offset 0x20000224, usr_file_offset 0x20000228, usr_file_chunk 0x2000022C, flash_offset 0x20000230, flash_chunk 0x20000234, zh01_chunk 0x20000238, can_file_size 0x2000023C, can_relay_base 0x20000240, can_relay_cur 0x20000244, can_relay_end 0x20000248, can2_file_size 0x2000024C, can2_relay_base 0x20000250, can2_relay_cur 0x20000254, can2_relay_end 0x20000258, relay_base 0x2000025C, relay_cur 0x20000260, relay_end 0x20000264, relay_chunk 0x20000268, relay_block 0x2000026C, relay2_base 0x20000270, relay2_cur 0x20000274, relay2_end 0x20000278, relay2_chunk 0x2000027C, relay2_block 0x20000280, USR_cb 0x20000284, usr_buffer 0x20002278, usr_fatfs 0x20002678, usr_file_write 0x200028A8, record_file_name 0x20002AD0, usr_file_check 0x20002B04, usr_file_validate 0x20002D2C, usr_file_relay 0x20002F54, f_getfree 0x08036362, f_open 0x08035B84, f_read 0x08035D3E, f_unlink 0x080364E4, f_close 0x080360DA, f_mount 0x08035B3C, f_lseek 0x080360FA, f_write 0x08035EA2, f_rename 0x080366DA, crc32_init 0x08015334, crc_update 0x0801538E, CDC_StartReception 0x08039B36, CDC_ResumeTransfer 0x08039BC6, board_set_pb2 0x080235FC, board_set_pa8 0x08023618, strcpy 0x08039DCC, __2sprintf 0x08039CA0, strlen 0x08039E14, strncat 0x08039DA8, __aeabi_memclr4 0x08039F84, __aeabi_memcpy4 0x08039EDC, USART_ITConfig 0x0803484A, serial_rx_initialize 0x08014C78, serial_send 0x08015160, eeprom_read_record_byte 0x08021642, eeprom_clear_records 0x08021BE0, eeprom_write_word 0x0802166E, __aeabi_f2uiz 0x0803ACE8, os_task_delay 0x08034E36, OS_ENTER_CRITICAL 0x08034B88, OS_EXIT_CRITICAL 0x08034B8C, FLASH_Unlock 0x08032B16, FLASH_ClearFlag 0x08032F5A, FLASH_ProgramWord 0x08032CCE, shutdown_before_reset 0x08015B84, can_send_frame 0x0802AA88, protocol_crc16 0x08024140, _printf_percent 0x08014204, _printf_d 0x08014204, _printf_int_dec 0x08039D30, usb_active_class 0x20000055, firmware_ready 0x20000056, usb_class 0x20000058, usb_fs_mounted 0x2000005A, usb_cdc_started 0x2000005B, UserCb 0x200007F8, USB_OTG_Core 0x2000317C, USB_Host 0x2000372C, firmware_marker 0x08013FFC, update_status 0x200000EE, crc_running 0x20000040, crc_stored 0x20000044, crc_relay 0x20000048, crc_check 0x2000004C, remaining_capacity 0x2000019C, learned_capacity 0x2000018C, os_task_dly_idx 0x2000078A, update_comm_hold 0x200000E4, settings_initialized 0x200000DB, peer_records 0x20003DFC, pack_address 0x20000191, master_update_block_ready 0x200000E5, update_block_ready 0x200000E8, update_mode 0x200000E7, can_acks_expected 0x200000E9, relay_block_stage 0x200000EA, update_ack_received 0x200000EB, fw_length_ready 0x200000EC, update_end_received 0x200000ED, update_acknowledged 0x200000F0, update_timeout_ticks 0x200000F2, update_idle_ticks 0x200000F4, update_relay_finished 0x200000F9, can2_link_active 0x200000B2, master_rx_state 0x20000112, tx_length 0x200005BE, tx_sent 0x200005BF, can_reply_pending 0x20000686, can_update_done 0x20000687, coordination_reply 0x2000395C, update_path 0x200019FD, update_temp_path 0x20001A2F, firmware_update_payload 0x20001A61, firmware_relay_block 0x20001E6B, serial_rx_buffers 0x20000E95, inverter_dispatch_frame 0x080257D4 */
/* I follow USB host callbacks and firmware-file handling here; the filesystem and the serial and
   CAN links provide the data.
   Entry examples: usb_user_initialize, usb_user_application, firmware_relay_poll.
   4009 changes from 3022:
   - usb_write_record_dump writes one EEPROM event record a call to 0:Record.txt on the stick,
     400 records in all, when usr_record_dump is 1.
   - firmware_check_zh01 checks a received 0:ZH01.bin and renames it to 0:BMS_ARM.bin.
   - firmware_can_ack and firmware_can_relay_poll send the update to the other packs over CAN,
     as firmware_relay_poll does over USART1.
   - Before the reset that applies an update, the capacities are saved and the outputs switched
     off.
   name: I use this descriptive subsystem filename; I have no original filename evidence. */
#include "bms_usb_usr_types.h"

uchar usr_appstate = 0;
uchar usr_record_dump = 0;
uchar usr_init = 0;
uchar flash_erased = 0;
uchar can_ack_count = 0;
uchar can_last_ack = 0;
uchar can_start_ticks = 0;
uchar can_frame_phase = 0;
uchar can2_start_ticks = 0;
uchar can2_frame_phase = 0;
uchar relay_start_ticks = 0;
uchar relay_end_count = 0;
uchar relay2_start_ticks = 0;
uchar relay2_end_count = 0;
ushort record_dump_index = 0;
ushort usr_file_wait = 0;
uchar usr_reply[2] = {0};
ushort flash_wait = 0;
uchar flash_reply[2] = {0};
ushort can_ack_peer = 0;
ushort can_relay_state = 0x20;
ushort can_block_length = 0x400;
ushort can_sent = 0;
ushort can_block_index = 0;
ushort can_peer = 0;
ushort can_last_peer = 0;
ushort can_end_wait = 0;
ushort can_crc = 0;
ushort can_frame_length = 0;
ushort can_ack_timeout = 0;
ushort can_retries = 0;
ushort can2_relay_state = 0x20;
ushort can2_block_length = 0x400;
ushort can2_sent = 0;
ushort can2_block_index = 0;
ushort can2_relay_peer = 0;
ushort can2_last_peer = 0;
ushort can2_end_wait = 0;
ushort can2_crc = 0;
ushort can2_frame_length = 0;
ushort can2_ack_timeout = 0;
ushort can2_retries = 0;
ushort relay_state = 0;
ushort relay_peer = 0;
ushort relay_last_peer = 0;
ushort relay_wait = 0;
ushort relay_retries = 0;
ushort relay2_state = 0;
ushort relay2_peer = 0;
ushort relay2_last_peer = 0;
ushort relay2_wait = 0;
ushort relay2_retries = 0;
uint record_file_offset = 0;
uint usr_file_offset = 0;
uint usr_file_chunk = 0x400;
uint flash_offset = 0;
uint flash_chunk = 0x400;
uint zh01_chunk = 0x400;
uint can_file_size = 0;
uint can_relay_base = 0;
uint can_relay_cur = 0;
uint can_relay_end = 0;
uint can2_file_size = 0;
uint can2_relay_base = 0;
uint can2_relay_cur = 0;
uint can2_relay_end = 0;
uint relay_base = 0;
uint relay_cur = 0;
uint relay_end = 0;
uint relay_chunk = 0x400;
uint relay_block = 0;
uint relay2_base = 0;
uint relay2_cur = 0;
uint relay2_end = 0;
uint relay2_chunk = 0x400;
uint relay2_block = 0;

uchar usr_buffer[0x400];
FATFS usr_fatfs;
FIL usr_file_write;
char record_file_name[52];
FIL usr_file_check;
FIL usr_file_validate;
FIL usr_file_relay;

/* One 18-byte EEPROM event record, as eeprom_log_write_event stores it. */
typedef struct {
    uchar date[6];
    uchar reserved6[6];
    short value_a;
    short value_b;
    uchar reserved16[4];
} EventRecord;

extern uchar usb_active_class;
extern uchar firmware_ready;
extern uchar usb_class;
extern uchar usb_fs_mounted;
extern uchar usb_cdc_started;
extern uchar UserCb[];
extern uchar USB_OTG_Core[];
extern uchar USB_Host[];
extern short firmware_marker;
extern uchar update_status;
extern uint crc_running;
extern uint crc_stored;
extern uint crc_relay;
extern uint crc_check;
extern float remaining_capacity;
extern float learned_capacity;
extern uchar os_task_dly_idx;
extern uchar update_comm_hold;
extern uchar settings_initialized;
extern uchar peer_records[];
extern uchar pack_address;
extern uchar master_update_block_ready;
extern uchar update_block_ready;
extern uchar update_mode;
extern uchar can_acks_expected;
extern uchar relay_block_stage;
extern uchar update_ack_received;
extern uchar fw_length_ready;
extern uchar update_end_received;
extern uchar update_acknowledged;
extern ushort update_timeout_ticks;
extern ushort update_idle_ticks;
extern uchar update_relay_finished;
extern uchar can2_link_active;
extern ushort master_rx_state;
extern uchar tx_length;
extern uchar tx_sent;
extern uchar can_reply_pending;
extern uchar can_update_done;
extern uchar coordination_reply[2];
extern char update_path[];
extern char update_temp_path[];
extern uchar firmware_update_payload[];
extern uchar firmware_relay_block[];
extern uchar serial_rx_buffers[];

uint crc32_init(uint *);
void crc_update(uint *, uchar *, ushort);
int sprintf(char *, const char *, ...);
uint strlen(const char *);
char *strncat(char *, const char *, uint);
uint CDC_StartReception(uchar *);
uint CDC_ResumeTransfer(uchar *, uchar *);
uchar eeprom_read_record_byte(ushort);
void eeprom_clear_records(void);
void eeprom_write_word(int, ushort);
void shutdown_before_reset(void);
void can_send_frame(uchar, uchar, uchar *, uchar);
ushort protocol_crc16(uchar *, ushort);
ushort firmware_find_first_ready_peer(void);
ushort firmware_find_next_ready_peer(ushort current_peer);

static __inline void put_status(uchar *p, uchar value) {
    *(uchar *)p = value;
}

/* match: stores through this value-first helper take the value in r0 and do not share the
   constant with the plain stores of the function */
static __inline void set_value(uchar value, uchar *p) {
    *p = value;
}
/* Latch the first USB host initialization. */
void usb_user_initialize(void)
{
    if (usr_init == 0) {
        usr_init = 1;
    }
}

/* No application action on device attachment. */
void usb_user_device_attached(void)
{
}

/* No application action for an unrecovered host error. */
void usb_user_unrecovered_error(void)
{
}

/* DeviceDisconnected callback clears transfer state and selects class 2. */
void usb_user_device_disconnected(void)
{
    firmware_ready = 0;
    usb_fs_mounted = 0;
    usb_cdc_started = 0;
    usb_active_class = 0;
    usb_class = 2;
}

/* No application action during device reset. */
void usb_user_reset_device(void)
{
}

/* No application action when device speed is reported. */
void usb_user_speed_detected(void)
{
}

/* No application action when the device descriptor arrives. */
void usb_user_device_descriptor(void)
{
}

/* No application action when the USB address is assigned. */
void usb_user_address_assigned(void)
{
}

/* ConfigurationDescAvailable callback selects interface class 8 or 2. */
void usb_user_configuration(undefined4 configuration_descriptor, int interface_descriptor)
{
    char interface_class;
    interface_class = *(char *)(interface_descriptor + 5);
    if (interface_class == '\b') {
        usb_class = 8;
    } else if (interface_class == '\x02') {
        usb_class = interface_class;
        CDC_StartReception(USB_OTG_Core);
        return;
    }
}

/* No application action for the manufacturer string. */
void usb_user_manufacturer_string(void)
{
}

/* No application action for the product string. */
void usb_user_product_string(void)
{
}

/* No application action for the serial-number string. */
void usb_user_serial_number(void)
{
}

void inverter_dispatch_frame(unsigned char *frame);

/* EnumerationDone callback: installs the receive-handler entry, the inverter frame
   dispatcher (4009 wrote its own address, 0x0802837D, as a number). */
void usb_user_enumeration_done(void)
{
    *(uint *)(UserCb + 4) = (uint)inverter_dispatch_frame;
}

/* No application action for an unsupported device. */
void usb_user_device_not_supported(void)
{
}

/* UserInput callback returns the original value 1. */
undefined4 usb_user_input(void)
{
    return 1;
}

/* No application action in the host overcurrent callback. */
void usb_user_overcurrent(void)
{
}

/* Returns total and free KiB from FatFS cluster counts. */
int usb_get_filesystem_space(int path, int *total_kib, int *free_kib) {
    int result, free_sectors, total_sectors;
    FATFS *fs_info;
    int free_clusters = 0;
    result = f_getfree((const TCHAR *)path, (DWORD *)&free_clusters, &fs_info);
    if (result == 0) {
        total_sectors = (fs_info->n_fatent - 2) * fs_info->csize;
        free_sectors = fs_info->csize * free_clusters;
        *total_kib = (uint)total_sectors >> 1;
        *free_kib = (uint)free_sectors >> 1;
    }
    return result;
}

/* Appends one EEPROM event record as text to 0:Record.txt: the first record is the count,
   the others are the date bytes, the event bytes and the two values, each followed by "__". */
void usb_write_record_dump(void) {
    EventRecord record;
    uchar raw[20] = {0};
    char line[80] = {0};
    char text[8];
    uchar i = 0;
    uint written = 0;
    uchar delay;
    int result;

    for (i = 0; i < 18; i++) {
        raw[i] = eeprom_read_record_byte(i + record_dump_index * 18 + 0xc000);
        for (delay = 0; delay < 5; delay++) {
        }
    }
    record = *(EventRecord *)raw;
    if (record_dump_index == 0) {
        sprintf(text, "%d", raw[0] << 8 | raw[1]);
        strncat(line, text, strlen(text));
    } else {
        for (i = 0; i < 6; i++) {
            sprintf(text, "%d", raw[i]);
            strncat(line, text, strlen(text));
            text[0] = '_';
            text[1] = '_';
            strncat(line, text, 2);
        }
        text[0] = '_';
        text[1] = '_';
        strncat(line, text, 2);
        for (i = 6; i < 11; i++) {
            sprintf(text, "%d", raw[i]);
            strncat(line, text, strlen(text));
            text[0] = '_';
            text[1] = '_';
            strncat(line, text, 2);
        }
        text[0] = '_';
        text[1] = '_';
        strncat(line, text, 2);
        if (record.value_a >= 0) {
            sprintf(text, "%d", (ushort)record.value_a);
        } else {
            sprintf(text, "%d", record.value_a);
        }
        strncat(line, text, strlen(text));
        text[0] = '_';
        text[1] = '_';
        strncat(line, text, 2);
        if (record.value_b >= 0) {
            sprintf(text, "%d", (ushort)record.value_b);
        } else {
            sprintf(text, "%d", record.value_b);
        }
        strncat(line, text, strlen(text));
        text[0] = '/';
        text[1] = '/';
        strncat(line, text, 2);
    }
    record_dump_index++;
    strcpy(record_file_name, "0:Record.txt");
    result = f_open(&usr_file_write, record_file_name, 0x12);
    if (result == 0)
        result = f_lseek(&usr_file_write, record_file_offset);
    if (result == 0) {
        f_write(&usr_file_write, line, 80, &written);
        record_file_offset += 80;
    } else {
        record_file_offset = 0;
    }
    f_close(&usr_file_write);
    if (record_dump_index >= 400) {
        record_dump_index = 0;
        record_file_offset = 0;
        usr_record_dump = 0;
    }
}

/* Checks firmware version, magic and CRC before accepting the file. */
void usb_validate_firmware_file(void) {
    int read_result;
    ushort expected_version;
    ushort i;
    uint br = 0;
    uint chunk = 0x400;
    if (firmware_ready == 0 && f_open(&usr_file_validate, "0:BMS_ARM.bin", 1) == 0) {
        expected_version = (ushort)firmware_marker;
        read_result = f_read(&usr_file_validate, usr_buffer, chunk, &br);
        if (read_result == 0 && (ushort)(usr_buffer[2] + usr_buffer[3] * 0x100) == 0x5566) {
            if (usr_buffer[0] + usr_buffer[1] * 0x100 != expected_version) {
                crc32_init(&crc_running);
                crc_update(&crc_running, usr_buffer, chunk);
                for (i = 1; i < (usr_file_validate.obj.objsize + 0x3ff) >> 10; i++) {
                    if (((usr_file_validate.obj.objsize + 0x3ff) >> 10) - 1 == i) {
                        chunk = usr_file_validate.obj.objsize & 0x3ff;
                        if (chunk == 0)
                            chunk = 0x400;
                    } else
                        chunk = 0x400;
                    f_read(&usr_file_validate, usr_buffer, chunk, &br);
                    if (((usr_file_validate.obj.objsize + 0x3ff) >> 10) - 1 != i)
                        crc_update(&crc_running, usr_buffer, chunk);
                }
                {
                    uint w = usr_buffer[9] + (uint)usr_buffer[6] * 0x1000000U +
                             (usr_buffer[7] * 0x10000 + usr_buffer[8] * 0x100);
                    crc_stored = w;
                }
                crc_running = ~crc_running;
                if (crc_running == crc_stored)
                    firmware_ready = 1;
                else {
                    update_status = 0;
                    f_unlink("0:BMS_ARM.bin");
                }
            } else {
                update_status = 0;
                f_unlink("0:BMS_ARM.bin");
            }
        }
        f_close(&usr_file_validate);
    }
}

void ext_flash_initialize(void);
void ext_flash_erase_block(uint block);
void ext_flash_write(uchar *data, uint address, uint length);
void ext_flash_read(uchar *data, uint address, ushort length);
extern uchar firmware_request;
extern uchar pb5_output_state;
uchar GPIO_ReadInputDataBit(void *, ushort);

/* Services CDC or mass-storage firmware receive, record dumps and file operations. With PB5
   high the update goes through the external flash instead (usb_update_check). */
int usb_user_application(void) {
    int result;
    uint bytes = 0;
    uint br;
    ushort i = 0;
    if (usr_appstate == 0) {
        if (usb_class == 2) {
            usb_active_class = 2;
            if (usb_cdc_started == 0)
                CDC_ResumeTransfer(USB_OTG_Core, USB_Host);
            usb_cdc_started = 1;
        } else if (usb_class == 8) {
            usb_active_class = 8;
            if (usb_fs_mounted == 0) {
                if (f_mount(&usr_fatfs, "0:", 0) != 0)
                    return -1;
                usb_validate_firmware_file();
                usb_fs_mounted = 1;
            }
            if (usr_record_dump == 1) {
                usb_write_record_dump();
            } else if (usr_record_dump == 2) {
                eeprom_clear_records();
                usr_record_dump = 0;
            }
            /* match: the pin state goes through a word-sized local */
            { uint st = GPIO_ReadInputDataBit((void *)0x40010C00, 0x20); pb5_output_state = st; }
            if (!pb5_output_state) {
            if (pack_address == 0) {
                if (master_update_block_ready == 1) {
                    board_set_pb2(1);
                    strcpy(update_temp_path, "0:ZH01.bin");
                    if (can_update_done == 1) {
                        can_update_done = 0;
                        usr_file_offset = 0;
                    }
                    if (usr_file_offset == 0)
                        f_unlink(update_temp_path);
                    result = f_open(&usr_file_write, update_temp_path, 0x12);
                    if (result == 0)
                        result = f_lseek(&usr_file_write, usr_file_offset);
                    if (result == 0) {
                        f_write(&usr_file_write, firmware_update_payload, 0x400, &br);
                        tx_length = 2;
                        coordination_reply[0] = 0x4f;
                        coordination_reply[1] = 0x4b;
                        master_update_block_ready = 0;
                        update_status = 5;
                        usr_file_offset += 0x400;
                    } else {
                        master_update_block_ready = 0;
                        put_status(&tx_length, 2);
                        coordination_reply[0] = 0x4e;
                        coordination_reply[1] = 0x4f;
                        update_status = 0;
                    }
                    f_close(&usr_file_write);
                    if (master_update_block_ready == 0) {
                        for (i = 0; i < 0x400; i++)
                            firmware_update_payload[i] = 0;
                        can_reply_pending = 1;
                        master_update_block_ready = 0;
                        tx_sent = 0;
                        USART_ITConfig(0x40004800, 0x727, 1);
                    }
                } else if (fw_length_ready == 1) {
                    fw_length_ready = 0;
                    update_comm_hold = 0;
                    update_acknowledged = 0;
                    update_mode = 1;
                    master_rx_state = 0;
                    serial_rx_initialize(0, 150);
                }
            } else if (update_block_ready == 1) {
                if (can2_link_active) {
                    for (i = 0; i < 0x400; i++)
                        firmware_relay_block[i] = firmware_update_payload[i];
                } else {
                    board_set_pa8(1);
                    for (i = 0; i < 0x400; i++)
                        firmware_relay_block[i] = firmware_update_payload[i + 4];
                }
                strcpy(update_temp_path, "0:ZH02.bin");
                strcpy(update_path, "0:BMS_ARM.bin");
                if (can_update_done == 1) {
                    can_update_done = 0;
                    usr_file_offset = 0;
                }
                if (usr_file_offset == 0) {
                    f_unlink(update_path);
                    f_unlink(update_temp_path);
                }
                result = f_open(&usr_file_write, update_temp_path, 0x12);
                if (result == 0)
                    result = f_lseek(&usr_file_write, usr_file_offset);
                if (result == 0) {
                    f_write(&usr_file_write, firmware_relay_block, 0x400, &br);
                    usr_reply[0] = 0x4f;
                    usr_reply[1] = 0x4b;
                    update_block_ready = 0;
                    usr_file_offset += 0x400;
                    update_status = 1;
                } else {
                    update_block_ready = 0;
                    usr_reply[0] = 0x4e;
                    usr_reply[1] = 0x4f;
                    update_status = 2;
                }
                f_close(&usr_file_write);
                if (update_block_ready == 0) {
                    for (i = 0; i < 0x400; i++) {
                        firmware_update_payload[i + 4] = 0;
                        firmware_relay_block[i] = 0;
                    }
                    update_block_ready = 0;
                    tx_sent = 0;
                    if (can2_link_active)
                        can_reply_pending = 1;
                    else
                        serial_send(0, usr_reply, 2);
                }
            } else if (update_end_received == 1 && usr_file_wait++ > 200) {
                usr_file_wait = 200;
                if (f_open(&usr_file_check, update_temp_path, 1) == 0) {
                    crc32_init(&crc_check);
                    for (i = 0; i < (usr_file_check.obj.objsize + 0x3ff) >> 10; i++) {
                        if (((usr_file_check.obj.objsize + 0x3ff) >> 10) - 1 == i) {
                            usr_file_chunk = usr_file_check.obj.objsize & 0x3ff;
                            if (usr_file_chunk == 0)
                                usr_file_chunk = 0x400;
                        } else
                            usr_file_chunk = 0x400;
                        f_read(&usr_file_check, usr_buffer, usr_file_chunk, &bytes);
                        if (((usr_file_check.obj.objsize + 0x3ff) >> 10) - 1 != i)
                            crc_update(&crc_check, usr_buffer, usr_file_chunk);
                    }
                    crc_check = ~crc_check;
                    crc_relay = usr_buffer[9] + usr_buffer[6] * 0x1000000U +
                                (usr_buffer[7] * 0x10000 + usr_buffer[8] * 0x100);
                    if (crc_check == crc_relay) {
                        f_unlink(update_path);
                        f_rename(update_temp_path, update_path);
                    }
                }
                f_close(&usr_file_check);
                f_unlink(update_temp_path);
                usr_reply[0] = 0x4f;
                usr_reply[1] = 0x4b;
                update_end_received = 0;
                tx_sent = 0;
                serial_send(0, usr_reply, 2);
                update_relay_finished = 1;
            }
            }
        }
    }
    return 0;
}

/* 4010: with PB5 set (no USB stick) the firmware update is staged in the external SPI flash:
   the master writes ZH01 blocks from USART1, a slave writes the relayed blocks, and the image is
   checked (CRC32 and "BMS" header) before the marker block at 0x3FF00 is written. */
/* match: keeps the constant of the erased flag out of the shared constants */
static __inline void flash_mark_erased(uchar value) {
    flash_erased = value;
}
static __inline void set_byte(int i, uchar v) { usr_buffer[i] = v; }

/* New in 4010: the firmware receive for boards where PB5 reads high, with the external SPI
   flash in place of the USB file. Blocks of 1024 bytes are written to the flash. At the end
   the image is read back and its CRC-32 checked against the one in its last block, which
   must also start with "BMS". A good image gets a 14-byte marker at 0x3FF00 ("BMS", "3.5",
   CRC, length). Pack 0 then starts the relay to the other packs, and another pack requests
   the reset. */
int usb_update_check(void)
{
    int result = 0;
    ushort i = 0;
    uint address = 0;
    pb5_output_state = GPIO_ReadInputDataBit((void *)0x40010C00, 0x20);
    if (pb5_output_state == 0)
        return 0;
    {
        /* match: an unread comparison in the condition keeps the file's data base in a register
           from here */
        if (pack_address == 0) {
            if (can_update_done == 1 && flash_erased == 0) {
                ext_flash_initialize();
                ext_flash_erase_block(0);
                ext_flash_erase_block(1);
                ext_flash_erase_block(2);
                ext_flash_erase_block(3);
                can_update_done = 0;
                flash_mark_erased(1);
            }
            if (master_update_block_ready == 1) {
                board_set_pb2(1);
                if (can_update_done == 1)
                    flash_offset = 0;
                if (flash_offset == 0 && flash_erased == 0) {
                    ext_flash_initialize();
                    ext_flash_erase_block(0);
                    ext_flash_erase_block(1);
                    ext_flash_erase_block(2);
                    ext_flash_erase_block(3);
                    can_update_done = 0;
                    flash_mark_erased(1);
                }
                ext_flash_write(firmware_update_payload, flash_offset, 0x400);
                tx_length = 2;
                coordination_reply[0] = 0x4f;
                coordination_reply[1] = 0x4b;
                master_update_block_ready = 0;
                put_status(&update_status, 5);
                flash_offset += 0x400;
                for (i = 0; i < 0x400; i++)
                    firmware_update_payload[i] = 0;
                set_value(1, &can_reply_pending);
                master_update_block_ready = 0;
                tx_sent = 0;
                USART_ITConfig(0x40004800, 0x727, 1);
            } else if (fw_length_ready == 1) {
                crc32_init(&crc_check);
                for (i = 0; i < (flash_offset + 0x3ff) >> 10; i++) {
                    if (((flash_offset + 0x3ff) >> 10) - 1 == i) {
                        flash_chunk = flash_offset & 0x3ff;
                        if (flash_chunk == 0)
                            flash_chunk = 0x400;
                    } else
                        flash_chunk = 0x400;
                    ext_flash_read(usr_buffer, address, flash_chunk);
                    if (((flash_offset + 0x3ff) >> 10) - 1 != i)
                        crc_update(&crc_check, usr_buffer, flash_chunk);
                    address += flash_chunk;
                }
                crc_check = ~crc_check;
                crc_relay = usr_buffer[9] + usr_buffer[6] * 0x1000000U +
                            (usr_buffer[7] * 0x10000 + usr_buffer[8] * 0x100);
                if (crc_check == crc_relay && usr_buffer[0] == 'B' && usr_buffer[1] == 'M' &&
                    usr_buffer[2] == 'S') {
                    usr_buffer[0] = 'B'; /* 4011 (5.06u6 keeps the store although the byte was just tested) */
                    usr_buffer[1] = 'M';
                    set_byte(2, 'S');
                    usr_buffer[3] = '3';
                    usr_buffer[4] = '.';
                    usr_buffer[5] = '5';
                    usr_buffer[6] = crc_check >> 24;
                    usr_buffer[7] = crc_check >> 16;
                    usr_buffer[8] = crc_check >> 8;
                    usr_buffer[9] = crc_check;
                    usr_buffer[10] = flash_offset >> 24;
                    usr_buffer[11] = flash_offset >> 16;
                    usr_buffer[12] = flash_offset >> 8;
                    usr_buffer[13] = flash_offset;
                    ext_flash_write(usr_buffer, 0x3ff00, 0xe);
                    set_value(1, &update_mode);
                }
                fw_length_ready = 0;
                update_comm_hold = 0;
                update_acknowledged = 0;
                flash_offset = 0;
                master_rx_state = 0;
                serial_rx_initialize(0, 150);
            }
        } else {
            if (can_update_done == 1 && flash_erased == 0) {
                ext_flash_initialize();
                ext_flash_erase_block(0);
                ext_flash_erase_block(1);
                ext_flash_erase_block(2);
                ext_flash_erase_block(3);
                can_update_done = 0;
                flash_mark_erased(1);
            }
            if (update_block_ready == 1) {
                if (can2_link_active) {

                    for (i = 0; i < 0x400; i++)
                        firmware_relay_block[i] = firmware_update_payload[i];
                } else {
                    board_set_pa8(1);
                    { uint z; z = (uint)(update_block_ready == 1); }
                    for (i = 0; i < 0x400; i++)
                        firmware_relay_block[i] = firmware_update_payload[i + 4];
                }
                if (flash_offset == 0 && flash_erased == 0) {
                    /* match (progress): an unread update_block_ready test puts its address in r8, as in the image */
                    { uint z; z = (uint)(update_block_ready == 1); }
                    ext_flash_initialize();
                    ext_flash_erase_block(0);
                    ext_flash_erase_block(1);
                    ext_flash_erase_block(2);
                    ext_flash_erase_block(3);
                    can_update_done = 0;
                    flash_mark_erased(1);
                }
                if (result == 0) {
                    ext_flash_write(firmware_relay_block, flash_offset, 0x400);
                    flash_reply[0] = 0x4f;
                    flash_reply[1] = 0x4b;
                    update_block_ready = 0;
                    flash_offset += 0x400;
                    put_status(&update_status, 1);
                } else {
                    update_block_ready = 0;
                    flash_reply[0] = 0x4e;
                    flash_reply[1] = 0x4f;
                    put_status(&update_status, 2);
                }
                if (update_block_ready == 0) {
                    for (i = 0; i < 0x400; i++) {
                        firmware_update_payload[i + 4] = 0;
                        firmware_relay_block[i] = 0;
                    }
                    update_block_ready = 0;
                    tx_sent = 0;
                    if (can2_link_active)
                        set_value(1, &can_reply_pending);
                    else
                        serial_send(0, flash_reply, 2);
                }
            } else if (update_end_received == 1 && flash_wait++ > 200) {
                flash_wait = 200;
                crc32_init(&crc_check);
                for (i = 0; i < (flash_offset + 0x3ff) >> 10; i++) {
                    if (((flash_offset + 0x3ff) >> 10) - 1 == i) {
                        { uint z; z = (uint)((0x4f << can_update_done) == 0); }
                        flash_chunk = flash_offset & 0x3ff;
                        if (flash_chunk == 0)
                            flash_chunk = 0x400;
                    } else
                        flash_chunk = 0x400;
                    ext_flash_read(usr_buffer, address, flash_chunk);
                    if (((flash_offset + 0x3ff) >> 10) - 1 != i)
                        crc_update(&crc_check, usr_buffer, flash_chunk);
                    address += flash_chunk;
                }
                crc_check = ~crc_check;
                crc_relay = usr_buffer[9] + usr_buffer[6] * 0x1000000U +
                            (usr_buffer[7] * 0x10000 + usr_buffer[8] * 0x100);
                if (crc_check == crc_relay && usr_buffer[0] == 'B' && usr_buffer[1] == 'M' &&
                    usr_buffer[2] == 'S') {
                    set_byte(0, 'B'); /* 4011 (5.06u6 keeps the store although the byte was just tested) */
                    set_byte(1, 'M');
                    usr_buffer[2] = 0;
                    usr_buffer[2] = 'S';
                    usr_buffer[3] = '3';
                    usr_buffer[4] = '.';
                    usr_buffer[5] = '5';
                    usr_buffer[6] = crc_check >> 24;
                    usr_buffer[7] = crc_check >> 16;
                    usr_buffer[8] = crc_check >> 8;
                    usr_buffer[9] = crc_check;
                    usr_buffer[10] = flash_offset >> 24;
                    usr_buffer[11] = flash_offset >> 16;
                    usr_buffer[12] = flash_offset >> 8;
                    usr_buffer[13] = flash_offset;
                    ext_flash_write(usr_buffer, 0x3ff00, 0xe);
                    set_value(1, &firmware_request);
                }
                flash_reply[0] = 0x4f;
                flash_reply[1] = 0x4b;
                tx_sent = 0;
                serial_send(0, flash_reply, 2);
                os_task_delay(os_task_dly_idx, 100, 20);
                flash_offset = 0;
            }
        }
    }
    return 0;
}

/* Clear the USB application inhibit flag during deinitialization. */
void usb_user_deinitialize(void)
{
    usr_appstate = 0;
}

extern uchar firmware_request;

/* Saves the capacities, clears the firmware marker word and requests a reset, so the
   bootloader applies the update. */
void firmware_clear_marker_and_reset(void)
{
    uint *flash;
    if (firmware_ready == 1 || firmware_request == 1) {
        if (settings_initialized == 1) {
            eeprom_write_word(6, (uint)remaining_capacity);
            eeprom_write_word(0x12, (uint)learned_capacity);
            os_task_delay(os_task_dly_idx, 100, 10);
        }
        OS_ENTER_CRITICAL();
        FLASH_Unlock();
        FLASH_ClearFlag(0x35);
        flash = (uint *)&firmware_marker;
        FLASH_ProgramWord(flash, 0);
        OS_EXIT_CRITICAL();
        if (*flash == 0) {
            shutdown_before_reset();
            __disable_fiq();
            *(volatile uint *)0xE000ED0C = (*(volatile uint *)0xE000ED0C & 0x700) | 0x05FA0004;
            __dsb(0xf);
            do {
            } while (true);
        }
    }
}

/* Finds the first peer index 1 to 5 with a ready reply word. */
ushort firmware_find_first_ready_peer(void) {
    ushort i;
    for (i = 1; i < 6; i++) {
        if (*(__packed ushort *)(peer_records + i * 0x97) == 1)
            return i;
        if (i == 5)
            return 0;
    }
    return 0;
}

/* Finds the next ready peer or retains the current peer index. */
ushort firmware_find_next_ready_peer(ushort current_peer) {
    ushort i;
    for (i = current_peer + 1; i < 6; i++) {
        if (*(__packed ushort *)(peer_records + i * 0x97) == 1)
            return i;
        if (i == 5)
            return current_peer;
    }
    return 0;
}

/* Checks 0:ZH01.bin's CRC; a good file replaces 0:BMS_ARM.bin. The temporary file is removed
   either way, and the update is marked done. */
void firmware_check_zh01(void) {
    ushort i = 0;
    uint br;
    strcpy(update_temp_path, "0:ZH01.bin");
    strcpy(update_path, "0:BMS_ARM.bin");
    if (f_open(&usr_file_relay, update_temp_path, 1) == 0) {
        crc32_init(&crc_running);
        for (; i < (usr_file_relay.obj.objsize + 0x3ff) >> 10; i++) {
            if (((usr_file_relay.obj.objsize + 0x3ff) >> 10) - 1 == i) {
                zh01_chunk = usr_file_relay.obj.objsize & 0x3ff;
                if (zh01_chunk == 0)
                    zh01_chunk = 0x400;
            } else
                zh01_chunk = 0x400;
            f_read(&usr_file_relay, usr_buffer, zh01_chunk, &br);
            if (((usr_file_relay.obj.objsize + 0x3ff) >> 10) - 1 != i)
                crc_update(&crc_running, usr_buffer, zh01_chunk);
        }
        crc_stored = usr_buffer[9] + usr_buffer[6] * 0x1000000U +
                     (usr_buffer[7] * 0x10000 + usr_buffer[8] * 0x100);
        crc_running = ~crc_running;
        if (crc_running == crc_stored) {
            f_unlink(update_path);
            f_rename(update_temp_path, update_path);
        }
    }
    f_close(&usr_file_relay);
    f_unlink(update_temp_path);
    update_relay_finished = 1;
}

/* Counts CAN acknowledgements of an update frame (codes 0x25 and 0x26) from the expected peer,
   moving to the next peer on each, and flags update_ack_received once every peer has answered. */
void firmware_can_ack(uint code, uint peer) {
    if (can_last_ack != code) {
        can_ack_count = 0;
    }
    if (code == 0x26) {
        if (update_relay_finished == 0) {
            update_timeout_ticks = 0;
            update_idle_ticks = 0;
        }
        if (can_ack_peer == peer) {
            can_ack_count++;
            can_ack_peer = firmware_find_next_ready_peer(can_ack_peer);
        }
        if (can_acks_expected == can_ack_count) {
            can_ack_count = 0;
            update_ack_received = 1;
        }
    } else if (code == 0x25) {
        if (update_relay_finished == 0) {
            update_timeout_ticks = 0;
            update_idle_ticks = 0;
        }
        if (can_ack_peer == peer) {
            can_ack_count++;
            can_ack_peer = firmware_find_next_ready_peer(can_ack_peer);
        }
        if (can_acks_expected == can_ack_count) {
            can_ack_count = 0;
            update_ack_received = 1;
            can_ack_peer = firmware_find_first_ready_peer();
        }
    } else {
        can_ack_count = 0;
        can_ack_peer = firmware_find_first_ready_peer();
    }
    can_last_ack = code;
}

/* Sends 0:ZH01.bin to the other packs over CAN: announce (0x20), size (0x21), erase (0x23),
   256-byte blocks (0x24 and 0x25, acknowledged by each peer), end (0x26), then check and
   rename the file (0x27). */
void firmware_can_relay_poll(void) {
    ushort i = 0;
    uint br;
    uchar frame[8] = {0};
    ushort sent;
    uint total;

    switch (can_relay_state) {
    case 0x20:
        can_start_ticks++;
        if (can_start_ticks >= 9) {
            can_start_ticks = 9;
            can_relay_state = 0x21;
            can_frame_phase = 0;
            crc32_init(&crc_relay);
            can_peer = firmware_find_first_ready_peer();
        }
        if (can_start_ticks <= 2) {
            can_peer = firmware_find_first_ready_peer();
            can_acks_expected = 0;
            if (can_peer == 0) {
                can_relay_state = 0x27;
                update_ack_received = 1;
            }
        }
        if (can_start_ticks >= 8) {
            br = 0;
            if (f_open(&usr_file_relay, "0:ZH01.bin", 1) == 0) {
                can_relay_cur = can_relay_base;
                can_relay_end = can_relay_base + ((usr_file_relay.obj.objsize + 1) >> 1);
                can_block_index = 0;
                can_file_size = usr_file_relay.obj.objsize;
            }
        }
        if (can_start_ticks >= 3 && can_start_ticks <= 7) {
            frame[0] = can_peer;
            frame[1] = 0x20;
            frame[2] = 0;
            frame[3] = 2;
            frame[4] = 0;
            frame[5] = 1;
            can_crc = protocol_crc16(frame, 6);
            frame[6] = can_crc >> 8;
            frame[7] = can_crc;
            can_send_frame(can_peer, 0x20, frame, 8);
            can_last_peer = can_peer;
            can_peer = firmware_find_next_ready_peer(can_peer);
            can_acks_expected++;
            if (can_peer == can_last_peer) {
                can_start_ticks = 7;
            }
        }
        break;
    case 0x21:
        if (can_frame_phase == 0) {
            frame[0] = can_peer;
            frame[1] = 0x21;
            frame[2] = 0;
            frame[3] = 4;
            frame[4] = can_file_size >> 24;
            frame[5] = can_file_size >> 16;
            frame[6] = can_file_size >> 8;
            frame[7] = can_file_size;
            can_frame_length = 10;
            can_send_frame(can_peer, 0x21, frame, 8);
            can_crc = protocol_crc16(frame, 8);
            can_frame_phase++;
        } else if (can_frame_phase == 1) {
            frame[0] = can_crc >> 8;
            frame[1] = can_crc;
            can_frame_phase = 0;
            can_send_frame(can_peer, 0x21, frame, 2);
            can_last_peer = can_peer;
            can_peer = firmware_find_next_ready_peer(can_peer);
            if (can_peer == can_last_peer) {
                can_relay_state = 0x23;
                can_frame_phase = 0;
                can_block_index = 0;
                can_start_ticks = 0;
                can_peer = firmware_find_first_ready_peer();
            } else {
                can_relay_state = 0x21;
                can_frame_phase = 0;
            }
        }
        break;
    case 0x23:
        if (can_start_ticks++ == 0) {
            can_peer = firmware_find_first_ready_peer();
        }
        if (can_retries) {
            if (can_frame_phase == 0) {
                frame[0] = can_peer;
                frame[1] = 0x23;
                frame[2] = 0;
                frame[3] = 4;
                frame[4] = 0;
                frame[5] = 0;
                frame[6] = 0;
                frame[7] = 0;
                can_send_frame(can_peer, 0x23, frame, 8);
                can_crc = protocol_crc16(frame, 8);
                can_frame_phase++;
            } else if (can_frame_phase == 1) {
                frame[0] = can_crc >> 8;
                frame[1] = can_crc;
                can_frame_phase = 0;
                can_send_frame(can_peer, 0x23, frame, 2);
                can_frame_phase = 0;
                can_start_ticks = 0;
                can_peer = firmware_find_first_ready_peer();
                can_last_peer = can_peer;
                can_relay_state = 0x25;
                can_frame_phase = 0;
                can_sent = 0;
                firmware_update_payload[0] = can_peer;
                can_crc = protocol_crc16(firmware_update_payload, can_frame_length - 2);
                firmware_update_payload[can_frame_length - 2] = can_crc >> 8;
                firmware_update_payload[can_frame_length - 1] = can_crc;
            }
        } else if (can_frame_phase == 0) {
            frame[0] = can_peer;
            frame[1] = 0x23;
            frame[2] = 0;
            frame[3] = 4;
            frame[4] = 0;
            frame[5] = 0;
            frame[6] = 0;
            frame[7] = 0;
            can_frame_length = 10;
            can_send_frame(can_peer, 0x23, frame, 8);
            can_crc = protocol_crc16(frame, 8);
            can_frame_phase++;
        } else if (can_frame_phase == 1) {
            frame[0] = can_crc >> 8;
            frame[1] = can_crc;
            can_frame_phase = 0;
            can_send_frame(can_peer, 0x23, frame, 2);
            can_last_peer = can_peer;
            can_peer = firmware_find_next_ready_peer(can_peer);
            if (can_peer == can_last_peer) {
                can_relay_state = 0x24;
                can_frame_phase = 0;
                can_block_index = 0;
                can_start_ticks = 0;
                can_peer = firmware_find_first_ready_peer();
            } else {
                can_relay_state = 0x23;
                can_frame_phase = 0;
            }
        }
        break;
    case 0x24:
        if (can_relay_cur + 0x80 >= can_relay_end) {
            can_block_length = (can_relay_end - can_relay_cur) * 2;
            relay_block_stage = 1;
            update_status = 4;
        } else {
            can_block_length = 0x100;
            relay_block_stage = 0;
            update_status = 3;
        }
        can_relay_cur += 0x80;
        if (can_block_length <= 2) {
            can_block_length = 2;
        }
        if (f_read(&usr_file_relay, usr_buffer, can_block_length, &br) == 0) {
            total = can_block_length + 2;
            firmware_update_payload[0] = can_peer;
            firmware_update_payload[1] = 0x25;
            firmware_update_payload[2] = total >> 8;
            firmware_update_payload[3] = total;
            firmware_update_payload[4] = can_block_index >> 8;
            firmware_update_payload[5] = can_block_index;
            for (; i < can_block_length; i++) {
                firmware_update_payload[i + 6] = usr_buffer[i];
            }
            can_frame_length = can_block_length + 8;
            can_crc = protocol_crc16(firmware_update_payload, can_frame_length - 2);
            firmware_update_payload[can_frame_length - 2] = can_crc >> 8;
            firmware_update_payload[can_frame_length - 1] = can_crc;
            can_sent = 0;
            can_relay_state = 0x25;
        } else {
            f_close(&usr_file_relay);
            can_relay_cur = 0;
            can_relay_end = 0;
            can_block_length = 0x100;
            can_block_index = 0;
            can_relay_state = 0x27;
        }
        break;
    case 0x25:
        sent = can_sent;
        if (sent < can_frame_length) {
            if (can_frame_length - sent >= 8) {
                can_send_frame(can_peer, 0x25, firmware_update_payload + can_sent, 8);
            } else {
                can_send_frame(can_peer, 0x25, firmware_update_payload + can_sent,
                               can_frame_length - sent);
            }
            can_sent = sent + 8;
        } else {
            can_last_peer = can_peer;
            can_peer = firmware_find_next_ready_peer(can_peer);
            if (can_peer == can_last_peer) {
                can_relay_state = 0x28;
            } else {
                can_relay_state = 0x25;
                can_frame_phase = 0;
                can_sent = 0;
                firmware_update_payload[0] = can_peer;
                can_crc = protocol_crc16(firmware_update_payload, can_frame_length - 2);
                firmware_update_payload[can_frame_length - 2] = can_crc >> 8;
                firmware_update_payload[can_frame_length - 1] = can_crc;
            }
        }
        break;
    case 0x28:
        if (update_ack_received == 1) {
            can_ack_timeout = 0;
            update_ack_received = 0;
            if (relay_block_stage == 0) {
                can_relay_state = 0x24;
                can_frame_phase = 0;
                can_frame_length = 0;
                can_block_index++;
                can_peer = firmware_find_first_ready_peer();
                can_retries = 0;
            } else if (relay_block_stage == 1) {
                relay_block_stage = 0;
                update_status = 0;
                can_relay_state = 0x26;
                can_frame_phase = 0;
                can_block_index = 0;
                can_peer = firmware_find_first_ready_peer();
            }
        } else if (can_ack_timeout++ >= 1000) {
            can_ack_timeout = 0;
            if (can_retries++ >= 10) {
                can_relay_state = 0x26;
                f_close(&usr_file_relay);
            } else {
                can_relay_state = 0x23;
                can_frame_phase = 0;
            }
        }
        break;
    case 0x26:
        frame[0] = can_peer;
        frame[1] = 0x26;
        frame[2] = 0;
        frame[3] = 2;
        frame[4] = 0;
        frame[5] = 0;
        can_crc = protocol_crc16(frame, 6);
        frame[6] = can_crc >> 8;
        frame[7] = can_crc;
        can_send_frame(can_peer, 0x26, frame, 8);
        can_last_peer = can_peer;
        can_peer = firmware_find_next_ready_peer(can_peer);
        if (can_peer == can_last_peer) {
            can_relay_state = 0x27;
        } else {
            can_relay_state = 0x26;
        }
        break;
    case 0x27:
        if (update_ack_received == 1 && can_end_wait++ >= 100) {
            can_end_wait = 100;
            update_ack_received = 0;
            firmware_check_zh01();
            can_relay_state = 0x29;
        }
        break;
    }
}

/* 4010: the same relay over CAN, reading the staged image from the external SPI flash. */
void firmware_flash_can_relay_poll(void) {
    ushort i = 0;
    uchar header_bad = 0;
    uchar frame[8] = {0};
    ushort sent;
    uint total;

    switch (can2_relay_state) {
    case 0x20:
        can2_start_ticks++;
        if (can2_start_ticks >= 9) {
            can2_start_ticks = 9;
            can2_relay_state = 0x21;
            can2_frame_phase = 0;
            crc32_init(&crc_relay);
            can2_relay_peer = firmware_find_first_ready_peer();
        }
        if (can2_start_ticks <= 2) {
            can2_relay_peer = firmware_find_first_ready_peer();
            can_acks_expected = 0;
            if (can2_relay_peer == 0) {
                can2_relay_state = 0x27;
                update_ack_received = 1;
            }
        }
        if (can2_start_ticks >= 8) {
            ext_flash_read(usr_buffer, 0x3ff00, 0xe);
            if (usr_buffer[0] != 'B' || usr_buffer[1] != 'M' || usr_buffer[2] != 'S')
                header_bad = 1;
            total = usr_buffer[13] + usr_buffer[10] * 0x1000000U +
                    (usr_buffer[11] * 0x10000 + usr_buffer[12] * 0x100);
            if (!header_bad) {
                can2_relay_cur = can2_relay_base;
                can2_relay_end = can2_relay_base + total;
                can2_block_index = 0;
                can2_file_size = total;
            }
        }
        if (can2_start_ticks >= 3 && can2_start_ticks <= 7) {
            frame[0] = can2_relay_peer;
            frame[1] = 0x20;
            frame[2] = 0;
            frame[3] = 2;
            frame[4] = 0;
            frame[5] = 1;
            can2_crc = protocol_crc16(frame, 6);
            frame[6] = can2_crc >> 8;
            frame[7] = can2_crc;
            can_send_frame(can2_relay_peer, 0x20, frame, 8);
            can2_last_peer = can2_relay_peer;
            can2_relay_peer = firmware_find_next_ready_peer(can2_relay_peer);
            can_acks_expected++;
            if (can2_relay_peer == can2_last_peer) {
                can2_start_ticks = 7;
            }
        }
        break;
    case 0x21:
        if (can2_frame_phase == 0) {
            frame[0] = can2_relay_peer;
            frame[1] = 0x21;
            frame[2] = 0;
            frame[3] = 4;
            frame[4] = can2_file_size >> 24;
            frame[5] = can2_file_size >> 16;
            frame[6] = can2_file_size >> 8;
            frame[7] = can2_file_size;
            can2_frame_length = 10;
            can_send_frame(can2_relay_peer, 0x21, frame, 8);
            can2_crc = protocol_crc16(frame, 8);
            can2_frame_phase++;
        } else if (can2_frame_phase == 1) {
            frame[0] = can2_crc >> 8;
            frame[1] = can2_crc;
            can2_frame_phase = 0;
            can_send_frame(can2_relay_peer, 0x21, frame, 2);
            can2_last_peer = can2_relay_peer;
            can2_relay_peer = firmware_find_next_ready_peer(can2_relay_peer);
            if (can2_relay_peer == can2_last_peer) {
                can2_relay_state = 0x23;
                can2_frame_phase = 0;
                can2_block_index = 0;
                can2_start_ticks = 0;
                can2_relay_peer = firmware_find_first_ready_peer();
            } else {
                can2_relay_state = 0x21;
                can2_frame_phase = 0;
            }
        }
        break;
    case 0x23:
        if (can2_start_ticks++ == 0) {
            can2_relay_peer = firmware_find_first_ready_peer();
        }
        if (can2_retries) {
            if (can2_frame_phase == 0) {
                frame[0] = can2_relay_peer;
                frame[1] = 0x23;
                frame[2] = 0;
                frame[3] = 4;
                frame[4] = 0;
                frame[5] = 0;
                frame[6] = 0;
                frame[7] = 0;
                can_send_frame(can2_relay_peer, 0x23, frame, 8);
                can2_crc = protocol_crc16(frame, 8);
                can2_frame_phase++;
            } else if (can2_frame_phase == 1) {
                frame[0] = can2_crc >> 8;
                frame[1] = can2_crc;
                can2_frame_phase = 0;
                can_send_frame(can2_relay_peer, 0x23, frame, 2);
                can2_frame_phase = 0;
                can2_start_ticks = 0;
                can2_relay_peer = firmware_find_first_ready_peer();
                can2_last_peer = can2_relay_peer;
                can2_relay_state = 0x25;
                can2_frame_phase = 0;
                can2_sent = 0;
                firmware_update_payload[0] = can2_relay_peer;
                can2_crc = protocol_crc16(firmware_update_payload, can2_frame_length - 2);
                firmware_update_payload[can2_frame_length - 2] = can2_crc >> 8;
                firmware_update_payload[can2_frame_length - 1] = can2_crc;
            }
        } else if (can2_frame_phase == 0) {
            frame[0] = can2_relay_peer;
            frame[1] = 0x23;
            frame[2] = 0;
            frame[3] = 4;
            frame[4] = 0;
            frame[5] = 0;
            frame[6] = 0;
            frame[7] = 0;
            can2_frame_length = 10;
            can_send_frame(can2_relay_peer, 0x23, frame, 8);
            can2_crc = protocol_crc16(frame, 8);
            can2_frame_phase++;
        } else if (can2_frame_phase == 1) {
            frame[0] = can2_crc >> 8;
            frame[1] = can2_crc;
            can2_frame_phase = 0;
            can_send_frame(can2_relay_peer, 0x23, frame, 2);
            can2_last_peer = can2_relay_peer;
            can2_relay_peer = firmware_find_next_ready_peer(can2_relay_peer);
            if (can2_relay_peer == can2_last_peer) {
                can2_relay_state = 0x24;
                can2_frame_phase = 0;
                can2_block_index = 0;
                can2_start_ticks = 0;
                can2_relay_peer = firmware_find_first_ready_peer();
            } else {
                can2_relay_state = 0x23;
                can2_frame_phase = 0;
            }
        }
        break;
    case 0x24:
        {
            uint cur = can2_relay_cur, end = can2_relay_end;
            if (cur + 0x100 >= end) {
                can2_block_length = end - cur;
                relay_block_stage = 1;
                update_status = 4;
            } else {
                can2_block_length = 0x100;
                relay_block_stage = 0;
                update_status = 3;
            }
        }
        ext_flash_read(usr_buffer, can2_relay_cur, can2_block_length);
        can2_relay_cur += can2_block_length;
        if (can2_block_length <= 2) {
            can2_block_length = 2;
        }
        total = can2_block_length + 2;
        firmware_update_payload[0] = can2_relay_peer;
        firmware_update_payload[1] = 0x25;
        firmware_update_payload[2] = total >> 8;
        firmware_update_payload[3] = total;
        firmware_update_payload[4] = can2_block_index >> 8;
        firmware_update_payload[5] = can2_block_index;
        for (; i < can2_block_length; i++) {
            firmware_update_payload[i + 6] = usr_buffer[i];
        }
        can2_frame_length = can2_block_length + 8;
        can2_crc = protocol_crc16(firmware_update_payload, can2_frame_length - 2);
        firmware_update_payload[can2_frame_length - 2] = can2_crc >> 8;
        firmware_update_payload[can2_frame_length - 1] = can2_crc;
        can2_sent = 0;
        can2_relay_state = 0x25;
        break;
    case 0x25:
        sent = can2_sent;
        if (sent < can2_frame_length) {
            if (can2_frame_length - sent >= 8) {
                can_send_frame(can2_relay_peer, 0x25, firmware_update_payload + can2_sent, 8);
            } else {
                can_send_frame(can2_relay_peer, 0x25, firmware_update_payload + can2_sent,
                               can2_frame_length - sent);
            }
            can2_sent = sent + 8;
        } else {
            can2_last_peer = can2_relay_peer;
            can2_relay_peer = firmware_find_next_ready_peer(can2_relay_peer);
            if (can2_relay_peer == can2_last_peer) {
                can2_relay_state = 0x28;
            } else {
                can2_relay_state = 0x25;
                can2_frame_phase = 0;
                can2_sent = 0;
                firmware_update_payload[0] = can2_relay_peer;
                can2_crc = protocol_crc16(firmware_update_payload, can2_frame_length - 2);
                firmware_update_payload[can2_frame_length - 2] = can2_crc >> 8;
                firmware_update_payload[can2_frame_length - 1] = can2_crc;
            }
        }
        break;
    case 0x28:
        if (update_ack_received == 1) {
            can2_ack_timeout = 0;
            update_ack_received = 0;
            if (relay_block_stage == 0) {
                can2_relay_state = 0x24;
                can2_frame_phase = 0;
                can2_frame_length = 0;
                can2_block_index++;
                can2_relay_peer = firmware_find_first_ready_peer();
                can2_retries = 0;
            } else if (relay_block_stage == 1) {
                relay_block_stage = 0;
                update_status = 0;
                can2_relay_state = 0x26;
                can2_frame_phase = 0;
                can2_block_index = 0;
                can2_relay_peer = firmware_find_first_ready_peer();
            }
        } else if (can2_ack_timeout++ >= 1000) {
            can2_ack_timeout = 0;
            if (can2_retries++ >= 10) {
                can2_relay_state = 0x26;
                f_close(&usr_file_relay);
            } else {
                can2_relay_state = 0x23;
                can2_frame_phase = 0;
            }
        }
        break;
    case 0x26:
        frame[0] = can2_relay_peer;
        frame[1] = 0x26;
        frame[2] = 0;
        frame[3] = 2;
        frame[4] = 0;
        frame[5] = 0;
        can2_crc = protocol_crc16(frame, 6);
        frame[6] = can2_crc >> 8;
        frame[7] = can2_crc;
        can_send_frame(can2_relay_peer, 0x26, frame, 8);
        can2_last_peer = can2_relay_peer;
        can2_relay_peer = firmware_find_next_ready_peer(can2_relay_peer);
        if (can2_relay_peer == can2_last_peer) {
            can2_relay_state = 0x27;
        } else {
            can2_relay_state = 0x26;
        }
        break;
    case 0x27:
        if (update_ack_received == 1 && can2_end_wait++ >= 100) {
            can2_end_wait = 100;
            update_ack_received = 0;
            firmware_request = 1; /* 4010: a request flag in place of the ZH01 check */
            can2_relay_state = 0x29;
        }
        break;
    }
}

/* Advances start, data, end, acknowledgement and next-peer update states over USART1. */
void firmware_relay_poll(void) {
    ushort i = 0;
    ushort j = 0;
    ushort sum = 0;
    int res;
    uint br;
        { unsigned int z; z = (unsigned int)(br == 0); }
    switch (relay_state) {
    case 0:
        relay_start_ticks++;
        if (relay_start_ticks >= 20) {
            relay_start_ticks = 17;
            relay_state = 1;
            crc32_init(&crc_relay);
        }
        if (relay_start_ticks <= 3) {
            relay_peer = firmware_find_first_ready_peer();
            if (relay_peer == 0) {
                strcpy(update_temp_path, "0:ZH01.bin");
                strcpy(update_path, "0:BMS_ARM.bin");
                if (f_open(&usr_file_relay, update_temp_path, 1) == 0) {
                    crc32_init(&crc_running);
                    for (i = 0; i < (usr_file_relay.obj.objsize + 0x3ff) >> 10; i++) {
                        if (((usr_file_relay.obj.objsize + 0x3ff) >> 10) - 1 == i) {
                            relay_chunk = usr_file_relay.obj.objsize & 0x3ff;
                            if (relay_chunk == 0)
                                relay_chunk = 0x400;
                        } else
                            relay_chunk = 0x400;
                        f_read(&usr_file_relay, usr_buffer, relay_chunk, &br);
                        if (((usr_file_relay.obj.objsize + 0x3ff) >> 10) - 1 != i)
                            crc_update(&crc_running, usr_buffer, relay_chunk);
                    }
                    crc_stored = usr_buffer[9] + usr_buffer[6] * 0x1000000U +
                                 (usr_buffer[7] * 0x10000 + usr_buffer[8] * 0x100);
                    crc_running = ~crc_running;
                    if (crc_running == crc_stored) {
                        f_unlink(update_path);
                        f_rename(update_temp_path, update_path);
                    }
                }
                f_close(&usr_file_write);
                f_unlink(update_temp_path);
                update_relay_finished = 1;
                relay_state = 2;
                relay_wait = 0;
            }
        }
        if (relay_start_ticks >= 18) {
            br = 0;
            relay_wait = 0;
            if (f_open(&usr_file_relay, "0:ZH01.bin", 1) == 0) {
                relay_cur = relay_base;
                relay_end = relay_base + ((usr_file_relay.obj.objsize + 1) >> 1);
                relay_block = 0;
            }
        }
        if (relay_start_ticks == 5 || relay_start_ticks == 10 || relay_start_ticks == 15) {
            board_set_pa8(1);
            firmware_update_payload[0] = 0x53;
            firmware_update_payload[1] = 0x54;
            firmware_update_payload[2] = 0x41;
            firmware_update_payload[3] = relay_peer;
            firmware_update_payload[4] = 0xcc;
            firmware_update_payload[5] = 0xbb;
            serial_send(0, firmware_update_payload, 6);
        }
        break;
    case 1:
        for (j = 0; j < 0x400; j++)
            usr_buffer[j] = 0xff;
        firmware_update_payload[0] = 0x42;
        firmware_update_payload[1] = 0x4d;
        firmware_update_payload[2] = 0x53;
        firmware_update_payload[3] = relay_peer;
        if (relay_cur + 0x200 >= relay_end) {
            relay_chunk = (relay_end - relay_cur) * 2;
            relay_block = 0;
            relay_block_stage = 1;
            update_status = 4;
        } else {
            relay_chunk = 0x400;
            relay_block_stage = 0;
            update_status = 3;
        }
        relay_cur += 0x200;
        if (relay_chunk <= 2)
            relay_chunk = 2;
        res = f_read(&usr_file_relay, usr_buffer, relay_chunk, &br);
        if (res != 0) {
            f_close(&usr_file_relay);
            relay_cur = 0;
            relay_end = 0;
            relay_chunk = 0x400;
            relay_block = 0;
            relay_state = 2;
            return;
        }
        for (j = 0; j < 0x400; j++)
            firmware_update_payload[j + 4] = usr_buffer[j];
        crc_update(&crc_relay, usr_buffer, relay_chunk);
        for (j = 0; j < 0x404; j++)
            sum += firmware_update_payload[j];
        firmware_update_payload[0x404] = sum >> 8;
        firmware_update_payload[0x405] = sum;
        for (j = 0; j < 0x400; j++) {
            if (usr_buffer[j] != 0xff) {
                board_set_pa8(1);
                serial_send(0, firmware_update_payload, 0x406);
                break;
            }
            relay_block++;
        }
        relay_state = 0xa1;
        break;
    case 2:
        crc_relay = ~crc_relay;
        firmware_update_payload[0] = 0x45;
        firmware_update_payload[1] = 0x4e;
        firmware_update_payload[2] = 0x44;
        firmware_update_payload[3] = relay_peer;
        firmware_update_payload[4] = crc_relay >> 24;
        firmware_update_payload[5] = crc_relay >> 16;
        firmware_update_payload[6] = crc_relay >> 8;
        firmware_update_payload[7] = crc_relay;
        board_set_pa8(1);
        serial_send(0, firmware_update_payload, 10);
        relay_block_stage = 2;
        update_status = 0;
        if (relay_end_count++ >= 5) {
            relay_state = 0xa2;
            relay_end_count = 0;
        }
        break;
    case 160:
        break;
    case 161:
        if (update_ack_received == 1) {
            update_ack_received = 0;
            if (relay_block_stage == 0)
                relay_state = 1;
            else if (relay_block_stage == 1) {
                relay_block_stage = 0;
                relay_state = 0xa2;
            } else if (relay_block_stage == 2) {
                relay_block_stage = 0;
                relay_state = 0xa2;
                update_status = 0;
            }
            serial_rx_buffers[0x1c5] = 0;
            serial_rx_buffers[0x1c7] = 0;
        }
        break;
    case 162:
        if (relay_wait++ >= 50) {
            relay_cur = 0;
            relay_base = 0;
            relay_last_peer = relay_peer;
            relay_peer = firmware_find_next_ready_peer(relay_peer);
            if (relay_peer != relay_last_peer) {
                crc32_init(&crc_relay);
                relay_wait = 0;
                relay_state = 0;
            } else {
                relay_state = 2;
                relay_end_count = 0;
                relay_wait = 50;
                if (relay_retries++ >= 20) {
                    relay_retries = 20;
                    strcpy(update_temp_path, "0:ZH01.bin");
                    strcpy(update_path, "0:BMS_ARM.bin");
                    if (f_open(&usr_file_relay, update_temp_path, 1) == 0) {
                        crc32_init(&crc_running);
                        for (i = 0; i < (usr_file_relay.obj.objsize + 0x3ff) >> 10; i++) {
                            if (((usr_file_relay.obj.objsize + 0x3ff) >> 10) - 1 == i) {
                                relay_chunk = usr_file_relay.obj.objsize & 0x3ff;
                                if (relay_chunk == 0)
                                    relay_chunk = 0x400;
                            } else
                                relay_chunk = 0x400;
                            f_read(&usr_file_relay, usr_buffer, relay_chunk, &br);
                            if (((usr_file_relay.obj.objsize + 0x3ff) >> 10) - 1 != i)
                                crc_update(&crc_running, usr_buffer, relay_chunk);
                        }
                        crc_stored = usr_buffer[9] + usr_buffer[6] * 0x1000000U +
                                     (usr_buffer[7] * 0x10000 + usr_buffer[8] * 0x100);
                        crc_running = ~crc_running;
                        if (crc_running == crc_stored) {
                            f_unlink(update_path);
                            f_rename(update_temp_path, update_path);
                        }
                    }
                    f_close(&usr_file_write);
                    f_unlink(update_temp_path);
                    relay_start_ticks = 0;
                    if (update_relay_finished == 0)
                        update_timeout_ticks = 0;
                    update_relay_finished = 1;
                }
            }
        }
        break;
    }
}

/* 4010: the same relay over USART1, reading the staged image from the external SPI flash. */
void firmware_flash_relay_poll(void) {
    ushort j = 0;
    ushort sum = 0;
    uchar header_bad = 0;
    uint total;
    switch (relay2_state) {
    case 0:
        relay2_start_ticks++;
        if (relay2_start_ticks >= 20) {
            relay2_start_ticks = 17;
            relay2_state = 1;
            crc32_init(&crc_relay);
        }
        if (relay2_start_ticks <= 3) {
            relay2_peer = firmware_find_first_ready_peer();
            if (relay2_peer == 0) {
                firmware_request = 1;
                relay2_wait = 0;
            }
        }
        if (relay2_start_ticks >= 18) {
            relay2_wait = 0;
            ext_flash_read(usr_buffer, 0x3ff00, 0xe);
            if (usr_buffer[0] != 'B' || usr_buffer[1] != 'M' || usr_buffer[2] != 'S')
                header_bad = 1;
            total = usr_buffer[13] + usr_buffer[10] * 0x1000000U +
                    (usr_buffer[11] * 0x10000 + usr_buffer[12] * 0x100);
            if (!header_bad) {
                relay2_cur = relay2_base;
                relay2_end = relay2_base + total;
                relay2_block = 0;
            }
        }
        if (relay2_start_ticks == 5 || relay2_start_ticks == 10 || relay2_start_ticks == 15) {
            board_set_pa8(1);
            firmware_update_payload[0] = 0x53;
            firmware_update_payload[1] = 0x54;
            firmware_update_payload[2] = 0x41;
            firmware_update_payload[3] = relay2_peer;
            firmware_update_payload[4] = 0xcc;
            firmware_update_payload[5] = 0xbb;
            serial_send(0, firmware_update_payload, 6);
        }
        break;
    case 1:
        for (j = 0; j < 0x400; j++)
            usr_buffer[j] = 0xff;
        firmware_update_payload[0] = 0x42;
        firmware_update_payload[1] = 0x4d;
        firmware_update_payload[2] = 0x53;
        firmware_update_payload[3] = relay2_peer;
        if (relay2_cur + 0x400 >= relay2_end) {
            relay2_chunk = relay2_end - relay2_cur;
            relay2_block = 0;
            relay_block_stage = 1;
            update_status = 4;
        } else {
            relay2_chunk = 0x400;
            relay_block_stage = 0;
            update_status = 3;
        }
        ext_flash_read(usr_buffer, relay2_cur, relay2_chunk);
        relay2_cur += relay2_chunk;
        if (relay2_chunk <= 2)
            relay2_chunk = 2;
        for (j = 0; j < 0x400; j++)
            firmware_update_payload[j + 4] = usr_buffer[j];
        crc_update(&crc_relay, usr_buffer, relay2_chunk);
        for (j = 0; j < 0x404; j++)
            sum += firmware_update_payload[j];
        firmware_update_payload[0x404] = sum >> 8;
        firmware_update_payload[0x405] = sum;
        for (j = 0; j < 0x400; j++) {
            if (usr_buffer[j] != 0xff) {
                board_set_pa8(1);
                serial_send(0, firmware_update_payload, 0x406);
                break;
            }
            relay2_block++;
        }
        relay2_state = 0xa1;
        break;
    case 2:
        crc_relay = ~crc_relay;
        firmware_update_payload[0] = 0x45;
        firmware_update_payload[1] = 0x4e;
        firmware_update_payload[2] = 0x44;
        firmware_update_payload[3] = relay2_peer;
        firmware_update_payload[4] = crc_relay >> 24;
        firmware_update_payload[5] = crc_relay >> 16;
        firmware_update_payload[6] = crc_relay >> 8;
        firmware_update_payload[7] = crc_relay;
        board_set_pa8(1);
        serial_send(0, firmware_update_payload, 10);
        relay_block_stage = 2;
        update_status = 0;
        if (relay2_end_count++ >= 5) {
            relay2_state = 0xa2;
            relay2_end_count = 0;
        }
        break;
    case 160:
        break;
    case 161:
        if (update_ack_received == 1) {
            update_ack_received = 0;
            if (relay_block_stage == 0)
                relay2_state = 1;
            else if (relay_block_stage == 1) {
                relay_block_stage = 0;
                relay2_state = 0xa2;
            } else if (relay_block_stage == 2) {
                relay_block_stage = 0;
                relay2_state = 0xa2;
                update_status = 0;
            }
            serial_rx_buffers[0x1c5] = 0;
            serial_rx_buffers[0x1c7] = 0;
        }
        break;
    case 162:
        if (relay2_wait++ >= 50) {
            relay2_cur = 0;
            relay2_base = 0;
            relay2_last_peer = relay2_peer;
            relay2_peer = firmware_find_next_ready_peer(relay2_peer);
            if (relay2_peer != relay2_last_peer) {
                crc32_init(&crc_relay);
                relay2_wait = 0;
                relay2_state = 0;
            } else {
                relay2_state = 2;
                relay2_end_count = 0;
                relay2_wait = 50;
                if (relay2_retries++ >= 20) {
                    relay2_retries = 20;
                    relay2_start_ticks = 0;
                    if (update_relay_finished == 0)
                        update_timeout_ticks = 0;
                    firmware_request = 1;
                }
            }
        }
        break;
    }
}

typedef void (*usr_fn)(void);
typedef struct {
    usr_fn Init;
    usr_fn DeInit;
    usr_fn DeviceAttached;
    usr_fn ResetDevice;
    usr_fn DeviceDisconnected;
    usr_fn OverCurrentDetected;
    usr_fn DeviceSpeedDetected;
    usr_fn DeviceDescAvailable;
    usr_fn DeviceAddressAssigned;
    usr_fn ConfigurationDescAvailable;
    usr_fn ManufacturerString;
    usr_fn ProductString;
    usr_fn SerialNumString;
    usr_fn EnumerationDone;
    usr_fn UserInput;
    int (*UserApplication)(void);
    usr_fn DeviceNotSupported;
    usr_fn UnrecoveredError;
} USR_cb_t;
USR_cb_t USR_cb = {(usr_fn)usb_user_initialize,
                   (usr_fn)usb_user_deinitialize,
                   (usr_fn)usb_user_device_attached,
                   (usr_fn)usb_user_reset_device,
                   (usr_fn)usb_user_device_disconnected,
                   (usr_fn)usb_user_overcurrent,
                   (usr_fn)usb_user_speed_detected,
                   (usr_fn)usb_user_device_descriptor,
                   (usr_fn)usb_user_address_assigned,
                   (usr_fn)usb_user_configuration,
                   (usr_fn)usb_user_manufacturer_string,
                   (usr_fn)usb_user_product_string,
                   (usr_fn)usb_user_serial_number,
                   (usr_fn)usb_user_enumeration_done,
                   (usr_fn)usb_user_input,
                   usb_user_application,
                   (usr_fn)usb_user_device_not_supported,
                   (usr_fn)usb_user_unrecovered_error};
