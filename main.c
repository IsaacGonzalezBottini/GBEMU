/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** main
*/

#include "gameboy.h"


void fill_mem(gameboy_t *gb, uint16_t addr ,uint8_t arr[256]) {
    for (int i = 0; i < 256; i++)
        bus_write(&gb->bus, addr + i, arr[i]);
}


int main() {


    gameboy_t gb;
    reset_gameboy(&gb);
    boot_gameboy(&gb);

    open_cart(&gb.bus.cart, "Tetris.gb");
    dump(&gb.cpu, &gb.bus, ROM_DUMP | IO_DUMP, "rom");


    //printf("%02X\n", bus_read(&gb.bus, 0xFFBC));
    //return;
    graph_start_window(1600, 1440);
    
    
    while (!graph_window_quit())
    {
        execute(&gb.cpu, &gb.bus);
        update_timers(&gb.cpu, &gb.bus);
        update_ly(&gb.cpu, &gb.bus);
        handle_dma(&gb.bus);


        handle_interrupts(&gb.cpu, &gb.bus);

        if (gb.cpu.executed % 1000000 == 0) {
            //printf("%lld\n", gb.cpu.executed);
            dump(&gb.cpu, &gb.bus, VRAM_DUMP | OAM_DUMP | IO_DUMP | CPU_DUMP | HRAM_DUMP | WRAM_DUMP, "zdump");
            
        }
        
        if (gb.cpu.LCD_cycles > 70224) {
            draw_vram(&gb.bus);
            graph_render();
            gb.cpu.LCD_cycles = 0;
        }

        handle_inputs(NULL);
       // if (gb.cpu.executed % 10000 == 0)
        
    }
    
    

    
    

    return 0;
}






