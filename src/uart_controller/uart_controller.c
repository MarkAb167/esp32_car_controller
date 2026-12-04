#include "driver/uart.h"
#include <stdint.h>

#define HEADER 0xAA

uint8_t crc_8(const uint8_t *frames, size_t size);
int write_uart(uint8_t uart, uint8_t *data, uint8_t size)
{
    uint8_t outgframe[size + 3];
    uint8_t *fp = outgframe;
    *(fp++) = HEADER;
    *(fp++) = HEADER;
    for (size_t i = 0; i < size; i++)
    {
        *(fp++) = *(data++);
    }
    *fp = crc_8(data, size);

    return uart_write_bytes(uart, outgframe, sizeof(outgframe));
}