/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** instructions
*/

#ifndef INSTRUCTIONS_H_
#define INSTRUCTIONS_H_

    #include "cpu.h"
    #include "bus.h"
    #include <stddef.h>

    #define REG_A offsetof(cpu_t, A)
    #define REG_B offsetof(cpu_t, B)
    #define REG_C offsetof(cpu_t, C)
    #define REG_D offsetof(cpu_t, D)
    #define REG_E offsetof(cpu_t, E)
    #define REG_F offsetof(cpu_t, F)
    #define REG_H offsetof(cpu_t, H)
    #define REG_L offsetof(cpu_t, L)

    #define REG_AF offsetof(cpu_t, AF)
    #define REG_BC offsetof(cpu_t, BC)
    #define REG_DE offsetof(cpu_t, DE)
    #define REG_HL offsetof(cpu_t, HL)

    


uint8_t  *get_reg(cpu_t *cpu, size_t offset);
uint16_t *get_reg_16(cpu_t *cpu, size_t offset);

void set_stack_pointer(cpu_t *cpu, uint16_t addr);
void push_stack(cpu_t *cpu, bus_t *bus, uint16_t value);
uint16_t pop_stack(cpu_t *cpu, bus_t *bus);

void execute(cpu_t *cpu, bus_t *bus);

uint8_t nop(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t stop(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t halt(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t ld_r_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_r_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_rr_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_prr_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_phl_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_r_prr(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_a_hli(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);  
uint8_t ld_hli_a(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_a_hld(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_hld_a(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_a16_sp(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_a16_a(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_a_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_sp_hl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_hl_sp_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_pc_a(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ld_a_pc(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ldh_a_a8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ldh_a8_a(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t push_rr(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t pop_rr(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t inc_rr(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t dec_rr(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t inc_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t dec_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t inc_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t dec_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t add_a_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t add_a_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t add_a_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t adc_a_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t adc_a_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t adc_a_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t add_sp_r8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t sub_a_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t sub_a_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t sub_a_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t sbc_a_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t sbc_a_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t sbc_a_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t add_hl_rr(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t scf(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t daa(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t rla(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t rlca(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t rra(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t rrca(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ccf(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t cpl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t and_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t and_hl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t and_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t or_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t or_hl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t or_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t xor_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t xor_hl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t xor_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t cp_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t cp_hl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t cp_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t jr_r8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t jr_c_r8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t jr_nc_r8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t jr_z_r8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2); 
uint8_t jr_nz_r8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t jp_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t jp_c_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t jp_nc_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t jp_z_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t jp_nz_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t jp_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t call_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ret(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t reti(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t call_z_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t call_nz_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t call_c_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t call_nc_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t ret_z(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ret_nz(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ret_c(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t ret_nc(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t ei(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t di(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t rst(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);



uint8_t prefix_cb(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t rlc_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t rlc_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t rrc_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t rrc_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t rl_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t rl_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t rr_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t rr_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t sla_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t sla_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t sra_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t sra_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t srl_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t srl_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t swap_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t swap_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t bit_r_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t bit_phl_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

uint8_t res_r_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t res_phl_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t set_r_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);
uint8_t set_phl_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2);

    typedef struct instructions_t
    {
        uint8_t code;
        uint8_t (*fn) (cpu_t*, bus_t*, size_t, size_t);
        size_t r1;
        size_t r2;
    }instructions_t;

    
    
    
   


    
   
  
    
    
    
static const instructions_t instructions[256] = {
    {0x00, nop, 0, 0},
    {0x01, ld_rr_n, REG_BC, 0},
    {0x02, ld_prr_r, REG_BC, REG_A},
    {0x03, inc_rr, REG_BC, 0},
    {0x04, inc_r, REG_B, 0},
    {0x05, dec_r, REG_B, 0},
    {0x06, ld_r_n, REG_B, 0},
    {0x07, rlca, 0, 0},
    {0x08, ld_a16_sp, 0, 0},
    {0x09, add_hl_rr, REG_BC, 0},
    {0x0A, ld_r_prr, REG_A, REG_BC},
    {0x0B, dec_rr, REG_BC, 0},
    {0x0C, inc_r, REG_C, 0},
    {0x0D, dec_r, REG_C, 0},
    {0x0E, ld_r_n, REG_C, 0},
    {0x0F, rrca, 0, 0},
    {0x10, stop, 0, 0},
    {0x11, ld_rr_n, REG_DE, 0},
    {0x12, ld_prr_r, REG_DE, REG_A},
    {0x13, inc_rr, REG_DE, 0},
    {0x14, inc_r, REG_D, 0},
    {0x15, dec_r, REG_D, 0},
    {0x16, ld_r_n, REG_D, 0},
    {0x17, rla, 0, 0},
    {0x18, jr_r8, 0, 0},
    {0x19, add_hl_rr, REG_DE, 0},
    {0x1A, ld_r_prr, REG_A, REG_DE},
    {0x1B, dec_rr, REG_DE, 0},
    {0x1C, inc_r, REG_E, 0},
    {0x1D, dec_r, REG_E, 0},
    {0x1E, ld_r_n, REG_E, 0},
    {0x1F, rra, 0, 0},
    {0x20, jr_nz_r8, 0, 0},
    {0x21, ld_rr_n, REG_HL, 0},
    {0x22, ld_hli_a, 0, 0},
    {0x23, inc_rr, REG_HL, 0},
    {0x24, inc_r, REG_H, 0},
    {0x25, dec_r, REG_H, 0},
    {0x26, ld_r_n, REG_H, 0},
    {0x27, daa, 0, 0},
    {0x28, jr_z_r8, 0, 0},
    {0x29, add_hl_rr, REG_HL, 0},
    {0x2A, ld_a_hli, 0, 0},
    {0x2B, dec_rr, REG_HL, 0},
    {0x2C, inc_r, REG_L, 0},
    {0x2D, dec_r, REG_L, 0},
    {0x2E, ld_r_n, REG_L, 0},
    {0x2F, cpl, 0, 0},
    {0x30, jr_nc_r8, 0, 0},
    {0x31, ld_rr_n, offsetof(cpu_t, SP), 0},
    {0x32, ld_hld_a, 1, 0},
    {0x33, inc_rr, offsetof(cpu_t, SP), 0},
    {0x34, inc_phl, 0, 0},
    {0x35, dec_phl, 0, 0},
    {0x36, ld_phl_n, REG_HL, 0},
    {0x37, scf, 0, 0},
    {0x38, jr_c_r8, 0, 0},
    {0x39, add_hl_rr, offsetof(cpu_t, SP), 0},
    {0x3A, ld_a_hld, 1, 0},
    {0x3B, dec_rr, offsetof(cpu_t, SP), 0},
    {0x3C, inc_r, REG_A, 0},
    {0x3D, dec_r, REG_A, 0},
    {0x3E, ld_r_n, REG_A, 0},
    {0x3F, ccf, 0, 0},
    {0x40, ld_r_r, REG_B, REG_B},
    {0x41, ld_r_r, REG_B, REG_C},
    {0x42, ld_r_r, REG_B, REG_D},
    {0x43, ld_r_r, REG_B, REG_E},
    {0x44, ld_r_r, REG_B, REG_H},
    {0x45, ld_r_r, REG_B, REG_L},
    {0x46, ld_r_prr, REG_B, REG_HL},
    {0x47, ld_r_r, REG_B, REG_A},
    {0x48, ld_r_r, REG_C, REG_B},
    {0x49, ld_r_r, REG_C, REG_C},
    {0x4A, ld_r_r, REG_C, REG_D},
    {0x4B, ld_r_r, REG_C, REG_E},
    {0x4C, ld_r_r, REG_C, REG_H},
    {0x4D, ld_r_r, REG_C, REG_L},
    {0x4E, ld_r_prr, REG_C, REG_HL},
    {0x4F, ld_r_r, REG_C, REG_A},
    {0x50, ld_r_r, REG_D, REG_B},
    {0x51, ld_r_r, REG_D, REG_C},
    {0x52, ld_r_r, REG_D, REG_D},
    {0x53, ld_r_r, REG_D, REG_E},
    {0x54, ld_r_r, REG_D, REG_H},
    {0x55, ld_r_r, REG_D, REG_L},
    {0x56, ld_r_prr, REG_D, REG_HL},
    {0x57, ld_r_r, REG_D, REG_A},
    {0x58, ld_r_r, REG_E, REG_B},
    {0x59, ld_r_r, REG_E, REG_C},
    {0x5A, ld_r_r, REG_E, REG_D},
    {0x5B, ld_r_r, REG_E, REG_E},
    {0x5C, ld_r_r, REG_E, REG_H},
    {0x5D, ld_r_r, REG_E, REG_L},
    {0x5E, ld_r_prr, REG_E, REG_HL},
    {0x5F, ld_r_r, REG_E, REG_A},
    {0x60, ld_r_r, REG_H, REG_B},
    {0x61, ld_r_r, REG_H, REG_C},
    {0x62, ld_r_r, REG_H, REG_D},
    {0x63, ld_r_r, REG_H, REG_E},
    {0x64, ld_r_r, REG_H, REG_H},
    {0x65, ld_r_r, REG_H, REG_L},
    {0x66, ld_r_prr, REG_H, REG_HL},
    {0x67, ld_r_r, REG_H, REG_A},
    {0x68, ld_r_r, REG_L, REG_B},
    {0x69, ld_r_r, REG_L, REG_C},
    {0x6A, ld_r_r, REG_L, REG_D},
    {0x6B, ld_r_r, REG_L, REG_E},
    {0x6C, ld_r_r, REG_L, REG_H},
    {0x6D, ld_r_r, REG_L, REG_L},
    {0x6E, ld_r_prr, REG_L, REG_HL},
    {0x6F, ld_r_r, REG_L, REG_A},
    {0x70, ld_prr_r, REG_HL, REG_B},
    {0x71, ld_prr_r, REG_HL, REG_C},
    {0x72, ld_prr_r, REG_HL, REG_D},
    {0x73, ld_prr_r, REG_HL, REG_E},
    {0x74, ld_prr_r, REG_HL, REG_H},
    {0x75, ld_prr_r, REG_HL, REG_L},
    {0x76, halt, 0, 0},
    {0x77, ld_prr_r, REG_HL, REG_A},
    {0x78, ld_r_r, REG_A, REG_B},
    {0x79, ld_r_r, REG_A, REG_C},
    {0x7A, ld_r_r, REG_A, REG_D},
    {0x7B, ld_r_r, REG_A, REG_E},
    {0x7C, ld_r_r, REG_A, REG_H},
    {0x7D, ld_r_r, REG_A, REG_L},
    {0x7E, ld_r_prr, REG_A, REG_HL},
    {0x7F, ld_r_r, REG_A, REG_A},
    {0x80, add_a_r, REG_B, 0},
    {0x81, add_a_r, REG_C, 0},
    {0x82, add_a_r, REG_D, 0},
    {0x83, add_a_r, REG_E, 0},
    {0x84, add_a_r, REG_H, 0},
    {0x85, add_a_r, REG_L, 0},
    {0x86, add_a_phl, 0, 0},
    {0x87, add_a_r, REG_A, 0},
    {0x88, adc_a_r, REG_B, 0},
    {0x89, adc_a_r, REG_C, 0},
    {0x8A, adc_a_r, REG_D, 0},
    {0x8B, adc_a_r, REG_E, 0},
    {0x8C, adc_a_r, REG_H, 0},
    {0x8D, adc_a_r, REG_L, 0},
    {0x8E, adc_a_phl, 0, 0},
    {0x8F, adc_a_r, REG_A, 0},
    {0x90, sub_a_r, REG_B, 0},
    {0x91, sub_a_r, REG_C, 0},
    {0x92, sub_a_r, REG_D, 0},
    {0x93, sub_a_r, REG_E, 0},
    {0x94, sub_a_r, REG_H, 0},
    {0x95, sub_a_r, REG_L, 0},
    {0x96, sub_a_phl, 0, 0},
    {0x97, sub_a_r, REG_A, 0},
    {0x98, sbc_a_r, REG_B, 0},
    {0x99, sbc_a_r, REG_C, 0},
    {0x9A, sbc_a_r, REG_D, 0},
    {0x9B, sbc_a_r, REG_E, 0},
    {0x9C, sbc_a_r, REG_H, 0},
    {0x9D, sbc_a_r, REG_L, 0},
    {0x9E, sbc_a_phl, 0, 0},
    {0x9F, sbc_a_r, REG_A, 0},
    {0xA0, and_r, REG_B, 0},
    {0xA1, and_r, REG_C, 0},
    {0xA2, and_r, REG_D, 0},
    {0xA3, and_r, REG_E, 0},
    {0xA4, and_r, REG_H, 0},
    {0xA5, and_r, REG_L, 0},
    {0xA6, and_hl, REG_L, 0},
    {0xA7, and_r, REG_A, 0},
    {0xA8, xor_r, REG_B, 0},
    {0xA9, xor_r, REG_C, 0},
    {0xAA, xor_r, REG_D, 0},
    {0xAB, xor_r, REG_E, 0},
    {0xAC, xor_r, REG_H, 0},
    {0xAD, xor_r, REG_L, 0},
    {0xAE, xor_hl, REG_L, 0},
    {0xAF, xor_r, REG_A, 0},
    {0xB0, or_r, REG_B, 0},
    {0xB1, or_r, REG_C, 0},
    {0xB2, or_r, REG_D, 0},
    {0xB3, or_r, REG_E, 0},
    {0xB4, or_r, REG_H, 0},
    {0xB5, or_r, REG_L, 0},
    {0xB6, or_hl, REG_L, 0},
    {0xB7, or_r, REG_A, 0},
    {0xB8, cp_r, REG_B, 0},
    {0xB9, cp_r, REG_C, 0},
    {0xBA, cp_r, REG_D, 0},
    {0xBB, cp_r, REG_E, 0},
    {0xBC, cp_r, REG_H, 0},
    {0xBD, cp_r, REG_L, 0},
    {0xBE, cp_hl, REG_L, 0},
    {0xBF, cp_r, REG_A, 0},
    {0xC0, ret_nz, 0, 0},
    {0xC1, pop_rr, REG_BC, 0},
    {0xC2, jp_nz_a16, 0, 0},
    {0xC3, jp_a16, 0, 0},
    {0xC4, call_nz_a16, 0, 0},
    {0xC5, push_rr, REG_BC, 0},
    {0xC6, add_a_d8, 0, 0},
    {0xC7, rst, 0x00, 0},
    {0xC8, ret_z, 0, 0},
    {0xC9, ret, 0, 0},
    {0xCA, jp_z_a16, 0, 0},
    {0xCB, prefix_cb, 0, 0},
    {0xCC, call_z_a16, 0, 0},
    {0xCD, call_a16, 0, 0},
    {0xCE, adc_a_d8, 0, 0},
    {0xCF, rst, 0x08, 0},
    {0xD0, ret_nc, 0, 0},
    {0xD1, pop_rr, REG_DE, 0},
    {0xD2, jp_c_a16, 0, 0},
    {0xD3, NULL, 0, 0},
    {0xD4, call_nc_a16, 0, 0},
    {0xD5, push_rr, REG_DE, 0},
    {0xD6, sub_a_d8, 0, 0},
    {0xD7, rst, 0x10, 0},
    {0xD8, ret_c, 0, 0},
    {0xD9, reti, 0, 0},
    {0xDA, jp_nc_a16, 0, 0},
    {0xDB, NULL, 1, 0},
    {0xDC, call_c_a16, 0, 0},
    {0xDD, NULL, 0, 0},
    {0xDE, sbc_a_d8, 0, 0},
    {0xDF, rst, 0x18, 0},
    {0xE0, ldh_a8_a, 0, 0},
    {0xE1, pop_rr, REG_HL, 0},
    {0xE2, ld_pc_a, 0, 0},
    {0xE3, NULL, 0, 0},
    {0xE4, NULL, 0, 0},
    {0xE5, push_rr, REG_HL, 0},
    {0xE6, and_d8, REG_L, 0},
    {0xE7, rst, 0x20, 0},
    {0xE8, add_sp_r8, 0, 0},
    {0xE9, jp_phl, 0, 0},
    {0xEA, ld_a16_a, 0, 0},
    {0xEB, NULL, 0, 0},
    {0xEC, NULL, 0, 0},
    {0xED, NULL, 0, 0},
    {0xEE, xor_d8, REG_L, 0},
    {0xEF, rst, 0x28, 0},
    {0xF0, ldh_a_a8, 0, 0},
    {0xF1, pop_rr, REG_AF, 0},
    {0xF2, ld_a_pc, 0, 0},
    {0xF3, di, 0, 0},
    {0xF4, NULL, 0, 0},
    {0xF5, push_rr, REG_AF, 0},
    {0xF6, or_d8, REG_L, 0},
    {0xF7, rst, 0x30, 0},
    {0xF8, ld_hl_sp_d8, 0, 0},
    {0xF9, ld_sp_hl, 0, 0},
    {0xFA, ld_a_a16, 0, 0},
    {0xFB, ei, 0, 0},
    {0xFC, NULL, 0, 0},
    {0xFD, NULL, 0, 0},
    {0xFE, cp_d8, REG_L, 0},
    {0xFF, rst, 0x38, 0},
};

static const instructions_t cb_instructions[256] = {
    {0x00, rlc_r, REG_B, 0},
    {0x01, rlc_r, REG_C, 0},
    {0x02, rlc_r, REG_D, 0},
    {0x03, rlc_r, REG_E, 0},
    {0x04, rlc_r, REG_H, 0},
    {0x05, rlc_r, REG_L, 0},
    {0x06, rlc_phl, 0, 0},
    {0x07, rlc_r, REG_A, 0},
    {0x08, rrc_r, REG_B, 0},
    {0x09, rrc_r, REG_C, 0},
    {0x0A, rrc_r, REG_D, 0},
    {0x0B, rrc_r, REG_E, 0},
    {0x0C, rrc_r, REG_H, 0},
    {0x0D, rrc_r, REG_L, 0},
    {0x0E, rrc_phl, 0, 0},
    {0x0F, rrc_r, REG_A, 0},
    {0x10, rl_r, REG_B, 0},
    {0x11, rl_r, REG_C, 0},
    {0x12, rl_r, REG_D, 0},
    {0x13, rl_r, REG_E, 0},
    {0x14, rl_r, REG_H, 0},
    {0x15, rl_r, REG_L, 0},
    {0x16, rl_phl, 0, 0},
    {0x17, rl_r, REG_A, 0},
    {0x18, rr_r, REG_B, 0},
    {0x19, rr_r, REG_C, 0},
    {0x1A, rr_r, REG_D, 0},
    {0x1B, rr_r, REG_E, 0},
    {0x1C, rr_r, REG_H, 0},
    {0x1D, rr_r, REG_L, 0},
    {0x1E, rr_phl, 0, 0},
    {0x1F, rr_r, REG_A, 0},
    {0x20, sla_r, REG_B, 0},
    {0x21, sla_r, REG_C, 0},
    {0x22, sla_r, REG_D, 0},
    {0x23, sla_r, REG_E, 0},
    {0x24, sla_r, REG_H, 0},
    {0x25, sla_r, REG_L, 0},
    {0x26, sla_phl, 0, 0},
    {0x27, sla_r, REG_A, 0},
    {0x28, sra_r, REG_B, 0},
    {0x29, sra_r, REG_C, 0},
    {0x2A, sra_r, REG_D, 0},
    {0x2B, sra_r, REG_E, 0},
    {0x2C, sra_r, REG_H, 0},
    {0x2D, sra_r, REG_L, 0},
    {0x2E, sra_phl, 0, 0},
    {0x2F, sra_r, REG_A, 0},
    {0x30, swap_r, REG_B, 0},
    {0x31, swap_r, REG_C, 0},
    {0x32, swap_r, REG_D, 0},
    {0x33, swap_r, REG_E, 0},
    {0x34, swap_r, REG_H, 0},
    {0x35, swap_r, REG_L, 0},
    {0x36, swap_phl, 0, 0},
    {0x37, swap_r, REG_A, 0},
    {0x38, srl_r, REG_B, 0},
    {0x39, srl_r, REG_C, 0},
    {0x3A, srl_r, REG_D, 0},
    {0x3B, srl_r, REG_E, 0},
    {0x3C, srl_r, REG_H, 0},
    {0x3D, srl_r, REG_L, 0},
    {0x3E, srl_phl, 0, 0},
    {0x3F, srl_r, REG_A, 0},
    {0x40, bit_r_n, REG_B, 0},
    {0x41, bit_r_n, REG_C, 0},
    {0x42, bit_r_n, REG_D, 0},
    {0x43, bit_r_n, REG_E, 0},
    {0x44, bit_r_n, REG_H, 0},
    {0x45, bit_r_n, REG_L, 0},
    {0x46, bit_phl_n, 0, 0},
    {0x47, bit_r_n, REG_A, 0},
    {0x48, bit_r_n, REG_B, 1},
    {0x49, bit_r_n, REG_C, 1},
    {0x4A, bit_r_n, REG_D, 1},
    {0x4B, bit_r_n, REG_E, 1},
    {0x4C, bit_r_n, REG_H, 1},
    {0x4D, bit_r_n, REG_L, 1},
    {0x4E, bit_phl_n, 0, 1},
    {0x4F, bit_r_n, REG_A, 1},
    {0x50, bit_r_n, REG_B, 2},
    {0x51, bit_r_n, REG_C, 2},
    {0x52, bit_r_n, REG_D, 2},
    {0x53, bit_r_n, REG_E, 2},
    {0x54, bit_r_n, REG_H, 2},
    {0x55, bit_r_n, REG_L, 2},
    {0x56, bit_phl_n, 0,   2},
    {0x57, bit_r_n, REG_A, 2},
    {0x58, bit_r_n, REG_B, 3},
    {0x59, bit_r_n, REG_C, 3},
    {0x5A, bit_r_n, REG_D, 3},
    {0x5B, bit_r_n, REG_E, 3},
    {0x5C, bit_r_n, REG_H, 3},
    {0x5D, bit_r_n, REG_L, 3},
    {0x5E, bit_phl_n, 0,   3},
    {0x5F, bit_r_n, REG_A, 3},
    {0x60, bit_r_n, REG_B, 4},
    {0x61, bit_r_n, REG_C, 4},
    {0x62, bit_r_n, REG_D, 4},
    {0x63, bit_r_n, REG_E, 4},
    {0x64, bit_r_n, REG_H, 4},
    {0x65, bit_r_n, REG_L, 4},
    {0x66, bit_phl_n, 0,   4},
    {0x67, bit_r_n, REG_A, 4},
    {0x68, bit_r_n, REG_B, 5},
    {0x69, bit_r_n, REG_C, 5},
    {0x6A, bit_r_n, REG_D, 5},
    {0x6B, bit_r_n, REG_E, 5},
    {0x6C, bit_r_n, REG_H, 5},
    {0x6D, bit_r_n, REG_L, 5},
    {0x6E, bit_phl_n, 0,   5},
    {0x6F, bit_r_n, REG_A, 5},
    {0x70, bit_r_n, REG_B, 6},
    {0x71, bit_r_n, REG_C, 6},
    {0x72, bit_r_n, REG_D, 6},
    {0x73, bit_r_n, REG_E, 6},
    {0x74, bit_r_n, REG_H, 6},
    {0x75, bit_r_n, REG_L, 6},
    {0x76, bit_phl_n, 0,   6},
    {0x77, bit_r_n, REG_A, 6},
    {0x78, bit_r_n, REG_B, 7},
    {0x79, bit_r_n, REG_C, 7},
    {0x7A, bit_r_n, REG_D, 7},
    {0x7B, bit_r_n, REG_E, 7},
    {0x7C, bit_r_n, REG_H, 7},
    {0x7D, bit_r_n, REG_L, 7},
    {0x7E, bit_phl_n, 0,   7},
    {0x7F, bit_r_n, REG_A, 7},
    {0x80, res_r_n, REG_B, 0},
    {0x81, res_r_n, REG_C, 0},
    {0x82, res_r_n, REG_D, 0},
    {0x83, res_r_n, REG_E, 0},
    {0x84, res_r_n, REG_H, 0},
    {0x85, res_r_n, REG_L, 0},
    {0x86, res_phl_n, 0,   0},
    {0x87, res_r_n, REG_A, 0},
    {0x88, res_r_n, REG_B, 1},
    {0x89, res_r_n, REG_C, 1},
    {0x8A, res_r_n, REG_D, 1},
    {0x8B, res_r_n, REG_E, 1},
    {0x8C, res_r_n, REG_H, 1},
    {0x8D, res_r_n, REG_L, 1},
    {0x8E, res_phl_n, 0,   1},
    {0x8F, res_r_n, REG_A, 1},
    {0x90, res_r_n, REG_B, 2},
    {0x91, res_r_n, REG_C, 2},
    {0x92, res_r_n, REG_D, 2},
    {0x93, res_r_n, REG_E, 2},
    {0x94, res_r_n, REG_H, 2},
    {0x95, res_r_n, REG_L, 2},
    {0x96, res_phl_n, 0,   2},
    {0x97, res_r_n, REG_A, 2},
    {0x98, res_r_n, REG_B, 3},
    {0x99, res_r_n, REG_C, 3},
    {0x9A, res_r_n, REG_D, 3},
    {0x9B, res_r_n, REG_E, 3},
    {0x9C, res_r_n, REG_H, 3},
    {0x9D, res_r_n, REG_L, 3},
    {0x9E, res_phl_n, 0,   3},
    {0x9F, res_r_n, REG_A, 3},
    {0xA0, res_r_n, REG_B, 4},
    {0xA1, res_r_n, REG_C, 4},
    {0xA2, res_r_n, REG_D, 4},
    {0xA3, res_r_n, REG_E, 4},
    {0xA4, res_r_n, REG_H, 4},
    {0xA5, res_r_n, REG_L, 4},
    {0xA6, res_phl_n, 0,   4},
    {0xA7, res_r_n, REG_A, 4},
    {0xA8, res_r_n, REG_B, 5},
    {0xA9, res_r_n, REG_C, 5},
    {0xAA, res_r_n, REG_D, 5},
    {0xAB, res_r_n, REG_E, 5},
    {0xAC, res_r_n, REG_H, 5},
    {0xAD, res_r_n, REG_L, 5},
    {0xAE, res_phl_n, 0,   5},
    {0xAF, res_r_n, REG_A, 5},
    {0xB0, res_r_n, REG_B, 6},
    {0xB1, res_r_n, REG_C, 6},
    {0xB2, res_r_n, REG_D, 6},
    {0xB3, res_r_n, REG_E, 6},
    {0xB4, res_r_n, REG_H, 6},
    {0xB5, res_r_n, REG_L, 6},
    {0xB6, res_phl_n, 0,   6},
    {0xB7, res_r_n, REG_A, 6},
    {0xB8, res_r_n, REG_B, 7},
    {0xB9, res_r_n, REG_C, 7},
    {0xBA, res_r_n, REG_D, 7},
    {0xBB, res_r_n, REG_E, 7},
    {0xBC, res_r_n, REG_H, 7},
    {0xBD, res_r_n, REG_L, 7},
    {0xBE, res_phl_n, 0,   7},
    {0xBF, res_r_n, REG_A, 7},
    {0xC0, set_r_n, REG_B, 0},
    {0xC1, set_r_n, REG_C, 0},
    {0xC2, set_r_n, REG_D, 0},
    {0xC3, set_r_n, REG_E, 0},
    {0xC4, set_r_n, REG_H, 0},
    {0xC5, set_r_n, REG_L, 0},
    {0xC6, set_phl_n, 0,   0},
    {0xC7, set_r_n, REG_A, 0},
    {0xC8, set_r_n, REG_B, 1},
    {0xC9, set_r_n, REG_C, 1},
    {0xCA, set_r_n, REG_D, 1},
    {0xCB, set_r_n, REG_E, 1},
    {0xCC, set_r_n, REG_H, 1},
    {0xCD, set_r_n, REG_L, 1},
    {0xCE, set_phl_n, 0,   1},
    {0xCF, set_r_n, REG_A, 1},
    {0xD0, set_r_n, REG_B, 2},
    {0xD1, set_r_n, REG_C, 2},
    {0xD2, set_r_n, REG_D, 2},
    {0xD3, set_r_n, REG_E, 2},
    {0xD4, set_r_n, REG_H, 2},
    {0xD5, set_r_n, REG_L, 2},
    {0xD6, set_phl_n, 0,   2},
    {0xD7, set_r_n, REG_A, 2},
    {0xD8, set_r_n, REG_B, 3},
    {0xD9, set_r_n, REG_C, 3},
    {0xDA, set_r_n, REG_D, 3},
    {0xDB, set_r_n, REG_E, 3},
    {0xDC, set_r_n, REG_H, 3},
    {0xDD, set_r_n, REG_L, 3},
    {0xDE, set_phl_n, 0,   3},
    {0xDF, set_r_n, REG_A, 3},
    {0xE0, set_r_n, REG_B, 4},
    {0xE1, set_r_n, REG_C, 4},
    {0xE2, set_r_n, REG_D, 4},
    {0xE3, set_r_n, REG_E, 4},
    {0xE4, set_r_n, REG_H, 4},
    {0xE5, set_r_n, REG_L, 4},
    {0xE6, set_phl_n, 0,   4},
    {0xE7, set_r_n, REG_A, 4},
    {0xE8, set_r_n, REG_B, 5},
    {0xE9, set_r_n, REG_C, 5},
    {0xEA, set_r_n, REG_D, 5},
    {0xEB, set_r_n, REG_E, 5},
    {0xEC, set_r_n, REG_H, 5},
    {0xED, set_r_n, REG_L, 5},
    {0xEE, set_phl_n, 0,   5},
    {0xEF, set_r_n, REG_A, 5},
    {0xF0, set_r_n, REG_B, 6},
    {0xF1, set_r_n, REG_C, 6},
    {0xF2, set_r_n, REG_D, 6},
    {0xF3, set_r_n, REG_E, 6},
    {0xF4, set_r_n, REG_H, 6},
    {0xF5, set_r_n, REG_L, 6},
    {0xF6, set_phl_n, 0,   6},
    {0xF7, set_r_n, REG_A, 6},
    {0xF8, set_r_n, REG_B, 7},
    {0xF9, set_r_n, REG_C, 7},
    {0xFA, set_r_n, REG_D, 7},
    {0xFB, set_r_n, REG_E, 7},
    {0xFC, set_r_n, REG_H, 7},
    {0xFD, set_r_n, REG_L, 7},
    {0xFE, set_phl_n, 0,   7},
    {0xFF, set_r_n, REG_A, 7},
};


#endif /* !INSTRUCTIONS_H_ */
