#include "pico/stdlib.h"
#include "hardware/uart.h"
#include <stdio.h>
#include <stdlib.h>
#include "headers/uart_controller.h"

uint8_t crc(uint8_t *, size_t);
bool is_readable(uart_inst_t *);

input_frame *read_uart()
{
    if (uart_is_readable(UART_ID))
    {
        char byte;
        input_frame *inframe;
        if ((inframe = (input_frame *)malloc(sizeof(input_frame))) == NULL)
            return inframe;
        while (is_readable(UART_ID) && !((byte = uart_getc(UART_ID)) == HEADER))
            ;
        if (byte == HEADER && (byte = uart_getc(UART_ID) == HEADER))
        {
            if (is_readable(UART_ID))
            {
                uint8_t checksum_list[INPUT_PAYLOAD_SIZE];
                for (size_t i = 0; i < INPUT_PAYLOAD_SIZE; i++)
                {
                    if (is_readable(UART_ID))
                    {
                        checksum_list[i] = uart_getc(UART_ID);
                    }
                    else
                    {
                        inframe->state = STATE_FAILED;
                        return inframe;
                    }
                }

                if (is_readable(UART_ID))
                    if ((byte = uart_getc(UART_ID)) != crc(checksum_list, INPUT_PAYLOAD_SIZE))
                    {
                        inframe->state = STATE_FAILED;
                        return inframe;
                    }
                    else
                    {
                        unsigned char *fieldp = (unsigned char *)inframe;
                        *(fieldp++) = STATE_OK;
                        for (size_t i = 0; i < INPUT_PAYLOAD_SIZE; i++)
                        {
                            *(fieldp++) = checksum_list[i];
                        }
                        return inframe;
                    }
                else
                {
                    inframe->state = STATE_FAILED;
                    return inframe;
                }
            }
            inframe->state = STATE_FAILED;
            return inframe;
        }
        else
        {
            inframe->state = STATE_FAILED;
            return inframe;
        }
    }
    return NULL;
}

bool is_readable(uart_inst_t *id)
{
    if (uart_is_readable(id))
        return 1;
    else
        return uart_is_readable_within_us(id, 350);
}

int write_uart(uint8_t data)
{
    uint8_t outgoing_frame[OUT_FRAME_SIZE];
    uint8_t index = 0;
    outgoing_frame[index++] = HEADER;
    outgoing_frame[index++] = HEADER;
    outgoing_frame[index++] = data;
    outgoing_frame[index] = crc(outgoing_frame + HEADER_SIZE, OUT_PAYLOAD_SIZE);

    uart_write_blocking(UART_ID, outgoing_frame, OUT_FRAME_SIZE);
}