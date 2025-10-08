/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** interrupts
*/

#include "interrupts.h"

void flag_interrupt(bus_t *bus, uint8_t flag)
{
    uint8_t IF = bus_read(bus, IF_ADDR);
    IF |= flag;
    bus_write(bus, IF_ADDR, IF);
    

}


static void jp_interrupt(cpu_t *cpu, bus_t *bus, uint16_t addr, uint16_t flag) {
    push_stack(cpu, bus, cpu->PC);
    uint8_t IF = bus_read(bus, IF_ADDR);
    bus_write(bus, IF_ADDR, IF & ~flag);
    cpu->IME = false;
    cpu->PC = addr;
    cpu->debug = false;
}

void handle_interrupts(cpu_t *cpu, bus_t *bus)
{
    if (!cpu->IME) return;
    uint8_t IF = bus_read(bus, IF_ADDR);
    
    uint8_t inte = IF & bus->ie;

    if (inte & INTERRUPT_VBLANK) jp_interrupt(cpu, bus, INTERRUPT_VBLANK_JUMP, INTERRUPT_VBLANK);
    if (inte & INTERRUPT_TIMER) jp_interrupt(cpu, bus, INTERRUPT_TIMER_JUMP, INTERRUPT_TIMER);
    if (inte & INTERRUPT_JOYPAD) jp_interrupt(cpu, bus, INTERRUPT_JOYPAD_JUMP, INTERRUPT_JOYPAD);
    //if (inte & INTERRUPT_LCD_STAT) jp_interrupt(cpu, bus, INTERRUPT_LCD_STAT_JUMP);
}


