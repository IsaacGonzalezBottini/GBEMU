/*
** EPITECH PROJECT, 2025
** gb
** File description:
** graphics
*/

#ifndef __GRAPHICS__
#define __GRAPHICS__

#include <stdint.h>
#include <stdbool.h>
#include "bus.h"

void graph_start_window(int x, int y);
void graph_stop_window();
void graph_put_pixel(int x, int y, uint32_t c);
void graph_put_pixel_grey(int x, int y, uint8_t grey);
bool graph_window_quit();
void graph_render();


void draw_tile(bus_t *bus, int x, int y, int tile);
void draw_total_line(bus_t *bus, uint8_t line);
void debug_tiles(bus_t *bus, int nb);
void draw_vram(bus_t *bus);

#endif /* !GRAPHICS_H_ */
