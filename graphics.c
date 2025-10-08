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
    for (int i = 0; i < 160; i++) {
        for (int j = 0; j < 144; j++)
        graph_put_pixel_grey(i, j, 0b11);

    }
    printf("scy::%d\n", bus_read(bus, SCY_ADDR));
    uint8_t scx = 8;//(int8_t)bus_read(bus, SCX_ADDR);
    uint8_t scy =  0;//bus_read(bus, SCY_ADDR);// bus_read(bus, SCY_ADDR);//(int8_t)bus_read(bus, SCY_ADDR);

    for (int j = 0; j < 32; j++) {
        for (int i = 0; i < 32; i++) {
            //if (bus_read(bus, 0x9800 + i + (j * 32)) != 0)
            draw_tile(bus, (i * 8) + scx, (j * 8) + scy, bus_read(bus, 0x9800 + (i) + (((j + 0) * 32))));
        }
    }

    
}


uint8_t get_color_pixel_on_tile_map(bus_t *bus, uint8_t x, uint8_t y) {
    //printf("x /%d %%%d  %d  y /%d %%%d  %d", x / 8, x % 8, x, y / 8, y % 8, y);
    uint8_t tile_id = bus_read(bus, 0x9800 + (x / 8) + ((y / 8) * 32));
    //printf("tile: %02X\n", tile_id);

    uint8_t pxx = x % 8;
    uint8_t pxy = y % 8;


    uint8_t oct_off = pxy * 2;

    uint8_t oct1 = bus_read(bus, 0x8000 + (tile_id * 16) + oct_off);
    uint8_t oct2 = bus_read(bus, 0x8000 + (tile_id * 16) + 1 + oct_off);

    //printf("octs: %02X %02X %02X %d\n", oct1, oct2, tile_id, get_col(oct1, oct2, pxx));
    if (pxx == 0)
    return get_col(oct1, oct2, 7);
    if (pxx == 1)
    return get_col(oct1, oct2, 6);
    if (pxx == 2)
    return get_col(oct1, oct2, 5);
    if (pxx == 3)
    return get_col(oct1, oct2, 4);
    if (pxx == 4)
    return get_col(oct1, oct2, 3);
    if (pxx == 5)
    return get_col(oct1, oct2, 2);
    if (pxx == 6)
    return get_col(oct1, oct2, 1);
    if (pxx == 7)
    return get_col(oct1, oct2, 0);
}

void draw_total_line(bus_t *bus, uint8_t line) {
    uint8_t scx = 0;
    uint8_t scy = bus_read(bus, SCY_ADDR);

    int px = 0;
    int coords = scx;
    for (int px = 0; px < 160; px++) {
        graph_put_pixel_grey(px, line, get_color_pixel_on_tile_map(bus, coords % 256, (line + scy) % 256));
        coords++;
    }//printf("\n\n");
    //exit(0);
}