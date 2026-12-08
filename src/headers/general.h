#ifndef GENERAL
#define GENERAL

#define RP2040_UART UART_NUM_2
#define RP2040_UART_TX GPIO_NUM_17
#define RP2040_UART_RX GPIO_NUM_16
#define HEADER 0xAA

#include "driver/uart.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include <stdint.h>
#include "esp_now.h"
#endif
