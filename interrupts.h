/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** interrupts
*/

#ifndef INTERRUPTS_H_
#define INTERRUPTS_H_

    #define INTERRUPT_VBLANK 0x01
    #define INTERRUPT_LCD_STAT 0x02
    #define INTERRUPT_TIMER 0x04
    #define INTERRUPT_SERIAL 0x08
    #define INTERRUPT_JOYPAD 0x10

    #define INTERRUPT_VBLANK_JUMP 0x40
    #define INTERRUPT_LCD_STAT_JUMP 0x48
    #define INTERRUPT_TIMER_JUMP 0x50
    #define INTERRUPT_SERIAL_JUMP 0x58
    #define INTERRUPT_JOYPAD_JUMP 0x60

    #include "cpu.h"
    #include "bus.h"

void push_stack(cpu_t *cpu, bus_t *bus, uint16_t value);

void flag_interrupt(bus_t *bus, uint8_t flag);
void handle_interrupts(cpu_t *cpu, bus_t *bus);


#endif /* !INTERRUPTS_H_ */
