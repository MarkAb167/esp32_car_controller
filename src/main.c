#include "esp_log.h"
#include "esp_err.h"
#include "headers/general.h"
#include "freertos/task.h"
#include "nvs_flash.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "headers/command.h"

void uart_task(void *);
static void uart_init(void);
static void espnow_init(void);
int write_uart(uint8_t, uint8_t *, uint8_t);
void on_receive(const esp_now_recv_info_t *, const uint8_t *, int);

void app_main(void)
{
    ESP_LOGI("MAIN", "ESP32 initialized");

    command_queue = xQueueCreate(
        1,
        sizeof(motor_command_t));
    configASSERT(command_queue != NULL);

    uart_init();

    BaseType_t result = xTaskCreate(
        uart_task,
        "uart_task",
        4096,
        NULL,
        5,
        NULL);

    configASSERT(result == pdPASS);

    espnow_init();

    ESP_ERROR_CHECK(
        esp_now_register_recv_cb(on_receive));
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
        uart_driver_install(RP2040_UART, 1024, 0, 0, NULL, 0));

    ESP_ERROR_CHECK(
        uart_param_config(RP2040_UART, &config));

    ESP_ERROR_CHECK(
        uart_set_pin(
            RP2040_UART,
            RP2040_UART_TX,
            RP2040_UART_RX,
            UART_PIN_NO_CHANGE,
            UART_PIN_NO_CHANGE));
}

static void espnow_init(void)
{
    ESP_ERROR_CHECK(nvs_flash_init());

    ESP_ERROR_CHECK(esp_netif_init());

    ESP_ERROR_CHECK(esp_event_loop_create_default());

    wifi_init_config_t wifi_config =
        WIFI_INIT_CONFIG_DEFAULT();

    ESP_ERROR_CHECK(esp_wifi_init(&wifi_config));

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));

    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_ERROR_CHECK(
        esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE));

    ESP_ERROR_CHECK(esp_now_init());
}
