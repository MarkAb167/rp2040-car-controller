#ifndef FIRST_POINT
#define FIRST_POINT

#define HEADER_SIZE 2
#define OUT_PAYLOAD_SIZE 1
#define OUT_FRAME_SIZE 4
#define INPUT_PAYLOAD_SIZE 3
#define HEADER 0xAA
#define STATE_OK 0x01
#define STATE_FAILED 0x02
#define STATE_NO_LOC 0x03
#define UART_ID uart1

typedef struct
{
    uint8_t state;
    uint8_t motor0;
    uint8_t motor1;
    uint8_t button;
} input_frame;

#endif