/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** sdl
*/


#include "../graphics.h"
#include "../inputs.h"

#include <SDL2/SDL.h>

SDL_Window *window;
SDL_Renderer *renderer;
SDL_Texture *texture;
Uint32 *pixels;

bool quit = false;

void graph_start_window(int x, int y) {
    window = SDL_CreateWindow(
        "Texture 160x144 (x4)",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        x,
        y,
        0
    );

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        160,
        144
    );

    pixels = malloc(160 * 144 * sizeof(Uint32));
    memset(pixels, 0, 160 * 144 * sizeof(Uint32));

    

}
void graph_stop_window() {

}


void graph_put_pixel(int x, int y, uint32_t c) {
    if (x < 160 && y < 144)
    pixels[y * 160 + x] = c;
}
void graph_put_pixel_grey(int x, int y, uint8_t grey) {
    uint32_t c = 0;
    if (grey == 00) c = 0xFFFFFF;
    if (grey == 01) c = 0x88C070;
    if (grey == 10) c = 0x346856;
    if (grey == 11) c = 0x000000;
    graph_put_pixel(x, y, c);
}
bool graph_window_quit() {
    return quit;
}
void graph_render() {
    SDL_UpdateTexture(texture, NULL, pixels, 160 * sizeof(Uint32));
    SDL_RenderClear(renderer);
    SDL_Rect dest = {0, 0, 160 * 10, 144 * 10};
    SDL_RenderCopy(renderer, texture, NULL, &dest);
    SDL_RenderPresent(renderer);
}


void start_inputs() {

}
void stop_inputs() {

}
void handle_inputs(inputs_t *inputs) {
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
            quit = true;
        if (event.type == SDL_KEYDOWN) {

            switch (event.key.keysym.sym)
            {
            case SDLK_RETURN:
                inputs->start = true;
                break;
            case SDLK_ESCAPE:
                exit(0);
                break;
            
            default:
                break;
            }
            


        }
    }
    
}