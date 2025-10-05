/*
** EPITECH PROJECT, 2025
** gb
** File description:
** graphics
*/

#include "graphics.h"
#include "bus.h"

    #define GET_BIT(value, bit) (((value) >> (bit)) & 1)


static uint8_t get_col(uint8_t px1, uint8_t px2, int bit) {
    uint8_t b1 = GET_BIT(px1, bit);
    uint8_t b2 = GET_BIT(px2, bit);
    return (b2 << 1) + b1;
}

static void draw_line(int x, int y, int l, uint8_t px1, uint8_t px2)
{
    graph_put_pixel_grey(x + 0, y + l, get_col(px1, px2, 7));
    graph_put_pixel_grey(x + 1, y + l, get_col(px1, px2, 6));
    graph_put_pixel_grey(x + 2, y + l, get_col(px1, px2, 5));
    graph_put_pixel_grey(x + 3, y + l, get_col(px1, px2, 4));
    graph_put_pixel_grey(x + 4, y + l, get_col(px1, px2, 3));
    graph_put_pixel_grey(x + 5, y + l, get_col(px1, px2, 2));
    graph_put_pixel_grey(x + 6, y + l, get_col(px1, px2, 1));
    graph_put_pixel_grey(x + 7, y + l, get_col(px1, px2, 0));
}

void draw_tile(bus_t *bus, int x, int y, int tile)
{
    uint8_t lcdc = bus_read(bus, LCDC_ADDR);

    uint8_t tiles_bytes[16]; //= {0xC0, 0xC0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 00};

    for (int i = 0; i < 16; i++) {
        tiles_bytes[i] = bus_read(bus, 0x8000 + (16 * tile) + i);
    }

    draw_line(x, y, 0, tiles_bytes[0], tiles_bytes[1]);
    draw_line(x, y, 1, tiles_bytes[2], tiles_bytes[3]);
    draw_line(x, y, 2, tiles_bytes[4], tiles_bytes[5]);
    draw_line(x, y, 3, tiles_bytes[6], tiles_bytes[7]);
    draw_line(x, y, 4, tiles_bytes[8], tiles_bytes[9]);
    draw_line(x, y, 5, tiles_bytes[10], tiles_bytes[11]);
    draw_line(x, y, 6, tiles_bytes[12], tiles_bytes[13]);
    draw_line(x, y, 7, tiles_bytes[14], tiles_bytes[15]);
}

void debug_tiles(bus_t *bus, int nb) {
    int tc = 0;

    for (int j = 0; j < 18; j++)
    for (int i = 0; i < 20; i++) {
        draw_tile(bus, i * 8, j * 8, tc);
        tc++;
    }
}


void draw_vram(bus_t *bus) {
    int scx = 0;
    int scy = 0;

    for (int j = scy; j < 18 + scy; j++) {
        for (int i = scx; i < 20 + scx; i++) {
            if (bus_read(bus, 0x9800 + i + (j * 32)) != 0)
            draw_tile(bus, i * 8, j*8, bus_read(bus, 0x9800 + i + (j * 32)));
        }
    }
    //printf("\n");
}