#include "gameboy.h"

void reset_gameboy(gameboy_t *gb)
{
    for (int i = 0; i <= 0xFFFF; i++)
        bus_write(&gb->bus, i, 0);
}

void boot_gameboy(gameboy_t *gb)
{
    gb->cpu.A = 0x01;
    gb->cpu.B = 0x00;
    gb->cpu.C = 0x13;
    gb->cpu.D = 0x00;
    gb->cpu.E = 0xD8;
    gb->cpu.F = 0xB0;
    gb->cpu.H = 0x01;
    gb->cpu.L = 0x4D;
    gb->cpu.SP = 0xFFFE;
    gb->cpu.PC = 0x0100;

    gb->cpu.DIV_cycles = 0;
    gb->cpu.LY_cycles = 0;

    gb->cpu.pending_ime = 0;
    gb->cpu.next_cb = 0;
    gb->cpu.halted = 0;
    gb->cpu.stopped = 0;
    gb->cpu.IME = 0;


    bus_write(&gb->bus, TIMA_ADDR, 0x00);
    bus_write(&gb->bus, TMA_ADDR, 0x00);
    bus_write(&gb->bus, TAC_ADDR, 0xF8);

    bus_write(&gb->bus, LCDC_ADDR, 0x91);
    bus_write(&gb->bus, SCX_ADDR, 0x00);
    bus_write(&gb->bus, SCY_ADDR, 0x00);
    bus_write(&gb->bus, LYC_ADDR, 0x00);
    bus_write(&gb->bus, LY_ADDR, 0x00);
    bus_write(&gb->bus, BGP_ADDR, 0xFC);
    bus_write(&gb->bus, OGP0_ADDR, 0xFF);
    bus_write(&gb->bus, OGP1_ADDR, 0xFF);
    bus_write(&gb->bus, WY_ADDR, 0x00);
    bus_write(&gb->bus, WX_ADDR, 0x00);
    bus_write(&gb->bus, STAT_ADDR, 0x85);
    bus_write(&gb->bus, P1_ADDR, 0b11001111);

    bus_write(&gb->bus, IF_ADDR, 0xE1);
    gb->bus.ie = 0;

    gb->bus.dma_transfert = 0;
    
}
