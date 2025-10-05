/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** dump_mem
*/


#include "dump_mem.h"
#include <fcntl.h>

static void dump_cpu(cpu_t *cpu, int fd) {
    dprintf(fd, "cpu:\n");
    dprintf(fd, "\tA: 0x%02X     AF: 0x%04X     LY_cycles: %u\n", cpu->A, cpu->AF, cpu->LY_cycles);
    dprintf(fd, "\tB: 0x%02X     BC: 0x%04X     DIV_cycles:%u\n", cpu->B, cpu->BC, cpu->DIV_cycles);
    dprintf(fd, "\tC: 0x%02X     DE: 0x%04X\n", cpu->C, cpu->DE);
    dprintf(fd, "\tD: 0x%02X     HL: 0x%04X     DIV16:     0x%04X\n", cpu->D, cpu->HL, cpu->DIV16);
    dprintf(fd, "\tE: 0x%02X\n", cpu->E);
    dprintf(fd, "\tH: 0x%02X     PC: 0x%04X     IME: %d\n", cpu->H,  cpu->PC, cpu->IME);
    dprintf(fd, "\tL: 0x%02X     SP: 0x%04X\n", cpu->L, cpu->SP);
    dprintf(fd, "\tF: 0x%02X     Z:%d N:%d H:%d C:%d\n", cpu->F,
        GET_BIT(cpu->F, 7),
        GET_BIT(cpu->F, 6),
        GET_BIT(cpu->F, 5),
        GET_BIT(cpu->F, 4));
    dprintf(fd, "\n\n");
}

static void dump_rom(bus_t *bus, int fd) {
    dprintf(fd, "rom:\n");
    for (int i = 0; i < 0x8000; i += 32) {
        dprintf(fd, "\t0x%04X  ", i);
        for (int j = 0; j < 32; j++)
            dprintf(fd, "%02X ", bus->cart.rom[i + j]);
        dprintf(fd, "\n");
    }
    dprintf(fd, "\n\n");
}

static void dump_io(bus_t *bus, cpu_t *cpu, int fd) {
    dprintf(fd, "io:\n");
    for (int i = 0; i < 128; i += 32) {
        dprintf(fd, "\t0x%04X  ", i + 0xFF00);
        for (int j = 0; j < 32; j++)
            dprintf(fd, "%02X ", bus->io[i + j]);
        dprintf(fd, "\n");
    }
    dprintf(fd, "\n");

    uint8_t P1 = bus_read(bus, P1_ADDR);
    dprintf(fd, "\tP1: 0x%02X  unused(%d%d)   buttons:%d  dpad:%d  %d%d%d%d\n", P1,
        GET_BIT(P1, 7),
        GET_BIT(P1, 6),
        GET_BIT(P1, 5),
        GET_BIT(P1, 4),
        GET_BIT(P1, 3),
        GET_BIT(P1, 2),
        GET_BIT(P1, 1),
        GET_BIT(P1, 0)
    );

    uint8_t DIV = bus_read(bus, DIV_ADDR);
    uint8_t TIMA = bus_read(bus, TIMA_ADDR);
    uint8_t TMA = bus_read(bus, TMA_ADDR);
    uint8_t TAC = bus_read(bus, TAC_ADDR);
    dprintf(fd, "\tDIV: 0x%02X (DIV16: 0x%04X)  TIMA: 0x%02X    TMA: 0x%02X    TAC: 0x%02X\n", 
        DIV,
        cpu->DIV16,
        TIMA,
        TMA,
        TAC
    );

    uint8_t IF = bus_read(bus, IF_ADDR);
    uint8_t IE = bus_read(bus, IE_ADDR);
    dprintf(fd, "\tIF: 0x%02X VBLANK:%d  LCD:%d  TIMER:%d  SERIAL:%d  JOYP:%d  unused(%d%d%d)\n",
        IF,
        GET_BIT(IF, 0),
        GET_BIT(IF, 1),
        GET_BIT(IF, 2),
        GET_BIT(IF, 3),
        GET_BIT(IF, 4),
        GET_BIT(IF, 5),
        GET_BIT(IF, 6),
        GET_BIT(IF, 7)
    );
    dprintf(fd, "\tIE: 0x%02X VBLANK:%d  LCD:%d  TIMER:%d  SERIAL:%d  JOYP:%d  unused(%d%d%d)\n",
        IE,
        GET_BIT(IE, 0),
        GET_BIT(IE, 1),
        GET_BIT(IE, 2),
        GET_BIT(IE, 3),
        GET_BIT(IE, 4),
        GET_BIT(IE, 5),
        GET_BIT(IE, 6),
        GET_BIT(IE, 7)
    );
    
    uint8_t LCDC = bus_read(bus, LCDC_ADDR);
    dprintf(fd, "\tLCDC: 0x%02X  enable:%d  tilemap:%d  wenable:%d  bg&w_tdata:%d  bg_tmap:%d  sp_size:%d  spenable:%d  bg&wenable:%d\n",
        LCDC,
        GET_BIT(LCDC, 7),
        GET_BIT(LCDC, 6),
        GET_BIT(LCDC, 5),
        GET_BIT(LCDC, 4),
        GET_BIT(LCDC, 3),
        GET_BIT(LCDC, 2),
        GET_BIT(LCDC, 1),
        GET_BIT(LCDC, 0)
        
    );

    uint8_t STAT = bus_read(bus, STAT_ADDR);
    dprintf(fd, "\tSTAT: 0x%02X  unused(%d)  LY=LYCIenable:%d  m2oamIenable:%d  m1VBLANKIenable:%d  m0HBLANKIenable:%d  LY=LYCflag:%d  mode:%d%d\n",
        STAT,
        GET_BIT(STAT, 7),
        GET_BIT(STAT, 6),
        GET_BIT(STAT, 5),
        GET_BIT(STAT, 4),
        GET_BIT(STAT, 3),
        GET_BIT(STAT, 2),
        GET_BIT(STAT, 1),
        GET_BIT(STAT, 0)
        
    );

    dprintf(fd, "\tDMA:%02X (oamtransfert:%d)   LY: 0x%02X   LYC: 0x%02X   SCY: 0x%02X   SCX: 0x%02X   WY: 0x%02X   WX: 0x%02X   \n",
        bus_read(bus, DMA_ADDR),
        bus->dma_transfert,
        bus_read(bus, LY_ADDR),
        bus_read(bus, LYC_ADDR),
        bus_read(bus, SCY_ADDR),
        bus_read(bus, SCX_ADDR),
        bus_read(bus, WY_ADDR),
        bus_read(bus, WX_ADDR)
    );
    
    dprintf(fd, "\n\n");
}

static void dump_vram(bus_t *bus, int fd) {
    dprintf(fd, "vram:\n");

    dprintf(fd, "\ttileblock0:\n");
    uint8_t tilecounter = 0;
    for (int i = 0; i <= 0x7F0; i += 16) {
        dprintf(fd, "\ttile 0x%02X 0x%04X-0x%04X : ", tilecounter, 0x8000 + i, 0x8000 + i + 0xF);
        dprintf(fd, "[ ");
        for (int j = 0; j < 16; j++)
            dprintf(fd, "%02X ", bus_read(bus, 0x8000 + i + j));
        dprintf(fd, "]\n");
        tilecounter++;
    }
    dprintf(fd, "\ttileblock1:\n");
    tilecounter = 0;
    for (int i = 0; i <= 0x7F0; i += 16) {
        dprintf(fd, "\ttile 0x%02X 0x%04X-0x%04X : ", tilecounter, 0x8800 + i, 0x8800 + i + 0xF);
        dprintf(fd, "[ ");
        for (int j = 0; j < 16; j++)
            dprintf(fd, "%02X ", bus_read(bus, 0x8800 + i + j));
        dprintf(fd, "]\n");
        tilecounter++;
    }
    dprintf(fd, "\ttileblock2:\n");
    tilecounter = 0;
    for (int i = 0; i <= 0x7F0; i += 16) {
        dprintf(fd, "\ttile 0x%02X 0x%04X-0x%04X : ", tilecounter, 0x9000 + i, 0x9000 + i + 0xF);
        dprintf(fd, "[ ");
        for (int j = 0; j < 16; j++)
            dprintf(fd, "%02X ", bus_read(bus, 0x9000 + i + j));
        dprintf(fd, "]\n");
        tilecounter++;
    }
    dprintf(fd, "\n\ttilemap1:");
    for (int i = 0x9800; i < 0x9C00; i++) {
        if (i % 32 == 0) dprintf(fd, "\n\t");
        dprintf(fd, "%02X ", bus_read(bus, i));
    }
    dprintf(fd, "\n\ttilemap2:");
    for (int i = 0x9C00; i <= 0x9FFF; i++) {
        if (i % 32 == 0) dprintf(fd, "\n\t");
        dprintf(fd, "%02X ", bus_read(bus, i));
    }
    dprintf(fd, "\n\n");

}

static void dump_oam(bus_t *bus, int fd) {
    dprintf(fd, "oam:\n");

    uint8_t spcount = 0;
    for (int i = 0xFE00; i < 0xFE9F; i += 4) {
        dprintf(fd, "\tsprite:%02d 0x%04X-0x%04X [ Y:%02X X:%02X TILE:%02X FLAGS:%d%d%d%d ]\n",
            spcount,
            i,
            i + 3,
            bus_read(bus, i),
            bus_read(bus, i + 1),
            bus_read(bus, i + 2),
            GET_BIT(bus_read(bus, i + 3), 7),
            GET_BIT(bus_read(bus, i + 3), 6),
            GET_BIT(bus_read(bus, i + 3), 5),
            GET_BIT(bus_read(bus, i + 3), 4)
        );
        spcount++;
    }
    dprintf(fd, "\n\n");

}

static void dump_hram(bus_t *bus, int fd) {
    dprintf(fd, "hram:\n");
    for (int i = 0; i < 127; i += 32) {
        dprintf(fd, "\t0x%04X  ", i + 0xFF80);
        for (int j = 0; j < 32; j++)
            dprintf(fd, "%02X ", bus->hram[i + j]);
        dprintf(fd, "\n");
    }
    dprintf(fd, "\n");
}

static void dump_wram(bus_t *bus, int fd) {
    dprintf(fd, "wram:\n");
    for (int i = 0; i < 2000; i += 32) {
        dprintf(fd, "\t0x%04X  ", i + 0xC000);
        for (int j = 0; j < 32; j++)
            dprintf(fd, "%02X ", bus->wram[i + j]);
        dprintf(fd, "\n");
    }
    dprintf(fd, "\n");
}

void dump(cpu_t *cpu, bus_t *bus, uint16_t opt, const char *fname) {

    int fd = 0;

    if (fname != NULL)
        fd = open(fname, O_WRONLY | O_CREAT | O_TRUNC, 0644);


    if (opt & CPU_DUMP)     dump_cpu(cpu, fd);
    if (opt & ROM_DUMP)     dump_rom(bus, fd);
    if (opt & IO_DUMP)      dump_io(bus, cpu, fd);
    if (opt & VRAM_DUMP)    dump_vram(bus, fd);
    if (opt & OAM_DUMP)     dump_oam(bus, fd);
    if (opt & HRAM_DUMP)    dump_hram(bus, fd);
    if (opt & WRAM_DUMP)    dump_wram(bus, fd);
}

     