/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** cpu
*/

#ifndef CPU_H_
#define CPU_H_

    #include <stdint.h>
    #include <stdio.h>
    #include <unistd.h>
    #include <stdlib.h>
    #include <stdbool.h> 

    #define FLAG_Z 0x80
    #define FLAG_N 0x40
    #define FLAG_H 0x20
    #define FLAG_C 0x10

    #define SET_FLAG(f) cpu->F |= f
    #define CLEAR_FLAG(f) cpu->F &= ~f
    #define RESET_FLAG() cpu->F = 0  

    #define GET_BIT(value, bit) (((value) >> (bit)) & 1)


    extern int gbl_test;

    typedef struct cpu_t {

        union {
            struct { uint8_t F; uint8_t A; };
            uint16_t AF;
        };
        union {
            struct { uint8_t C; uint8_t B; };
            uint16_t BC;
        };
        union {
            struct { uint8_t E; uint8_t D; };
            uint16_t DE;
        };
        union {
            struct { uint8_t L; uint8_t H; };
            uint16_t HL;
        };

        uint16_t PC;
        uint16_t SP;
        
        uint8_t IME;

        unsigned long int cycles;
        uint16_t  LY_cycles;
        uint16_t DIV_cycles;
        uint32_t LCD_cycles;
        uint16_t DIV16;

        bool pending_ime;
        bool next_cb;

        bool stopped;
        bool halted;
        
        
        unsigned long long int executed;



        bool debug;
    } cpu_t;



#endif /* !CPU_H_ */
