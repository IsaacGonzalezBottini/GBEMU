/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** cart
*/

#ifndef CART_H_
#define CART_H_


    #include <stdint.h>
    #include <stdio.h>
    #include <unistd.h>
    #include <stdlib.h>


    typedef struct cart {
        uint8_t rom[0x8000];
        uint8_t sram[0x2000];
    } cart_t;


int open_cart(cart_t *cart, const char *fname);
#endif /* !CART_H_ */
