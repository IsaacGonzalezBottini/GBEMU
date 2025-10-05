#include "inputs.h"



void map_inputs(inputs_t *inputs, cpu_t *cpu, bus_t *bus) {
    uint8_t joyp = bus_read(bus, 0xFF00);
    uint8_t p14 = GET_BIT(joyp, 5); 
    uint8_t p15 = GET_BIT(joyp, 4);


    if (!p14) {
        if (inputs->right) { joyp |= INPUT_RIGHT ; } else joyp &= ~INPUT_RIGHT;
        if (inputs->left) { joyp |= INPUT_LEFT ; } else joyp &= ~INPUT_LEFT;
        if (inputs->up) { joyp |= INPUT_UP ; } else joyp &= ~INPUT_UP;
        if (inputs->down) { joyp |= INPUT_DOWN ; } else joyp &= ~INPUT_DOWN;
    } else if (!p15) {
        if (inputs->a) { joyp |= INPUT_A ; } else joyp &= ~INPUT_A;
        if (inputs->b) { joyp |= INPUT_B ; } else joyp &= ~INPUT_B;
        if (inputs->select) { joyp |= INPUT_SELECT ; } else joyp &= ~INPUT_SELECT;
        if (inputs->start) { joyp |= INPUT_START ; } else joyp &= ~INPUT_START;
    }
    bus_write(bus, 0xFF00, joyp);
}

void detect_inputs_interrupt(cpu_t *cpu, bus_t *bus, inputs_t *inputs, inputs_t *inputs_old)
{
    bool interrupt = false;
    if (inputs_old->a == 0 && inputs->a) interrupt = true;
    if (inputs_old->b == 0 && inputs->b) interrupt = true;
    if (inputs_old->select == 0 && inputs->select) interrupt = true;
    if (inputs_old->start == 0 && inputs->start) interrupt = true;
    if (inputs_old->left == 0 && inputs->left) interrupt = true;
    if (inputs_old->right == 0 && inputs->right) interrupt = true;
    if (inputs_old->up == 0 && inputs->up) interrupt = true;
    if (inputs_old->down == 0 && inputs->down) interrupt = true;



    uint8_t IF = bus_read(bus, 0xFF0F);
    if (interrupt) {
        IF |= 0x10;
        bus_write(bus, 0xFF0F, IF);
    };

}
