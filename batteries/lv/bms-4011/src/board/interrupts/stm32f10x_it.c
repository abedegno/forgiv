/* stm32f10x_it.c: the Cortex-M3 fault and peripheral interrupt handlers.
   One source file from 0x08014330 to 0x08014A54, its literal pool last. 4009 changes from 3022:
   - TIM3 only clears its flag; TIM5 now starts the ADC scans.
   - TIM4 also counts six task heartbeats and toggles the external watchdog while all are fresh.
   - The ADC handler calibrates the readings against the averaged reference channel.
   - EXTI1 and EXTI2 only clear their lines.
   - EXTI4 switches the outputs off and logs an event.
   - New handlers for the two CAN receive FIFOs. */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* at: NMI_Handler 0x08014354, HardFault_Handler 0x08014356, MemManage_Handler 0x08014358, BusFault_Handler 0x0801435A, UsageFault_Handler 0x0801435C, SVC_Handler 0x0801435E, DebugMon_Handler 0x08014360, TIM3_IRQHandler 0x08014362, TIM4_IRQHandler 0x0801436A, TIM5_IRQHandler 0x08014408, USART2_IRQHandler 0x0801441E, USART1_IRQHandler 0x08014460, USART3_IRQHandler 0x080144DC, UART4_IRQHandler 0x08014534, ADC1_2_IRQHandler 0x0801458C, EXTI1_IRQHandler 0x0801467A, EXTI2_IRQHandler 0x08014692, SysTick_Handler 0x080146AA, board_delay_short_loops 0x080146E2, board_delay_poll_loops 0x080146F8, board_check_pa0_high 0x08014712, board_check_disabled_output_voltage 0x0801473A, board_poll_startup_voltage 0x080147EC, EXTI0_IRQHandler 0x08014858, RTCAlarm_IRQHandler 0x08014870, EXTI4_IRQHandler 0x080148B0, TIM2_IRQHandler 0x0801498A, OTG_FS_IRQHandler 0x0801498E, CAN1_RX0_IRQHandler 0x08014994, CAN2_RX1_IRQHandler 0x080149E6, tim4_heartbeat_divider 0x20000000, adc_ring_index 0x20000002, adc_reference_rounds 0x20000004, exti4_clear_index 0x20000006, TIM_ClearFlag 0x08034686, runtime_timers_tick 0x080153EC, capacity_integrate_current 0x0801A61C, board_toggle_watchdog 0x080236AC, ADC_SoftwareStartConvCmd 0x08031D4E, USART_GetITStatus 0x080349E4, USART_ClearITPendingBit 0x08034A24, serial_usart2_send_next 0x08014CDE, serial_receive_byte 0x08014D7C, USART_GetFlagStatus 0x080349CE, USART_ReceiveData 0x080348FC, USART_ClearFlag 0x080349DC, serial_usart1_send_next 0x08014CAA, coordination_transmit_interrupt 0x08020CF8, coordination_receive_byte 0x08020CE8, serial_uart4_send_next 0x08014D42, uart4_transmit_next_byte 0x08022BE0, uart4_modbus_receive_byte 0x0802D488, ADC_ClearITPendingBit 0x08031F98, EXTI_GetITStatus 0x08032AB6, EXTI_ClearITPendingBit 0x08032AD2, OSTimeTick 0x08034DC4, board_set_pb2 0x080235FC, board_set_pa8 0x08023618, GPIO_ReadInputDataBit 0x08033110, measurement_update_voltage_summary 0x08019C7C, RTC_GetFlagStatus 0x08033734, RTC_ClearITPendingBit 0x0803376E, RTC_WaitForLastTask 0x08033714, PWR_GetFlagStatus 0x080332A4, PWR_ClearFlag 0x080332B4, GPIO_ResetBits 0x0803313C, event_log_build_record 0x08021BAE, runtime_timer_start 0x08015422, USB_OTG_BSP_TimerIRQ 0x0801616E, USBH_OTG_ISR_Handler 0x08037E62, CAN_ClearFlag 0x0803269E, CAN_Receive 0x0803248A, can1_receive 0x080294F4, can2_slave_receive 0x0802A82A, can2_receive 0x08029B1C, can1_probe_rx 0x0803108E, can1_mode_rx 0x0803111C, afe_calibration_ready 0x200000DA, settings_initialized 0x200000DB, measurement_ready 0x200000FB, task_heartbeat_ticks 0x20000C2C, uart4_ascii_mode 0x200000E8, adc_dma_values 0x20003C80, adc_reference_samples 0x20001554, adc_reference 0x200000A0, adc_reference_scale_a 0x2000009C, adc_reference_scale_b 0x2000009E, primary_current_offset 0x20000180, secondary_current_offset 0x20000182, primary_current_samples 0x2000176C, secondary_current_samples 0x200015DC, auxiliary_voltage_samples 0x20001234, auxiliary_current_samples 0x200013C4, reference_voltage_adc 0x2000012E, usart3_tx_done 0x20000051, usart1_tx_done 0x20000052, protection_flag_bytes 0x200003A8, auxiliary_voltage_reading 0x20000138, measurement_pack_voltage 0x2000012A, independent_voltage_adc 0x20000134, auxiliary_voltage_adc 0x2000013C, exti0_arm_ticks 0x2000006E, exti0_latched 0x20000068, pa15_output_state 0x20000062, pc8_output_state 0x20000060, precharge_step 0x20000064, pb3_output_state 0x20000061, measurement_current 0x2000015C, integrated_current 0x20000158, control_activity_pending 0x20000602, control_activity_count 0x200000CE, precharge_failed 0x20000069, control_activity_ticks 0x200000D2, precharge_fail_count 0x200000D0, runtime_timers 0x2000113C, pack_address 0x20000191, can1_bus_mode 0x2000010F, pack_states 0x20003DF0, USB_OTG_Core 0x2000317C */
/* I follow the interrupt entry points here; their handlers hand work to the peripheral and application tasks.
   Entry examples: NMI_Handler, SVC_Handler, board_delay_poll_loops.
   name: I use this descriptive subsystem filename; I have no original filename evidence. */
#include "../../include/ghidra_types.h"

typedef struct {
    uint StdId;
    uint ExtId;
    uchar IDE;
    uchar RTR;
    uchar DLC;
    uchar Data[8];
    uchar FMI;
} CanRxMsg;

extern uchar afe_calibration_ready;
extern uchar settings_initialized;
extern uchar measurement_ready;
extern ushort task_heartbeat_ticks[7];
extern uchar uart4_ascii_mode;
extern ushort adc_dma_values[6];
extern ushort adc_reference_samples[10];
extern ushort adc_reference;
extern ushort adc_reference_scale_a;
extern ushort adc_reference_scale_b;
extern ushort primary_current_offset;
extern ushort secondary_current_offset;
extern ushort primary_current_samples[200];
extern ushort secondary_current_samples[200];
extern ushort auxiliary_voltage_samples[200];
extern ushort auxiliary_current_samples[200];
extern ushort reference_voltage_adc;
extern uchar usart3_tx_done;
extern uchar usart1_tx_done;
extern volatile uchar protection_flag_bytes[];
extern int auxiliary_voltage_reading;
extern ushort measurement_pack_voltage;
extern ushort independent_voltage_adc;
extern ushort auxiliary_voltage_adc;
extern uchar exti0_arm_ticks;
extern uchar exti0_latched;
extern uchar pa15_output_state;
extern uchar pc8_output_state;
extern ushort precharge_step;
extern uchar pb3_output_state;
extern int measurement_current;
extern float integrated_current;
extern ushort control_activity_pending;
extern ushort control_activity_count;
extern uchar precharge_failed;
extern ushort control_activity_ticks;
extern uchar precharge_fail_count;
extern uchar runtime_timers[];
extern uchar pack_address;
extern uchar pack_states[][2];
extern uchar USB_OTG_Core[];

void TIM_ClearFlag(int, ushort);
void runtime_timers_tick(void);
void capacity_integrate_current(void);
void board_toggle_watchdog(void);
void ADC_SoftwareStartConvCmd(int, int);
uint USART_GetITStatus(int, uint);
void USART_ClearITPendingBit(int, uint);
uint USART_GetFlagStatus(int, uint);
ushort USART_ReceiveData(int);
void USART_ClearFlag(int, uint);
void serial_usart1_send_next(void);
void serial_usart2_send_next(void);
void serial_uart4_send_next(void);
void serial_receive_byte(int);
void coordination_transmit_interrupt(void);
void coordination_receive_byte(uint);
void uart4_transmit_next_byte(void);
void uart4_modbus_receive_byte(uint);
void ADC_ClearITPendingBit(int, int);
uint EXTI_GetITStatus(uint);
void EXTI_ClearITPendingBit(uint);
void OSTimeTick(void);
void board_set_pb2(int);
void board_set_pa8(int);
uint GPIO_ReadInputDataBit(int, uint);
void GPIO_ResetBits(int, uint);
void measurement_update_voltage_summary(void);
uint RTC_GetFlagStatus(uint);
void RTC_ClearITPendingBit(uint);
void RTC_WaitForLastTask(void);
uint PWR_GetFlagStatus(uint);
void PWR_ClearFlag(uint);
void event_log_build_record(int, int, int, int, int);
void runtime_timer_start(int, int);
void USB_OTG_BSP_TimerIRQ(void);
uint USBH_OTG_ISR_Handler(uchar *);
void CAN_ClearFlag(int, uint);
void CAN_Receive(int, int, CanRxMsg *);
void can1_receive(CanRxMsg *);
void can2_slave_receive(CanRxMsg *);
void can2_receive(CanRxMsg *);
void can1_probe_rx(CanRxMsg *);
void can1_mode_rx(CanRxMsg *);
extern uchar can1_bus_mode;
void board_delay_poll_loops(uint loop_count);
uint board_check_disabled_output_voltage(void);

ushort tim4_heartbeat_divider = 0;
ushort adc_ring_index = 0;
ushort adc_reference_rounds = 0;
ushort exti4_clear_index = 0;

/* Not used. */
void NMI_Handler(void) {
}

/* Stops here until the watchdog or a reset. */
void HardFault_Handler(void) {
    while (1) {
    }
}

/* Stops here. */
void MemManage_Handler(void) {
    while (1) {
    }
}

/* Stops here. */
void BusFault_Handler(void) {
    while (1) {
    }
}

/* Stops here. */
void UsageFault_Handler(void) {
    while (1) {
    }
}

/* Not used. */
void SVC_Handler(void) {
}

/* Not used. */
void DebugMon_Handler(void) {
}

/* Only clears the timer flag. */
void TIM3_IRQHandler(void) {
    TIM_ClearFlag(0x40000400, 1);
}

/* 1 ms tick: the software timers, current integration while the pack is running, and every
   6 ms one tick for each of the seven task heartbeats. A task clears its heartbeat while it
   runs; the watchdog is kicked only while all seven are below 100. */
void TIM4_IRQHandler(void) {
    TIM_ClearFlag(0x40000800, 1);
    runtime_timers_tick();
    if (afe_calibration_ready == 1 && settings_initialized == 1 && measurement_ready == 1) {
        capacity_integrate_current();
    }
    if (tim4_heartbeat_divider++ >= 5) {
        tim4_heartbeat_divider = 0;
        task_heartbeat_ticks[0]++;
        task_heartbeat_ticks[1]++;
        task_heartbeat_ticks[2]++;
        task_heartbeat_ticks[3]++;
        task_heartbeat_ticks[4]++;
        task_heartbeat_ticks[5]++;
        task_heartbeat_ticks[6]++;
        if (task_heartbeat_ticks[0] < 100 && task_heartbeat_ticks[1] < 100 &&
            task_heartbeat_ticks[2] < 100 && task_heartbeat_ticks[3] < 100 &&
            task_heartbeat_ticks[4] < 100 && task_heartbeat_ticks[5] < 100 &&
            task_heartbeat_ticks[6] < 100) {
            board_toggle_watchdog();
        }
    }
}

/* Starts an ADC conversion on each timer 5 update. */
void TIM5_IRQHandler(void) {
    TIM_ClearFlag(0x40000C00, 1);
    ADC_SoftwareStartConvCmd(0x40012400, 1);
}

/* Serial port 1: sends the next byte or stores the one received. */
void USART2_IRQHandler(void) {
    if (USART_GetITStatus(0x40004400, 0x626) != 0) {
        USART_ClearITPendingBit(0x40004400, 0x626);
        serial_usart2_send_next();
    }
    if (USART_GetITStatus(0x40004400, 0x525) != 0) {
        USART_ClearITPendingBit(0x40004400, 0x525);
        serial_receive_byte(1);
    }
}

#define USART1_SR (*(volatile ushort *)0x40013800)

/* Serial port 0, the link between packs. A byte with a line error is read and dropped. */
void USART1_IRQHandler(void) {
    uchar status_byte;

    status_byte = USART1_SR;
    if (USART_GetFlagStatus(0x40013800, 8)) {
        USART_ReceiveData(0x40013800);
        USART_ClearFlag(0x40013800, 8);
        return;
    }
    if ((status_byte & 0xb) != 0) {
        USART_ReceiveData(0x40013800);
        return;
    }
    if (USART_GetITStatus(0x40013800, 0x626) != 0) {
        USART_ClearITPendingBit(0x40013800, 0x626);
        serial_usart1_send_next();
        return;
    }
    if (USART_GetITStatus(0x40013800, 0x525) != 0) {
        USART_ClearITPendingBit(0x40013800, 0x525);
        serial_receive_byte(0);
        return;
    }
    USART_ReceiveData(0x40013800);
}
#undef USART1_SR

#define USART3_SR (*(volatile ushort *)0x40004800)

/* The coordination link. A byte with a line error is dropped. */
void USART3_IRQHandler(void) {
    if ((USART3_SR & 0xb) != 0) {
        USART_ReceiveData(0x40004800);
        return;
    }
    if (USART_GetITStatus(0x40004800, 0x727) != 0) {
        USART_ClearITPendingBit(0x40004800, 0x727);
        coordination_transmit_interrupt();
        return;
    }
    if (USART_GetITStatus(0x40004800, 0x525) != 0) {
        coordination_receive_byte((uchar)USART_ReceiveData(0x40004800));
        return;
    }
    USART_ReceiveData(0x40004800);
}
#undef USART3_SR

#define UART4_SR (*(volatile ushort *)0x40004C00)

/* UART4: sends the next byte of a reply, or hands the received byte to the Modbus receiver.
   */
void UART4_IRQHandler(void) {
    if ((UART4_SR & 0xb) != 0) {
        USART_ReceiveData(0x40004C00);
        return;
    }
    if (USART_GetITStatus(0x40004C00, 0x727) != 0) {
        USART_ClearITPendingBit(0x40004C00, 0x727);
        serial_uart4_send_next();
        return;
    }
    if (USART_GetITStatus(0x40004C00, 0x525) != 0) {
        uart4_modbus_receive_byte((uchar)USART_ReceiveData(0x40004C00));
        return;
    }
    USART_ReceiveData(0x40004C00);
}
#undef UART4_SR

/* End of each ADC scan. One reference sample every 20 scans; after ten rounds of 200 scans the
   ten samples, less the highest and lowest, give the reference and two scale factors. The
   current samples are taken against the reference. */
void ADC1_2_IRQHandler(void) {
    uchar i = 0;
    int highest = -9999;
    int lowest = 9999;

    ADC_ClearITPendingBit(0x40012400, 0x220);
    adc_reference_samples[adc_ring_index / 20] = adc_dma_values[2];
    if (adc_reference_rounds == 10) {
        adc_reference_rounds = 11;
        do {
        { uint z; z = (uint)(highest == lowest); }
            adc_reference += adc_reference_samples[i];
            if (adc_reference_samples[i] > highest) {
                highest = (short)adc_reference_samples[i];
            }
            if (adc_reference_samples[i] < lowest) {
                lowest = (short)adc_reference_samples[i];
            }
            i++;
        } while (i < 10);
        adc_reference = adc_reference - (highest + lowest) - 0x800;
        adc_reference = adc_reference >> 3;
        adc_reference_scale_a = 0x672000 / adc_reference;
        adc_reference_scale_b = 0x672000 / adc_reference;
        if (adc_reference_scale_a > 0xce4) {
            adc_reference_scale_a = 0xce4;
        }
        if (adc_reference_scale_b > 0xce4) {
            adc_reference_scale_b = 0xce4;
        }
    }
    primary_current_samples[adc_ring_index] = adc_reference - adc_dma_values[1] - primary_current_offset;
    secondary_current_samples[adc_ring_index] = adc_reference - adc_dma_values[0] - secondary_current_offset;
    adc_ring_index++;
    if (adc_ring_index >= 200) {
        adc_ring_index = 0;
        if (adc_reference_rounds < 10) {
            adc_reference_rounds++;
        }
    }
    auxiliary_voltage_samples[adc_ring_index] = adc_dma_values[3];
    auxiliary_current_samples[adc_ring_index] = adc_dma_values[4] - adc_reference;
    reference_voltage_adc = adc_dma_values[5];
}

/* Only clears the interrupt. */
void EXTI1_IRQHandler(void) {
    if (EXTI_GetITStatus(2) != 0) {
        EXTI_ClearITPendingBit(2);
    }
}

/* Only clears the interrupt. */
void EXTI2_IRQHandler(void) {
    if (EXTI_GetITStatus(4) != 0) {
        EXTI_ClearITPendingBit(4);
    }
}

/* Runs the scheduler tick, and drops the transmit enable pins PB2 and PA8 two ticks after the
   last byte. */
void SysTick_Handler(void) {
    OSTimeTick();
    if (usart3_tx_done != 0) {
        if (usart3_tx_done < 2) {
            usart3_tx_done = usart3_tx_done + 1;
        } else {
            board_set_pb2(0);
        }
    }
    if (usart1_tx_done != 0) {
        if (usart1_tx_done < 2) {
            usart1_tx_done++;
        } else
            board_set_pa8(0);
    }
}

/* Runs nested busy-wait loops of 8 spins. */
void board_delay_short_loops(ushort loop_count) {
    ushort delay_count;
    uint spin_count;

    for (delay_count = 0; delay_count < loop_count; delay_count++) {
        spin_count = 0;
        do {
            spin_count++;
        } while (spin_count < 8);
    }
}

/* Runs nested busy-wait loops of 10000 spins. */
void board_delay_poll_loops(uint loop_count) {
    uint spin_count;
    uint delay_count;

    for (delay_count = 0; delay_count < loop_count; delay_count = delay_count + 1 & 0xffff) {
        spin_count = 0;
        do {
            spin_count = spin_count + 1;
        } while (spin_count < 10000);
    }
}

/* Returns success only after fifty PA0-high checks with polling delays. */
uint board_check_pa0_high(uint poll_delay) {
    uchar sample_count;

    sample_count = 0;
    do {
        if (!GPIO_ReadInputDataBit(0x40010800, 1)) {
            return 0;
        }
        sample_count = sample_count + 1;
        board_delay_poll_loops(poll_delay);
    } while (sample_count < 0x32);
    return 1;
}

/* Checks disabled output bits and the auxiliary/pack-voltage relation. */
uint board_check_disabled_output_voltage(void) {
    if (((protection_flag_bytes[2] & 2) == 0) && ((protection_flag_bytes[2] & 4) == 0)) {
        if (auxiliary_voltage_reading - measurement_pack_voltage < -3000) {
            return 0;
        }
        return 1;
    }
    return 0;
}

/* Triggers ADC scans and polls voltage conditions with bounded retries.
   match: The same limit serves the retry count and voltage-margin comparison. */
int board_poll_startup_voltage(void) {
    int settle_count;
    ushort attempt_count;
    int poll_limit;
    int adc_base;
    attempt_count = 0;
    adc_base = 0x40012400;
    poll_limit = 0x3e8;
    while (1) {
        ADC_SoftwareStartConvCmd(adc_base, 1);
        settle_count = 0;
        do {
            settle_count++;
        } while ((uint)settle_count < 0xa);
        independent_voltage_adc = adc_dma_values[3];
        auxiliary_voltage_adc = adc_dma_values[4] - 0x800;
        measurement_update_voltage_summary();
        if (auxiliary_voltage_reading - measurement_pack_voltage < poll_limit) {
            attempt_count++;
            if ((uint)attempt_count % 0xa == 0 && board_check_disabled_output_voltage() != 0) {
                return 0;
            }
            if ((uint)attempt_count >= poll_limit) {
                return 1;
            }
        } else {
            return 0;
        }
        board_delay_poll_loops(1);
    }
}

/* Sets exti0_latched once exti0_arm_ticks has reached 6. */
void EXTI0_IRQHandler(void) {
    EXTI_ClearITPendingBit(1);
    if (exti0_arm_ticks >= 6) {
        exti0_latched = 1;
    }
}

/* Clears the clock alarm and the wake-up flag. */
void RTCAlarm_IRQHandler(void) {
    if (RTC_GetFlagStatus(2)) {
        EXTI_ClearITPendingBit(0x20000);
        RTC_ClearITPendingBit(2);
        RTC_WaitForLastTask();
        EXTI_ClearITPendingBit(0x80);
        EXTI_ClearITPendingBit(2);
        if (PWR_GetFlagStatus(1)) {
            PWR_ClearFlag(1);
        }
    }
}

/* PB4 falling edge: switch the outputs off and clear the current samples. After twenty such
   edges, log the event and restart the shutdown timer. */
void EXTI4_IRQHandler(void) {
    EXTI_ClearITPendingBit(0x10);
    GPIO_ResetBits(0x40010800, 0x8000);
    pa15_output_state = 0;
    GPIO_ResetBits(0x40011000, 0x100);
    pc8_output_state = 0;
    precharge_step = 0;
    protection_flag_bytes[2] &= ~2;
    protection_flag_bytes[2] &= ~4;
    GPIO_ResetBits(0x40010C00, 8);
    { unsigned int z; z = (unsigned int)((void *)&exti4_clear_index != (void *)&pb3_output_state); }
    pb3_output_state = 0;
    exti4_clear_index = 0;
        { unsigned int z; z = (unsigned int)((void *)&pb3_output_state != (void *)&exti4_clear_index); }
    do {
        secondary_current_samples[exti4_clear_index] = 0;
        primary_current_samples[exti4_clear_index] = 0;
        exti4_clear_index++;
    } while (exti4_clear_index < 200);
    measurement_current = 0;
    integrated_current = 0;
    control_activity_pending = 1;
    if (control_activity_count >= 20) {
        precharge_failed = 1;
        control_activity_ticks = 0;
        control_activity_count = 0;
        protection_flag_bytes[0] |= 0x40;
        event_log_build_record(2, 0xe, 0, control_activity_count, control_activity_count);
        protection_flag_bytes[2] &= ~2;
        protection_flag_bytes[2] &= ~4;
        precharge_fail_count++;
        if (runtime_timers[0x60] == 0) {
            runtime_timer_start(0xc, 72000);
        }
        if (pack_states[pack_address][1] & 1) {
            pack_states[pack_address][1] &= ~1;
        }
    }
}

/* The time base of the USB library. */
void TIM2_IRQHandler(void) {
    USB_OTG_BSP_TimerIRQ();
}

/* Passes the interrupt to the USB host library. */
void OTG_FS_IRQHandler(void) {
    USBH_OTG_ISR_Handler(USB_OTG_Core);
}

/* CAN1 receive. In bus mode 0 only pack 0 uses the frame; mode 0xFF at pack 0 goes to the
   probe, and the rest to the receiver of the bus mode. */
void CAN1_RX0_IRQHandler(void) {
    CanRxMsg message;

    if (can1_bus_mode == 0) {
        message.IDE = 4;
        CAN_ClearFlag(0x40006400, 0x38000001);
        CAN_Receive(0x40006400, 0, &message);
        if (pack_address == 0) {
            can1_receive(&message);
        }
    } else if (can1_bus_mode == 0xff && pack_address == 0) {
        can1_probe_rx(&message);
    } else {
        can1_mode_rx(&message);
    }
}

/* CAN2 receive, the bus between packs. Pack 0 and the other packs use different handlers. */
void CAN2_RX1_IRQHandler(void) {
    CanRxMsg message;

    CAN_ClearFlag(0x40006800, 0x38000001);
    message.IDE = 4;
    CAN_Receive(0x40006800, 1, &message);
    if (pack_address != 0) {
        can2_slave_receive(&message);
    } else {
        can2_receive(&message);
    }
}
