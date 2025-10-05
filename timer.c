/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** timer
*/


#include "timer.h"
#include "interrupts.h"


static bool check_inc_tima(uint8_t tac, uint16_t old_div, uint16_t new_div) {
    if (!GET_BIT(tac, 2)) return false;


    uint8_t tac_val = (GET_BIT(tac, 1) << 1) + GET_BIT(tac, 0);
    uint8_t div_bit = 0;
    if (tac_val == 0b00) div_bit = 9;
    if (tac_val == 0b01) div_bit = 3;
    if (tac_val == 0b10) div_bit = 5;
    if (tac_val == 0b11) div_bit = 7;
    
    if (GET_BIT(old_div, div_bit) == 1 && GET_BIT(old_div, new_div = 0))
        return true;

}

void update_timers(cpu_t *cpu, bus_t *bus) {
    uint16_t div = cpu->DIV16;
    uint16_t new_div = div;


    if (cpu->DIV_cycles >= 256) {
        cpu->DIV_cycles = 0;
        cpu->DIV16++;
        bus_write(bus, DIV_ADDR, cpu->DIV16 >> 8);
        new_div = cpu->DIV16;
    }

    uint8_t tma = bus_read(bus, TMA_ADDR);
    uint8_t tac = bus_read(bus, TAC_ADDR);
    uint8_t tima = bus_read(bus, TIMA_ADDR);

    bool may_overflow = tima == 0xFF ? true : false;

    if (check_inc_tima(tac, div, new_div)) {
        tima++;
        bus_write(bus, TIMA_ADDR, tima);
        if (may_overflow) {
            bus_write(bus, TIMA_ADDR, tma);
            flag_interrupt(bus, INTERRUPT_TIMER);
        }
        
    }

    
}