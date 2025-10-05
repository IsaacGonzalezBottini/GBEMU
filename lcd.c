/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** lcd
*/


#include "lcd.h"

static uint8_t handle_stat(cpu_t *cpu, bus_t *bus, uint8_t st, uint8_t ly) {
    uint8_t stat = st;
    uint8_t mode = 0;
    if (ly >= 144) {
        mode = 1;
    }  else {
        if (cpu->LY_cycles < 80)
            mode = 2; 
        else if (cpu->LY_cycles < 252)
            mode = 3;
        else
            mode = 0;
    }
    stat = (stat & 0b11111100) | mode;
    bus_write(bus, STAT_ADDR, stat);
    return stat;
    
}

static bool check_for_stat_interrupt(cpu_t *cpu, bus_t *bus, uint8_t old_stat, uint8_t new_stat ) {
    if (GET_BIT(old_stat, 0) == GET_BIT(new_stat, 0) && GET_BIT(old_stat, 1) == GET_BIT(new_stat, 1))
        return false;

    uint8_t mode = new_stat & 0b00000011;
    if (mode == 0 && GET_BIT(new_stat, 3)) return true; 
    if (mode == 1 && GET_BIT(new_stat, 4)) return true; 
    if (mode == 2 && GET_BIT(new_stat, 5)) return true;
    return false;
}

void update_ly(cpu_t *cpu, bus_t *bus) {
    uint8_t ly = bus_read(bus, LY_ADDR);
    
    uint8_t stat = bus_read(bus, STAT_ADDR);
    uint8_t new_stat = handle_stat(cpu, bus, stat, ly);

    if (check_for_stat_interrupt(cpu, bus, stat, new_stat)) {
        flag_interrupt(bus, INTERRUPT_LCD_STAT);
    }

    if (cpu->LY_cycles > 456) {
        cpu->LY_cycles = 0;
        ly++;
        if (ly > 153) ly = 0;
        if (ly == 144) {
            //printf("ly:%d\n", ly);
            flag_interrupt(bus, INTERRUPT_VBLANK);
        }
        if (GET_BIT(stat, 6) && ly == bus_read(bus, LYC_ADDR)) flag_interrupt(bus, INTERRUPT_LCD_STAT);
        bus_write(bus, LY_ADDR, ly);
    }


}