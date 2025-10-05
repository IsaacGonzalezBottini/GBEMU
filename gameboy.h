/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** gameboy
*/

#ifndef GAMEBOY_H_
#define GAMEBOY_H_

    #include "cpu.h"
    #include "bus.h"
    #include "instructions.h"
    #include "timer.h"
    #include "interrupts.h"
    #include "lcd.h"
    #include "dma.h"

    #include "graphics.h"
    #include "inputs.h"

    #include "dump_mem.h"

    typedef struct gameboy_t {
        cpu_t cpu;
        bus_t bus;
    } gameboy_t;

void reset_gameboy(gameboy_t* gb);
void boot_gameboy(gameboy_t* gb);


#endif /* !GAMEBOY_H_ */
