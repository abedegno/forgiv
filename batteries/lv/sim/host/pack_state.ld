/* pack_state.ld: puts the state of the host models that belong to one pack into one range of
   whole pages, so that a stack (stack.c) can give each pack its own copy of it by mapping that
   pack's pages there. The objects named here are the per-pack half of the simulator: the
   clock and run loop, the RTOS port (with the five task contexts and their stacks), the
   peripheral models, the measuring chip, the pack and the EEPROM. Their initialised data goes
   in .sim_pack_data and their zeroed data in .sim_pack_bss, which follows it on the next byte
   and ends on a page boundary. Every other object (scenario, trace, TCP port, command line,
   stack, the tests) stays shared. Linked with -T next to layout.ld; like it, it is inserted
   into the default script, whose own .data and .bss rules come after these. */
SECTIONS
{
  .sim_pack_data ALIGN(0x1000) :
  {
    sim_pack_state_start = .;
    *host/clock.o(.data .data.*)
    *host/rtos_port.o(.data .data.*)
    *host/periph_gpio.o(.data .data.*)
    *host/periph_timer.o(.data .data.*)
    *host/periph_adc.o(.data .data.*)
    *host/periph_misc.o(.data .data.*)
    *host/usart_model.o(.data .data.*)
    *host/afe_model.o(.data .data.*)
    *host/pack_model.o(.data .data.*)
    *host/eeprom_model.o(.data .data.*)
    *host/stubs.o(.data .data.*)
  }
  .sim_pack_bss :
  {
    *host/clock.o(.bss .bss.* COMMON)
    *host/rtos_port.o(.bss .bss.* COMMON)
    *host/periph_gpio.o(.bss .bss.* COMMON)
    *host/periph_timer.o(.bss .bss.* COMMON)
    *host/periph_adc.o(.bss .bss.* COMMON)
    *host/periph_misc.o(.bss .bss.* COMMON)
    *host/usart_model.o(.bss .bss.* COMMON)
    *host/afe_model.o(.bss .bss.* COMMON)
    *host/pack_model.o(.bss .bss.* COMMON)
    *host/eeprom_model.o(.bss .bss.* COMMON)
    *host/stubs.o(.bss .bss.* COMMON)
    . = ALIGN(0x1000);
    sim_pack_state_end = .;
  }
}
INSERT AFTER .bss;
