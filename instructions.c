/*
** EPITECH PROJECT, 2025
** gbv2
** File description:
** instructions
*/


#include "instructions.h"

uint8_t *get_reg(cpu_t *cpu, size_t offset) {
    return (uint8_t*)cpu + offset;
}
uint16_t *get_reg_16(cpu_t *cpu, size_t offset) {
    return (uint16_t*)((uint8_t*)cpu + offset);
}

void set_stack_pointer(cpu_t *cpu, uint16_t addr)
{
    cpu->SP = addr;
}

void push_stack(cpu_t *cpu, bus_t *bus, uint16_t value)
{
    //printf("pushing %04X\n", value);
    cpu->SP-=2;
    bus_write_16(bus, cpu->SP, value);
}

uint16_t pop_stack(cpu_t *cpu, bus_t *bus)
{
    uint16_t val = bus_read_16(bus, cpu->SP);
    //printf("popping %04X\n", val);
    cpu->SP += 2;
    return val;
}


void execute(cpu_t *cpu, bus_t *bus) {

    //if (cpu->PC >= 0x8000) exit(0);
    //printf("pc: %04X  ", cpu->PC);
    //printf("%04X  ", cpu->PC);
    gbl_test = cpu->PC;
    uint8_t code = bus_read(bus, cpu->PC++);
    //printf("0x%02X hl:%04X de:%04X a:%02X\n", code, cpu->HL, cpu->DE, cpu->A);
   // if (cpu->PC == 0x6523) exit(0);
    //if (cpu->PC == 0x33) {
    //    printf("hl: %04X\n", cpu->HL);
    //    exit(0);
    //}
    //printf("0x%02X %02X %02X %d b:%02X c:%02X z:%02X HL:%04X\n", code, bus_read(bus, IF_ADDR), bus_read(bus, IE_ADDR), cpu->IME, cpu->B, cpu->C,cpu->F, cpu->HL);
    //printf("0x%02X\n", code);
    
    //if (code == 0xD9)  {
    //    printf("IME: %d ie%02X if%02X\n", cpu->IME, bus_read(bus, IE_ADDR), bus_read(bus, IF_ADDR));
    //    exit(0);
    //}
    if (cpu->debug) {
        //if (code == 0xD9) printf("d999999999999999999\n");
        //getc(stdin);
    }

    uint8_t cycles = 0;
    if (!cpu->next_cb)
        cycles += instructions[code].fn(cpu, bus, instructions[code].r1, instructions[code].r2);
    else {
        cycles += cb_instructions[code].fn(cpu, bus, cb_instructions[code].r1, cb_instructions[code].r2);
        cpu->next_cb = false;
    }
    cpu->DIV_cycles += cycles;
    cpu->LY_cycles += cycles;
    cpu->LCD_cycles += cycles;
    cpu->executed ++;

    if (cpu->pending_ime && code != 0xFB) {
        cpu->pending_ime = false;
        cpu->IME = true;
    }

    
}

uint8_t nop(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    return 4;
}

uint8_t stop(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->stopped = true;
    return 4;
}

uint8_t halt(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->halted = false;
    return 0;
}



uint8_t ld_r_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    uint8_t *reg = get_reg(cpu, r1);
    *reg = bus_read(bus, cpu->PC++);
    return 8;
}
uint8_t ld_r_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    uint8_t *reg = get_reg(cpu, r1);
    uint8_t *reg2 = get_reg(cpu, r2);
    *reg = *reg2;
    return 4;
}
uint8_t ld_rr_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    uint16_t *reg = get_reg_16(cpu, r1);
    *reg = bus_read_16(bus, cpu->PC);
    cpu->PC += 2;
    return 12;
}
uint8_t ld_prr_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    uint16_t *reg = get_reg_16(cpu, r1);
    uint8_t *reg2 = get_reg(cpu, r2);

    bus_write(bus, *reg, *reg2);
    return 8;
}
uint8_t ld_phl_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    uint8_t val = bus_read(bus, cpu->PC++);
    bus_write(bus, cpu->HL, val);
    return 12;
}
uint8_t ld_r_prr(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    uint8_t *reg = get_reg(cpu, r1);
    uint16_t *reg2 = get_reg_16(cpu, r2);
    *reg = bus_read(bus, *reg2);
    return 8;
}
uint8_t ld_a_hli(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)  {
    cpu->A = bus_read(bus, cpu->HL);
    cpu->HL++;
    return 8;
}
uint8_t ld_hli_a(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    bus_write(bus, cpu->HL, cpu->A);
    cpu->HL++;
    return 8;
}
uint8_t ld_a_hld(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)  {
    cpu->A = bus_read(bus, cpu->HL);
    cpu->HL--;
    return 8;
}
uint8_t ld_hld_a(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    bus_write(bus, cpu->HL, cpu->A);
    cpu->HL--;
    return 8;
}
uint8_t ld_a16_sp(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    uint16_t addr = bus_read_16(bus, cpu->PC);
    cpu->PC += 2;

    bus_write_16(bus, addr, cpu->SP);
    return 20;
}
uint8_t ld_a16_a(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    uint16_t addr = bus_read_16(bus, cpu->PC);
    cpu->PC += 2;
    bus_write(bus, addr, cpu->A);
    return 16;
}
uint8_t ld_a_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    uint16_t addr = bus_read_16(bus, cpu->PC);
    cpu->PC += 2;
    cpu->A = bus_read(bus, addr);
    return 16;
}
uint8_t ld_sp_hl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    cpu->SP = cpu->HL;
    return 8;
}
uint8_t ld_hl_sp_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    int8_t val = (int8_t)bus_read(bus, cpu->PC++);
    cpu->HL = cpu->SP + val;
    RESET_FLAG();
    if (((cpu->SP & 0xF) + (val & 0xF)) > 0xF) SET_FLAG(FLAG_H);
    if (((cpu->SP & 0xFF) + (val & 0xFF)) > 0xFF) SET_FLAG(FLAG_C);
    return 12;

}
uint8_t ld_pc_a(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    bus_write(bus, 0xFF00 + cpu->C, cpu->A);
    return 8;
}
uint8_t ld_a_pc(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    cpu->A = bus_read(bus, 0xFF00 + cpu->C);
    return 8;
}
uint8_t ldh_a_a8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    uint8_t val = bus_read(bus, cpu->PC++);
    cpu->A = bus_read(bus, 0xFF00 + val);
    return 12;
}
uint8_t ldh_a8_a(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2) {
    uint8_t val = bus_read(bus, cpu->PC++);
    bus_write(bus, 0xFF00 + val, cpu->A);
    return 8;
}

uint8_t push_rr(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t *reg = get_reg_16(cpu, r1);
    push_stack(cpu, bus, *reg);
    return 16;
}

uint8_t pop_rr(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t val = pop_stack(cpu, bus);
    *get_reg_16(cpu, r1) = val;
    return 12;
}

uint8_t inc_rr(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t *reg = get_reg_16(cpu, r1);
    (*reg)++;
    return 8;
}

uint8_t dec_rr(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t *reg = get_reg_16(cpu, r1);
    (*reg)--;
    return 8;
}

uint8_t inc_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t *reg = get_reg(cpu, r1);
    (*reg)++;
    CLEAR_FLAG(FLAG_N);
    if (*reg == 0) SET_FLAG(FLAG_Z);
    else CLEAR_FLAG(FLAG_Z);
    if (((*reg) - 1 & 0xF) + 1 > 0xF) SET_FLAG(FLAG_H);
    return 4;
}

uint8_t dec_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t *reg = get_reg(cpu, r1);
    (*reg)--;
    SET_FLAG(FLAG_N);
    if (*reg == 0) SET_FLAG(FLAG_Z);
    else CLEAR_FLAG(FLAG_Z);
    if (((*reg) + 1 & 0xF) == 0) SET_FLAG(FLAG_H);
    return 4;
}

uint8_t inc_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t val = bus_read(bus, cpu->HL);
    bus_write(bus, cpu->HL, val + 1);
    if (val + 1 == 0) SET_FLAG(FLAG_Z);
    if ((val & 0xF) + 1 > 0xF) SET_FLAG( FLAG_H);
    return 12;
}

uint8_t dec_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t val = bus_read(bus, cpu->HL);
    bus_write(bus, cpu->HL, val - 1);
    SET_FLAG( FLAG_N);
    if (val - 1 == 0) SET_FLAG(FLAG_Z);
    if ((val & 0xF) == 0) SET_FLAG( FLAG_H);
    return 12;
    
}

uint8_t add_a_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t *reg = get_reg(cpu, r1);
    uint8_t vala = cpu->A;
    uint16_t rslt = vala + *reg; 

    RESET_FLAG();
    if ((cpu->A & 0xF) + (*reg & 0xF) > 0xF) SET_FLAG( FLAG_H);
    if (rslt > 0xFF) SET_FLAG( FLAG_C);
    cpu->A += *reg;
    if (cpu->A == 0) SET_FLAG(FLAG_Z);
    return 4;

}

uint8_t add_a_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    
    uint8_t valphl = bus_read(bus, cpu->HL);
    uint16_t rslt = valphl + cpu->A;

    
    RESET_FLAG();

    if ((cpu->A & 0xF) + (valphl & 0xF) > 0xF) SET_FLAG( FLAG_H);
    if (rslt > 0xFF) SET_FLAG( FLAG_C);
    cpu->A += valphl;
    if (cpu->A == 0) SET_FLAG(FLAG_Z);
    return 8;

}

uint8_t add_a_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t vald8 = bus_read(bus, cpu->PC++);
    uint16_t rslt = vald8 + cpu->A;

    
    RESET_FLAG();

    if ((cpu->A & 0xF) + (vald8 & 0xF) > 0xF) SET_FLAG( FLAG_H);
    if (rslt > 0xFF) SET_FLAG( FLAG_C);
    cpu->A += vald8;
    if (cpu->A == 0) SET_FLAG(FLAG_Z);
    return 8;
}

uint8_t adc_a_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t *reg = get_reg(cpu, r1);
    uint8_t vala = cpu->A;

    uint16_t rslt = vala + *reg; 
    rslt += (cpu->F & FLAG_C) ? 1: 0;

    
    RESET_FLAG();
    if ((cpu->A & 0xF) + (*reg & 0xF) > 0xF) SET_FLAG( FLAG_H);
    if (rslt > 0xFF) SET_FLAG( FLAG_C);
    cpu->A = rslt;
    if (cpu->A == 0) SET_FLAG(FLAG_Z);
    return 4;

}

uint8_t adc_a_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    
    uint8_t valphl = bus_read(bus, cpu->HL);
    uint16_t rslt = valphl + cpu->A;
    rslt += (cpu->F & FLAG_C) ? 1: 0;

    
    RESET_FLAG();
    if ((cpu->A & 0xF) + (valphl & 0xF) > 0xF) SET_FLAG( FLAG_H);
    if (rslt > 0xFF) SET_FLAG( FLAG_C);
    cpu->A = rslt;
    if (cpu->A == 0) SET_FLAG(FLAG_Z);
    return 8;

}//

uint8_t adc_a_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t valphl = bus_read(bus, cpu->PC++);
    uint16_t rslt = valphl + cpu->A;
    rslt += (cpu->F & FLAG_C) ? 1: 0;

    
    RESET_FLAG();
    if ((cpu->A & 0xF) + (valphl & 0xF) > 0xF) SET_FLAG( FLAG_H);
    if (rslt > 0xFF) SET_FLAG( FLAG_C);
    cpu->A = rslt;
    if (cpu->A == 0) SET_FLAG(FLAG_Z);
    return 8;
}

uint8_t add_sp_r8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    int8_t valphl = (int8_t)bus_read(bus, cpu->PC++);
    uint32_t rslt = valphl + cpu->SP;
    rslt += (cpu->F & FLAG_C) ? 1: 0;

    
    CLEAR_FLAG(FLAG_N);
    if (rslt > 0xFFFF) SET_FLAG( FLAG_C);
    else CLEAR_FLAG(FLAG_C);
    if (( (cpu->SP & 0x0FFF) + (valphl & 0x0FFF) ) > 0x0FFF) SET_FLAG( FLAG_H);
    else CLEAR_FLAG(FLAG_H);
    cpu->SP += valphl;
    return 16;
}

uint8_t sub_a_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t *reg = get_reg(cpu, r1);
    uint8_t vala = cpu->A;

    uint16_t rslt = vala - *reg; 

    
    RESET_FLAG();
    if ((cpu->A & 0xF) < (*reg & 0xF)) SET_FLAG( FLAG_H);
    if (cpu->A < *reg) SET_FLAG( FLAG_C);
    cpu->A = rslt;
    if (cpu->A == 0) SET_FLAG(FLAG_Z);
    SET_FLAG( FLAG_N);
    return 4;

}

uint8_t sub_a_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    
    uint8_t valphl = bus_read(bus, cpu->HL);
    uint16_t rslt = cpu->A - valphl;

    
    RESET_FLAG();

    if ((cpu->A & 0xF) < (valphl & 0xF)) SET_FLAG( FLAG_H);
    if (cpu->A < valphl) SET_FLAG( FLAG_C);
    cpu->A = rslt;
    if (cpu->A == 0) SET_FLAG(FLAG_Z);
    SET_FLAG( FLAG_N);
    return 8;

}

uint8_t sub_a_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t vald8 = bus_read(bus, cpu->PC++);
    uint16_t rslt = cpu->A - vald8;

    
    RESET_FLAG();

    if ((cpu->A & 0xF) < (vald8 & 0xF)) SET_FLAG( FLAG_H);
    if (cpu->A < vald8) SET_FLAG( FLAG_C);
    cpu->A = rslt;
    if (cpu->A == 0) SET_FLAG(FLAG_Z);
    SET_FLAG( FLAG_N);
    return 8;
}

uint8_t sbc_a_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t *reg = get_reg(cpu, r1);
    uint8_t vala = cpu->A;

    uint16_t rslt = vala - *reg; 
    rslt -= (cpu->F & FLAG_C) ? 1: 0;

    
    RESET_FLAG();
    if ((cpu->A & 0xF) < (*reg & 0xF)) SET_FLAG( FLAG_H);
    if (cpu->A < *reg) SET_FLAG( FLAG_C);
    cpu->A = rslt;
    if (cpu->A == 0) SET_FLAG(FLAG_Z);
    SET_FLAG( FLAG_N);
    return 4;

}

uint8_t sbc_a_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    
    uint8_t valphl = bus_read(bus, cpu->HL);
    uint16_t rslt = cpu->A - valphl;
    rslt -= (cpu->F & FLAG_C) ? 1: 0;

    
    RESET_FLAG();
    if ((cpu->A & 0xF) < (valphl & 0xF)) SET_FLAG( FLAG_H);
    if (cpu->A < valphl) SET_FLAG( FLAG_C);
    cpu->A = rslt;
    if (cpu->A == 0) SET_FLAG(FLAG_Z);
    SET_FLAG( FLAG_N);
    return 8;

}

uint8_t sbc_a_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t valphl = bus_read(bus, cpu->PC++);
    uint16_t rslt = cpu->A - valphl;
    rslt -= (cpu->F & FLAG_C) ? 1: 0;

    
    RESET_FLAG();
    if ((cpu->A & 0xF) < (valphl & 0xF)) SET_FLAG( FLAG_H);
    if (cpu->A < valphl) SET_FLAG( FLAG_C);
    cpu->A = rslt;
    if (cpu->A == 0) SET_FLAG(FLAG_Z);
    SET_FLAG( FLAG_N);
    return 8;
}

uint8_t add_hl_rr(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t val = *get_reg_16(cpu, r1);
    uint32_t rslt = val + cpu->HL;
    CLEAR_FLAG(FLAG_N);
    if (rslt > 0xFFFF) SET_FLAG( FLAG_C);
    else CLEAR_FLAG(FLAG_C);
    if (( (cpu->HL & 0x0FFF) + (val & 0x0FFF) ) > 0x0FFF) SET_FLAG( FLAG_H);
    else CLEAR_FLAG(FLAG_H);
    cpu->HL += val;

    return 8;
}

uint8_t scf(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    SET_FLAG( FLAG_C);
    CLEAR_FLAG(FLAG_H);
    CLEAR_FLAG(FLAG_N);
    return 4;
}

uint8_t daa(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    if (cpu->F & FLAG_N) {
        if ((cpu->F & FLAG_C)) cpu->A -= 0x06;
        if ((cpu->F & FLAG_H)) cpu->A -= 0x06;
    } else {
        if ((cpu->F & FLAG_C) || cpu->A > 0x99) {
            cpu->A += 0x60;
            SET_FLAG( FLAG_C);
        }
        if ((cpu->F & FLAG_H) || (cpu->A & 0x0F) > 9)
            cpu->A += 0x06;
    }

    if (cpu->A == 0)
        SET_FLAG(FLAG_Z);
    else
        CLEAR_FLAG(FLAG_Z);
    CLEAR_FLAG(FLAG_H);
    return 4;
}

uint8_t rla(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t b7 = GET_BIT(cpu->A, 7);
    cpu->A <<= 1;
    cpu->A += (cpu->F & FLAG_C) ? 1 : 0;
    RESET_FLAG();
    if (b7) SET_FLAG( FLAG_C);
    return 4;
}

uint8_t rlca(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t b7 = GET_BIT(cpu->A, 7);
    cpu->A <<= 1;
    cpu->A += b7;
    RESET_FLAG();
    if (b7) SET_FLAG( FLAG_C);
    return 4;
}

uint8_t rra(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t b0 = GET_BIT(cpu->A, 0);
    cpu->A >>= 1;
    cpu->A += (cpu->F & FLAG_C) ? 0x80 : 0;
    RESET_FLAG();
    if (b0) SET_FLAG( FLAG_C);
    return 4;
}

uint8_t rrca(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t b0 = GET_BIT(cpu->A, 0);
    cpu->A >>= 1;
    cpu->A += b0 ? 0x80 : 0;
    RESET_FLAG();
    if (b0) SET_FLAG( FLAG_C);
    return 4;
}

uint8_t ccf(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    if (cpu->F & FLAG_C) CLEAR_FLAG(FLAG_C);
    else                 SET_FLAG(  FLAG_C);
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    return 4;
}

uint8_t cpl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->A = ~cpu->A;
    SET_FLAG(  FLAG_N);
    SET_FLAG(  FLAG_H);
    return 4;
}

uint8_t and_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->A &= *get_reg(cpu, r1);
    RESET_FLAG();
    SET_FLAG( FLAG_H);
    if (!cpu->A) SET_FLAG(FLAG_Z);
}

uint8_t and_hl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->A &= bus_read(bus, cpu->HL);
    RESET_FLAG();
    SET_FLAG( FLAG_H);
    if (!cpu->A) SET_FLAG(FLAG_Z);
}

uint8_t and_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->A &= bus_read(bus, cpu->PC++);
    RESET_FLAG();
    SET_FLAG( FLAG_H);
    if (!cpu->A) SET_FLAG(FLAG_Z);
}

uint8_t or_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->A |= *get_reg(cpu, r1);
    RESET_FLAG();
    if (!cpu->A) SET_FLAG(FLAG_Z);
}

uint8_t or_hl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->A |= bus_read(bus, cpu->HL);
    RESET_FLAG();
    if (!cpu->A) SET_FLAG(FLAG_Z);
}

uint8_t or_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->A |= bus_read(bus, cpu->PC++);
    RESET_FLAG();
    if (!cpu->A) SET_FLAG(FLAG_Z);
}

uint8_t xor_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->A ^= *get_reg(cpu, r1);
    RESET_FLAG();
    if (!cpu->A) SET_FLAG(FLAG_Z);
}

uint8_t xor_hl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->A ^= bus_read(bus, cpu->HL);
    RESET_FLAG();
    if (!cpu->A) SET_FLAG(FLAG_Z);
}

uint8_t xor_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->A ^= bus_read(bus, cpu->PC++);
    RESET_FLAG();
    if (!cpu->A) SET_FLAG(FLAG_Z);
}


uint8_t cp_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t *reg = get_reg(cpu, r1);
    uint8_t vala = cpu->A;

    uint8_t rslt = vala - *reg; 

    
    RESET_FLAG();
    if ((cpu->A & 0xF) < (*reg & 0xF)) SET_FLAG( FLAG_H);
    if (cpu->A < *reg) SET_FLAG( FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z);
    SET_FLAG( FLAG_N);
}

uint8_t cp_hl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    
    uint8_t valphl = bus_read(bus, cpu->HL);
    uint8_t rslt = cpu->A - valphl;

    
    RESET_FLAG();

    if ((cpu->A & 0xF) < (valphl & 0xF)) SET_FLAG( FLAG_H);
    if (cpu->A < valphl) SET_FLAG( FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z);
    SET_FLAG( FLAG_N);

}

uint8_t cp_d8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t vald8 = bus_read(bus, cpu->PC++);
    uint8_t rslt = cpu->A - vald8;

    
    RESET_FLAG();

    if ((cpu->A & 0xF) < (vald8 & 0xF)) SET_FLAG( FLAG_H);
    if (cpu->A < vald8) SET_FLAG( FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z);
    SET_FLAG( FLAG_N);
}

uint8_t jr_r8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    int8_t off = (int8_t)bus_read(bus, cpu->PC++);
    uint16_t newPC = cpu->PC + off;
    cpu->PC = newPC;
    return 12;
}

uint8_t jr_c_r8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    int8_t off = (int8_t)bus_read(bus, cpu->PC++);

    int16_t newPC = cpu->PC + off;
    if ((cpu->F & FLAG_C)) {
        cpu->PC = newPC;
        return 12;
    }
    return 8;
}

uint8_t jr_nc_r8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    int8_t off = (int8_t)bus_read(bus, cpu->PC++);

    int16_t newPC = cpu->PC + off;
    if ((cpu->F & FLAG_C) == 0) {
        cpu->PC = newPC;
        return 12;
    }
    return 8;
}

uint8_t jr_z_r8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    int8_t off = (int8_t)bus_read(bus, cpu->PC++);

    int16_t newPC = cpu->PC + off;
    if ((cpu->F & FLAG_Z)) {
        cpu->PC = newPC;
        return 12;
    }
    return 8;
}
uint8_t jr_nz_r8(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    int8_t off = (int8_t)bus_read(bus, cpu->PC++);
    int16_t newPC = cpu->PC + off;
    if ((cpu->F & FLAG_Z) == 0) {
        cpu->PC = newPC;
        return 12;
    }
    return 8;
}

uint8_t jp_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t a16 = bus_read_16(bus, cpu->PC); cpu->PC += 2;
    cpu->PC = a16;
    return 16;
}

uint8_t jp_c_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{

    uint16_t a16 = bus_read_16(bus, cpu->PC); cpu->PC += 2;
    
    if (cpu->F & FLAG_C) {
        return 12;
        cpu->PC = a16;
    } else {
        return 16;
    }
}

uint8_t jp_nc_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{

    uint16_t a16 = bus_read_16(bus, cpu->PC); cpu->PC += 2;
    
    if (cpu->F & FLAG_C == 0) {
        return 12;
        cpu->PC = a16;
    } else {
        return 16;
    }
}

uint8_t jp_z_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t a16 = bus_read_16(bus, cpu->PC); cpu->PC += 2;

    if (cpu->F & FLAG_Z) {
        return 12;
        cpu->PC = a16;
    } else {
        return 16;
    }
}

uint8_t jp_nz_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t a16 = bus_read_16(bus, cpu->PC); cpu->PC += 2;
    
    if (cpu->F & FLAG_Z == 0) {
        return 12;
        cpu->PC = a16;
    } else {
        return 16;
    }
}

uint8_t jp_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->PC = cpu->HL;
    return 4;
}

uint8_t call_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t a16 = bus_read_16(bus, cpu->PC); cpu->PC += 2;
    //printf ("<< %04X\n", a16);
    push_stack(cpu, bus, cpu->PC);

    cpu->PC = a16;
    return 24;
}

uint8_t ret(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t old = cpu->PC - 1;
    cpu->PC = pop_stack(cpu, bus);
    if (old == 0x6523) {
        //printf("pcpcpcpc: %04X\n", cpu->PC);
        //exit(0);
    }
    return 16;

}

uint8_t reti(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->PC = pop_stack(cpu, bus);
    cpu->IME = true;  
    //printf("RETI to %04X   inst:0x%02X  e:%lld\n", cpu->PC, bus_read(bus, cpu->PC), cpu->executed);
    cpu->debug = true;
    return 16;
}

uint8_t call_z_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t a16 = bus_read_16(bus, cpu->PC); cpu->PC += 2;
    
    if ((cpu->F & FLAG_Z)) {
        push_stack(cpu, bus, cpu->PC);
        cpu->PC = a16;
        return 24;
    } else
        return 12;
}

uint8_t call_nz_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t a16 = bus_read_16(bus, cpu->PC); cpu->PC += 2;
    
    if (!(cpu->F & FLAG_Z)) {
        push_stack(cpu, bus, cpu->PC);
        cpu->PC = a16;
        return 24;
    } else
        return 12;
}

uint8_t call_c_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t a16 = bus_read_16(bus, cpu->PC); cpu->PC += 2;
    
    if ((cpu->F & FLAG_Z)) {
        push_stack(cpu, bus, cpu->PC);
        cpu->PC = a16;
        return 24;
    } else
        return 12;
}

uint8_t call_nc_a16(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t a16 = bus_read_16(bus, cpu->PC); cpu->PC += 2;
    
    if (!(cpu->F & FLAG_C)) {
        push_stack(cpu, bus, cpu->PC);
        cpu->PC = a16;
        return 24;
    } else
        return 12;
}

uint8_t ret_z(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    if ((cpu->F & FLAG_Z)) {
        cpu->PC = pop_stack(cpu, bus);

        return 20;
    } else
        return 8;
}

uint8_t ret_nz(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    if (!(cpu->F & FLAG_Z)) {
        cpu->PC = pop_stack(cpu, bus);
        return 20;
    } else
        return 8;
}

uint8_t ret_c(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{

    if ((cpu->F & FLAG_Z)) {
        cpu->PC = pop_stack(cpu, bus);
        return 20;
    } else
        return 8;
}

uint8_t ret_nc(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    if (!(cpu->F & FLAG_Z)) {
        cpu->PC = pop_stack(cpu, bus);
        return 20;
    } else
        return 8;
}

uint8_t di(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->IME = 0;
    cpu->pending_ime = 0;
    return 4;
}
uint8_t rst(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    push_stack(cpu, bus, cpu->PC);
    cpu->PC = r1;
    return 16;
}


uint8_t ei(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->pending_ime = 1;
    return 4;
}















uint8_t prefix_cb(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    cpu->next_cb = true;
    return 4;
}


uint8_t rlc_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t regval = *get_reg(cpu, r1);
    uint8_t cflag = regval >> 7;
    uint8_t rslt = (regval << 1) + cflag;

    
    RESET_FLAG();
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    if (cflag == 1) SET_FLAG(FLAG_C); else CLEAR_FLAG(FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z);

    *get_reg(cpu, r1) = rslt;
    return 8;
}

uint8_t rlc_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t hlval = bus_read(bus, cpu->HL);
    uint8_t cflag = hlval >> 7;
    uint8_t rslt = (hlval << 1) + cflag;

    RESET_FLAG();
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    if (cflag == 1) SET_FLAG(FLAG_C); else CLEAR_FLAG(FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z);

    bus_write(bus, cpu->HL, rslt);
    return 16;
}

uint8_t rrc_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t regval = *get_reg(cpu, r1);
    uint8_t cflag = GET_BIT(regval, 0);
    uint8_t rslt = (regval >> 1) + (cflag << 7);

    
    RESET_FLAG();
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    if (cflag == 1) SET_FLAG(FLAG_C); else CLEAR_FLAG(FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z);

    *get_reg(cpu, r1) = rslt;
    return 8;

}

uint8_t rrc_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t hlval = bus_read(bus, cpu->HL);
    uint8_t cflag = GET_BIT(hlval, 0);
    uint8_t rslt = (hlval >> 1) + (cflag << 7);

    RESET_FLAG();
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    if (cflag == 1) SET_FLAG(FLAG_C); else CLEAR_FLAG(FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z);

    bus_write(bus, cpu->HL, rslt);
    return 16;
}

uint8_t rl_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t regval = *get_reg(cpu, r1);
    uint8_t cflag = regval >> 7;
    uint8_t rslt = (regval << 1) + (cpu->F & FLAG_C);

    
    RESET_FLAG();
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    if (cflag == 1) SET_FLAG(FLAG_C); else CLEAR_FLAG(FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z);

    *get_reg(cpu, r1) = rslt;
    return 8;
}

uint8_t rl_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t hlval = bus_read(bus, cpu->HL);
    uint8_t cflag = hlval >> 7;
    uint8_t rslt = (hlval << 1) + (cpu->F & FLAG_C);

    
    RESET_FLAG();
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    if (cflag == 1) SET_FLAG(FLAG_C); else CLEAR_FLAG(FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z);

    bus_write(bus, cpu->HL, rslt);
    return 16;
}

uint8_t rr_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t regval = *get_reg(cpu, r1);
    uint8_t cflag = GET_BIT(regval, 0);
    uint8_t rslt = (regval >> 1) + ((cpu->F & FLAG_C) << 7);

    
    RESET_FLAG();
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    if (cflag == 1) SET_FLAG(FLAG_C); else CLEAR_FLAG(FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z);

    *get_reg(cpu, r1) = rslt;
    return 8;
}

uint8_t rr_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint16_t hlval = bus_read(bus, cpu->HL);
    uint8_t cflag = GET_BIT(hlval, 0);
    uint8_t rslt = (hlval >> 1) + ((cpu->F & FLAG_C) << 7);

    RESET_FLAG();
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    if (cflag == 1) SET_FLAG(FLAG_C); else CLEAR_FLAG(FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z);

    bus_write(bus, cpu->HL, rslt);
    return 16;
}

uint8_t sla_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t regval = *get_reg(cpu, r1);
    uint8_t cflag = GET_BIT(regval, 7);
    uint8_t rslt = regval << 1;

    RESET_FLAG();
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    if (cflag == 1) SET_FLAG(FLAG_C); else CLEAR_FLAG(FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z);

    *get_reg(cpu, r1) = rslt;
    return 8;
}

uint8_t sla_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t hlval = bus_read(bus, cpu->HL);
    uint8_t cflag = GET_BIT(hlval, 7);
    uint8_t rslt = hlval << 1;

    RESET_FLAG();
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    if (cflag == 1) SET_FLAG(FLAG_C); else CLEAR_FLAG(FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z);

    bus_write(bus, cpu->HL, rslt);
    return 16;
}

uint8_t sra_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t regval = *get_reg(cpu, r1);
    uint8_t cflag = GET_BIT(regval, 0);
    uint8_t b7 = GET_BIT(regval, 7);
    uint8_t rslt = (regval >> 1) + (b7 << 7);

    RESET_FLAG();
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    if (cflag == 1) SET_FLAG(FLAG_C); else CLEAR_FLAG(FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z);

    *get_reg(cpu, r1) = rslt;
    return 8;
}

uint8_t sra_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t hlval = bus_read(bus, cpu->HL);
    uint8_t cflag = GET_BIT(hlval, 0);
    uint8_t b7 = GET_BIT(hlval, 7);
    uint8_t rslt = (hlval >> 1) + (b7 << 7);

    RESET_FLAG();
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    if (cflag == 1) SET_FLAG(FLAG_C); else CLEAR_FLAG(FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z);

    *get_reg(cpu, r1) = rslt;
    bus_write(bus, cpu->HL, rslt);
    return 16;
}

uint8_t srl_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t regval = *get_reg(cpu, r1);
    uint8_t cflag = GET_BIT(regval, 0);
    uint8_t rslt = regval >> 1;

    RESET_FLAG();
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    if (cflag == 1) SET_FLAG(FLAG_C); else CLEAR_FLAG(FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z);

    *get_reg(cpu, r1) = rslt;
    return 8;
}

uint8_t srl_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t regval = bus_read(bus, cpu->HL);
    uint8_t cflag = GET_BIT(regval, 0);
    uint8_t rslt = regval >> 1;

    RESET_FLAG();
    CLEAR_FLAG(FLAG_N);
    CLEAR_FLAG(FLAG_H);
    if (cflag == 1) SET_FLAG(FLAG_C); else CLEAR_FLAG(FLAG_C);
    if (rslt == 0) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z);

    bus_write(bus, cpu->HL, rslt);
    return 16;
}

uint8_t swap_r(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t regval = *get_reg(cpu, r1);
    uint8_t hn = (regval >> 4);
    uint8_t ln = (regval << 4);

    RESET_FLAG();
    *get_reg(cpu, r1) = ln + hn;
    if (*get_reg(cpu, r1) == 0) SET_FLAG(FLAG_Z);
    return 8;
}

uint8_t swap_phl(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t hlval = bus_read(bus, cpu->HL);
    uint8_t hn = (hlval >> 4);
    uint8_t ln = (hlval << 4);

    RESET_FLAG();
    bus_write(bus, cpu->HL, ln + hn);
    if (bus_read(bus, cpu->HL) == 0) SET_FLAG(FLAG_Z);
    return 16;
}

uint8_t bit_r_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t bit = GET_BIT(*get_reg(cpu, r1), r2);

    CLEAR_FLAG(FLAG_N);
    SET_FLAG(FLAG_H);
    if (bit) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z); 
    return 8;
}

uint8_t bit_phl_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t bit = GET_BIT(bus_read(bus, cpu->HL), r2);

    CLEAR_FLAG(FLAG_N);
    SET_FLAG(FLAG_H);
    if (bit) SET_FLAG(FLAG_Z); else CLEAR_FLAG(FLAG_Z); 
    return 16;
}

uint8_t res_r_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    *get_reg(cpu, r1) &= ~(1 << r2);
    return 8;
}

uint8_t res_phl_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t hl = bus_read(bus, cpu->HL);
    hl &= ~(1 << r2);
    bus_write(bus, cpu->HL, hl);
    return 16;
}

uint8_t set_r_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    *get_reg(cpu, r1) |= (1 << r2);
    return 8;
}

uint8_t set_phl_n(cpu_t *cpu, bus_t *bus, size_t r1, size_t r2)
{
    uint8_t hl = bus_read(bus, cpu->HL);
    hl |= (1 << r2);
    bus_write(bus, cpu->HL, hl);
    return 16;
}