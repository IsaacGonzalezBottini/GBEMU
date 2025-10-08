/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** bus
*/


#include "bus.h"




uint8_t bus_read(bus_t *bus, uint16_t addr) {
    if (addr <= 0x7FFF) return bus->cart.rom[addr]; // accès ROM
    if (addr >= 0x8000 && addr <= 0x9FFF) return bus->vram[addr - 0x8000]; // accès vram
    if (addr >= 0xA000 && addr <= 0xBFFF) return bus->cart.sram[addr - 0xA000]; // accès sram
    if (addr >= 0xC000 && addr <= 0xDFFF) return bus->wram[addr - 0xC000]; // accès wram
    if (addr >= 0xE000 && addr <= 0xFDFF) return bus->echoram[addr - 0xE000]; // accès echo
    if (addr >= 0xFE00 && addr <= 0xFE9F) return bus->oam[addr - 0xFE00]; // accès oam 
    if (addr >= 0xFEA0 && addr <= 0xFEFF) return bus->unused[addr - 0xFEA0]; // accès unused 
    if (addr >= 0xFF00 && addr <= 0xFF7F) return bus->io[addr - 0xFF00]; // accès io
    if (addr >= 0xFF80 && addr <= 0xFFFE) return bus->hram[addr - 0xFF80]; // accès hram 
    if (addr == 0xFFFF) return bus->ie;

    return 0xFF;
}

uint16_t bus_read_16(bus_t *bus, uint16_t addr)
{
    uint8_t lb = bus_read(bus, addr);
    uint8_t hb = bus_read(bus, addr + 1);
    return lb + (hb << 8);
}
static int gbl;
void bus_write(bus_t *bus, uint16_t addr, uint8_t value) {

    if (addr == DIV_ADDR) bus->io[4] = 0; // DIV reset
    if (addr == DMA_ADDR) bus->dma_transfert = true;

    if (addr >= 0x8000 && addr <= 0x9FFF) printf("wrinting in vram %04X %d\n", gbl_test, gbl++);
    if (addr >= 0x8000 && addr <= 0x9FFF) bus->vram[addr - 0x8000] = value;
    if (addr >= 0xA000 && addr <= 0xBFFF) bus->cart.sram[addr - 0xA000] = value;
    if (addr >= 0xC000 && addr <= 0xDFFF) bus->wram[addr - 0XC000] = value;
    if (addr >= 0xE000 && addr <= 0xFDFF) bus->echoram[addr - 0xE000] = value; 
    if (addr >= 0xFE00 && addr <= 0xFE9F) bus->oam[addr - 0xFE00] = value; 
    if (addr >= 0xFEA0 && addr <= 0xFEFF) bus->unused[addr - 0xFEA0] = value; 
    if (addr >= 0xFF00 && addr <= 0xFF7F) bus->io[addr - 0xFF00] = value;
    if (addr >= 0xFF80 && addr <= 0xFFFE) bus->hram[addr - 0xFF80] = value;
    if (addr == 0xFFFF) bus->ie = value;
    
}

void bus_write_16(bus_t *bus, uint16_t addr, uint16_t value) {
    bus_write(bus, addr, value);
    bus_write(bus, addr + 1, value >> 8);
}


