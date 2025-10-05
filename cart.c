/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** cart
*/

#include "cart.h"

int open_cart(cart_t *cart, const char *fname)
{
    FILE *gb_file = fopen(fname, "rb"); // "rb" = read binary
    if (gb_file == NULL) {
        perror("Erreur lors de l'ouverture du gb_file");
        return 1;
    }

    fseek(gb_file, 0, SEEK_END);
    long size = ftell(gb_file);
    rewind(gb_file);

    printf("loading %s, %ldo\n", fname, size);

    long rom;
    if (size >= 0x8000)
        rom = fread(cart->rom, 1, 0x8000, gb_file);
    else
        rom = fread(cart->rom, 1, size, gb_file);


    fclose(gb_file);
    return 0;
}