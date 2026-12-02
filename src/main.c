#include "esp_log.h"
#include "driver/uart.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <stdint.h>
#include <stddef.h>

#define CAR_UART UART_NUM_2
#define CAR_UART_TX GPIO_NUM_17
#define CAR_UART_RX GPIO_NUM_16

void app_main(void)
{
    ESP_LOGI("MAIN", "ESP32 initialized");
}

static void uart_init(void)
{
    const uart_config_t config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT};

    ESP_ERROR_CHECK(
        uart_driver_install(CAR_UART, 1024, 0, 0, NULL, 0));

    ESP_ERROR_CHECK(
        uart_param_config(CAR_UART, &config));

    ESP_ERROR_CHECK(
        uart_set_pin(
            CAR_UART,
            CAR_UART_TX,
            CAR_UART_RX,
            UART_PIN_NO_CHANGE,
            UART_PIN_NO_CHANGE));
}

static void run()
{
    while (1)
    {
        if (condition)
        {
            /* code */
        }
        
    }
}