#include "headers/general.h"
#include "headers/command.h"

#define COMMAND_QUEUE

QueueHandle_t command_queue;

int write_uart(uint8_t uart, uint8_t *data, uint8_t size);

void on_receive(
    const esp_now_recv_info_t *info,
    const uint8_t *data,
    int length)
{
    if (info == NULL || data == NULL || length != 2)
        return; 

        //TODO info handling
    motor_command_t cmd = {
        .left = data[0],
        .right = data[1],
        .button = data[2]
    };

    xQueueOverwrite(command_queue, &cmd);
}

void uart_task(void *arg)
{
    motor_command_t cmd;

    while (true)
    {
        if (xQueueReceive(
                command_queue,
                &cmd,
                portMAX_DELAY) == pdTRUE)
        {
            uint8_t data[] = {cmd.left, cmd.right, cmd.button};
            write_uart(RP2040_UART, data, sizeof(data));
        }
    }
}

