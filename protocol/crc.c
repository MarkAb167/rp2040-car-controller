#include <stdio.h>
#include <stdint.h>

uint8_t crc_8(const uint8_t *frames, size_t size)
{
    uint8_t crc = 0x00;

    while(size > 0)
    {
        crc ^= *frames;
        for (size_t y = 0; y < 8; y++)
        {
            if (crc & 0x80)
                crc = (crc << 1) ^ 0x07;
            else
                crc <<= 1;
        }    
        size--;
        frames++;
    }
    return crc;
}