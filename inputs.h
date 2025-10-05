

#ifndef __INPUTS__
    #define __INPUTS__



    #include <stdint.h>
    #include <stdio.h>
    #include <unistd.h>
    #include <stdlib.h>
    #include <stdbool.h>

    #include "cpu.h"
    #include "bus.h"

    #define INPUT_LEFT      0b00000001
    #define INPUT_RIGHT     0b00000010
    #define INPUT_UP        0b00000100
    #define INPUT_DOWN      0b00001000
    
    #define INPUT_A         INPUT_LEFT
    #define INPUT_B         INPUT_RIGHT
    #define INPUT_SELECT    INPUT_UP
    #define INPUT_START     INPUT_DOWN



    typedef struct inputs {
        bool left;
        bool right;
        bool up;
        bool down;

        bool a;
        bool b;

        bool start;
        bool select;

        bool test;
        bool test2;

    } inputs_t;
    


void start_inputs();
void stop_inputs();
void handle_inputs(inputs_t *inupts);



void map_inputs(inputs_t *inputs, cpu_t *cpu, bus_t *bus);
void detect_inputs_interrupt(cpu_t *cpu, bus_t *bus, inputs_t *inputs, inputs_t *inputs_old);


#endif