#include <stdio.h>
#include "pico/stdlib.h"
#include <stdlib.h>
#include "uart_controller/headers/uart_controller.h"

#define FAIL_COUNTER_MAXIMUM 5

int set_drivers(uint8_t, uint8_t);
input_frame *read_uart();
void run()
{
    input_frame *instructions;
    uint8_t error_in_a_row_counter;
    uint8_t error_counter;
    uint8_t frames_counter;
    while (1)
    {
        while ((instructions = read_uart()) == NULL)
            ;
        if (instructions->state == STATE_OK)
        {
            frames_counter++;
            error_in_a_row_counter = 0;
            if (frames_counter == 20)
            {
                if (frames_counter <= error_counter)
                {
                    // todo display
                }
                frames_counter = 0;
                error_counter = 0;
            }
            set_drivers(instructions->motor0, instructions->motor1);
        }

        if (instructions->state == STATE_FAILED)
        {
            error_counter++;
            error_in_a_row_counter++;
            if (error_in_a_row_counter < FAIL_COUNTER_MAXIMUM)
            {
                continue;
            }
            else
            {
                //TODO display an error and handle it;
            }
        }
    }
}