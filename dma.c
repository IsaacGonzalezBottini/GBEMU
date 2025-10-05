#include "dma.h"
/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** dma
*/

void handle_dma(bus_t *bus)
{
    if (!bus->dma_transfert) return;
    bus->dma_transfert = 0;
    
    uint16_t src_adddr = bus_read(bus, DMA_ADDR) << 8;
    //printf("dma %04X\n", src_adddr); 
    for (int i = 0; i < 160; i++) {
        bus->oam[i] = bus_read(bus, src_adddr + i);
    }
}