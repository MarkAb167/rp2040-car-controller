#include <stdio.h>
#include "pico/stdlib.h"
#include <stdlib.h>
#include "uart_controller/headers/uart_controller.h"

#define FAIL_COUNTER_MAXIMUM 10

input_frame *read_uart();
void run()
{
    input_frame *instructions;
    uint8_t fail_counter;
    while (1)
    {
        while (instructions == NULL);
        
        if (instructions->state == STATE_FAILED)
        {
            fail_counter++;
            if (fail_counter < FAIL_COUNTER_MAXIMUM)
            {
                continue;
            }
            else
            {
                //TODO
            }
        }
        if (instructions->state == STATE_NO_LOC)
        {
            //TODO
        }
        
        
    }
}