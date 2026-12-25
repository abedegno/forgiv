/* dsp_link.h: the UART4 link to the DSP: 0x43 frames out, 0x44 frames in, the settings and
   telemetry pages, and the DSP firmware update state. Globals named dsp_pN_xNN are page N's
   field at offset NN whose meaning I could not tell (b byte, w word, d 32 bits). Frame layouts:
   the header of comm/dsp_link.c.

   Defined in: comm/dsp_link.c, usb/usbh_usr.c (update state), drivers/uart.c.
   name: descriptive (readability step 1). */
#ifndef DSP_LINK_H
#define DSP_LINK_H

#include "firmware_types.h"

/* the first byte of a frame on the DSP link (UART4): 0x43 ("C") from the ARM, 0x44 ("D") from
   the DSP */
#define DSP_FRAME_TX 0x43
#define DSP_FRAME_RX 0x44

#define DSP_FRAME_LEN 0x2d     /* a whole frame, both ways */
#define DSP_FRAME_CRC 0x2b     /* bytes the CRC covers, and its place in the frame */

/* inv_run_mode: DSP frame byte 1, IR0. D452's run_mode takes 0, 1, 3 and 4 (run_state.h);
   2 is only shown by the LEDs and by IR0 */
#define RUN_WAITING 0
#define RUN_NORMAL 1
#define RUN_WARNING 2
#define RUN_FAULT 3
#define RUN_UPDATE 4 /* firmware update: set here too, by task_dsp_rx */

/* charge_status: DSP frame byte 2, IR14: D452's batt_mode (battery.h) */
#define CHG_IDLE 0
#define CHG_START 1       /* limited current, until 80 % of the charge voltage */
#define CHG_MAIN 2        /* until the charge voltage, or 100 % */
#define CHG_END 3         /* until the current falls, or 10 minutes at 100 % */
#define CHG_FLOAT 4       /* lead acid only: 96 % of the charge voltage */
#define CHG_DISCHARGE 5
#define CHG_STOPPED 6     /* by a battery warning */
#define CHG_BATT_ABSENT 7 /* no battery found */

/* fault_code: the lowest set bit of the fault word, counted from 1 (D452's lowest_bit) */
#define FAULT_CODE_GRID_LOST 25 /* nothing in D452 sets this bit */
#define FAULT_CODE_GRID_V 30
#define FAULT_CODE_GRID_F 31

/* dsp_warning_word bits this code tests: byte 7 is the BMS's alarm (BMS HR20), byte 8 the DSP's own
   battery warnings */
#define WARN_BATT_V 0x002           /* battery voltage too high (batt_over_v_check, control_isr) */
#define WARN_BMS_NO_CHARGE 0x400    /* bit 2 of HR20: D452 then refuses to charge */
#define WARN_BMS_NO_DISCHARGE 0x800 /* bit 3 of HR20: D452 then refuses to discharge */

/* dsp_flash_step: the DSP update, from dsp_fw_update_process */
#define DSP_UPD_NONE 0
#define DSP_UPD_PREPARE 1 /* DSPStore.bin found: wait, then stop task_dsp_tx */
#define DSP_UPD_ENTER 2   /* send "W" */
#define DSP_UPD_START 3   /* send "S" and the start address */
#define DSP_UPD_DATA 4    /* send "D" and 128 bytes */
#define DSP_UPD_DONE 5
#define DSP_UPD_ENTER_WAIT 0xa2 /* waiting for the answer to each of them */
#define DSP_UPD_START_WAIT 0xa3
#define DSP_UPD_DATA_WAIT 0xa4

/* arm_update_state */
#define ARM_UPD_NONE 0
#define ARM_UPD_FOUND 1  /* ARMStore.bin found */
#define ARM_UPD_MARKED 2 /* the version word at 0x08013FFC is cleared */

/* dsp_flash_ok_state: the "OK" detector of the battery relay (drivers/uart.c) */
#define OK_NONE 0
#define OK_GOT_O 1
#define OK_GOT_K 2

/* data */
extern uchar arm_update_state; /* ARM_UPD_* */
extern short charger_temp;
extern uchar dsp_bms_page_valid;
extern uchar dsp_bms_raw[]; /* the BMS mailbox: reply +0x02, request +0x84, flags +0x98/+0x99 */
extern uchar dsp_bms_subpage;
extern uchar dsp_flash_mode; /* 1 while the battery firmware relay runs */
extern uchar dsp_flash_ok;
extern uchar dsp_flash_ok_state;
extern uchar dsp_flash_reply;
extern uchar dsp_flash_step; /* DSP_UPD_* */
extern ushort dsp_fw_version;
extern uchar dsp_rx_byte;
extern ushort dsp_rx_crc;
extern uchar dsp_rx_crc_errs;
extern uchar dsp_rx_flags;
extern uchar dsp_rx_frame[];
extern uchar dsp_rx_idx;
extern uchar dsp_rx_ok_count;
extern uchar dsp_rx_pages_seen;
extern uchar dsp_rx_timeout;
extern ushort dsp_tx_crc;
extern uchar dsp_tx_flags;
extern uchar dsp_tx_frame[];
extern uchar dsp_tx_page;
extern uint dsp_update_base;
extern uint dsp_update_block;
extern uint dsp_update_chunk;
extern uint dsp_update_cur;
extern uint dsp_update_end;
extern ushort dsp_update_timeout;
extern uchar bms_serial_bytes[];
extern ushort dsp_warning_word; /* frame bytes 7-8 (IR57) */
extern ushort eps_frequency;
extern ushort eps_voltage;
extern ushort dsp_link_settle_count;
extern uchar ac_mismatch_count; /* passes with the DSP's and the ARM's grid voltage more than 1000 apart */
extern ushort bms_restart_send_count;
extern int dc_component_dsp; /* DC part of the output current, its size; 0 on grid */
extern int rated_power_dsp; /* HR4/HR5: the rating by model, 0.1 W */
extern ushort dsp_reserved_page4_word;
extern uchar dsp_ignored_mode_byte;
extern ushort v_ac_dsp;
extern ushort leakage_rms_dsp; /* residual current */
extern int p_apparent_dsp;
extern ushort f_ac_dsp;
extern uchar dsp_output_permitted; /* frame byte 9: 0 keeps the inverter output off */
extern short pf_dsp;
extern uchar dsp_pv_bus_mode_byte;
extern ushort load_percent_dsp;
extern uchar pv_input_mode_dsp; /* 0 none, 1 PV1, 2 PV2, 3 both on one source, 4 separate */
extern uchar g_20000270;
extern ushort grid_v_at_fault_dsp;
extern ushort grid_freq_at_fault_dsp;
extern ushort pv_v_at_fault_dsp;
extern ushort iso_at_fault_dsp;
extern ushort leak_at_fault_dsp;
extern ushort dci_at_fault_dsp;
extern ushort temp_at_fault_dsp;
extern ushort dsp_version_hr19;
extern uchar auto_test_state;
/* the auto test of grid code 4, as DSP page 4 reports it (IR225-234) */
extern uchar autotest_item[];
extern ushort autotest_time;
extern ushort autotest_trip_ms;
extern ushort autotest_set_time;
extern ushort autotest_trip_value;
extern ushort autotest_limit;
extern ushort autotest_set_limit;
extern uchar autotest_result[];
extern uint p_reactive_dsp; /* never negative */
extern uchar ct_sign_dsp;
extern int p_eps_sample;
extern ushort batt_capacity_bms;
extern short peek_value;
extern uchar dcdc_running_dsp[];
extern uchar bms_relay_request; /* the DSP asks for the battery firmware relay */
extern uchar bms_hr3_request; /* HR200: the DSP writes BMS HR3 */
extern ushort bms_restart_request; /* HR201: the DSP writes 1 to BMS HR4 */
extern short heatsink_temp;
extern uchar save_req_pending; /* ask task_monitor to save the dirty EEPROM blocks */

/* functions */
void dsp_build_page(uchar frame_idx, int unused_page);
void dsp_fw_update_process();
void dsp_link_settle_tick();
void dsp_parse_page(uchar frame_idx);
uchar dsp_warning_test(ushort warning_mask);
int fault_debounce_count(int unused_fault, uchar count, int threshold, int value, int limit);
void task_dsp_rx();
void task_dsp_tx();

#endif
