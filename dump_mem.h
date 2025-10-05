/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** dump_mem
*/

#ifndef DUMP_MEM_H_
#define DUMP_MEM_H_


    #include "cpu.h"
    #include "bus.h"
    #include "io_regs.h"

    #define ROM_DUMP        0b00000001
    #define VRAM_DUMP       0b00000010
    #define IO_DUMP         0b00000100
    #define WRAM_DUMP       0b00001000
    #define CPU_DUMP        0b00010000
    #define OAM_DUMP        0b00100000
    #define HRAM_DUMP        0b01000000



void dump(cpu_t *cpu, bus_t *bus, uint16_t opt, const char *fname);

#endif /* !DUMP_MEM_H_ */
