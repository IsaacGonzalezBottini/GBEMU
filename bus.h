/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** bus
*/

#ifndef BUS_H_
#define BUS_H_


    #include <stdint.h>
    #include <stdio.h>
    #include <unistd.h>
    #include <stdlib.h>
    #include <stdarg.h>
    #include <stdbool.h>

    #include "cart.h"

    #include "io_regs.h"

    extern  int gbl_test;



    typedef struct bus {
        cart_t           cart;
        uint8_t    vram[2000];
        uint8_t    wram[2000];
        uint8_t echoram[7679];
        uint8_t      oam[160];
        uint8_t    unused[96];
        uint8_t       io[128];
        uint8_t     hram[127];
        uint8_t            ie;

        bool    dma_transfert;
    } bus_t;


uint8_t bus_read(bus_t *bus, uint16_t addr);
uint16_t bus_read_16(bus_t *bus, uint16_t addr);
void bus_write(bus_t *bus, uint16_t addr, uint8_t value);
void bus_write_16(bus_t *bus, uint16_t addr, uint16_t value);


#endif /* !BUS_H_ */
