/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** io_regs
*/

#ifndef IO_REGS_H_
    #define IO_REGS_H_


    #define P1_ADDR 0xFF00
    #define IE_ADDR 0xFFFF
    #define IF_ADDR 0xFF0F

    #define DMA_ADDR 0xFF46

    #define LCDC_ADDR 0xFF40
    #define STAT_ADDR 0xFF41
    #define SCY_ADDR 0xFF42
    #define SCX_ADDR 0xFF43
    #define LY_ADDR 0xFF44
    #define LYC_ADDR 0xFF45
    #define DMA_ADDR 0xFF46
    #define BGP_ADDR 0xFF47
    #define OGP0_ADDR 0xFF48
    #define OGP1_ADDR 0xFF49
    #define WY_ADDR 0xFF4A
    #define WX_ADDR 0xFF4B

    #define DIV_ADDR 0xFF04
    #define TIMA_ADDR 0xFF05
    #define TMA_ADDR 0xFF06
    #define TAC_ADDR 0xFF07

    //#define NR_REG(x, y) 0xFF00 + 



#endif /* !IO_REGS_H_ */
