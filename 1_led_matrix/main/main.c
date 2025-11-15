#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_log.h>
#include <esp_err.h>
#include "led_matrix.h"
#include "sra_board.h"
#include "esp_random.h"

static const char *TAG = "led_matrix";

void blink_all_leds(led_matrix *m)
{
    ESP_ERROR_CHECK(led_matrix_set_data_raw(m, 0xFFFFFFFF));
    ESP_ERROR_CHECK(led_matrix_write(m, LED_MATRIX_OUTPUT_PAR));
    vTaskDelay(pdMS_TO_TICKS(1500));

    ESP_ERROR_CHECK(led_matrix_set_data_raw(m, 0x00000000));
    ESP_ERROR_CHECK(led_matrix_write(m, LED_MATRIX_OUTPUT_PAR));
    vTaskDelay(pdMS_TO_TICKS(200));
}

void rain(led_matrix *m, int rows, int cols, int density, TickType_t frame_ms)
{
    int total = rows * cols;
    uint32_t frame = 0;

    while (1) {
        frame <<= cols;

        for (int i = 0; i < density; i++) {
            int col = esp_random() % cols;
            frame |= (1UL << col);
        }

        uint32_t mask = (1UL << total) - 1;
        frame &= mask;

        ESP_ERROR_CHECK(led_matrix_set_data_raw(m, frame));
        ESP_ERROR_CHECK(led_matrix_write(m, LED_MATRIX_OUTPUT_PAR));

        vTaskDelay(pdMS_TO_TICKS(frame_ms));
    }
}

void app_main(void)
{
    led_matrix m = led_matrix_init();
    ESP_LOGI(TAG, "Matrix init OK. SDATA=%d SRCLK=%d RCLK=%d",
             m.config.sdata, m.config.srclk, m.config.rclk);

    int rows = CONFIG_LED_MATRIX_ROWS;
    int cols = CONFIG_LED_MATRIX_COLUMNS;

    blink_all_leds(&m);
    rain(&m, rows, cols, 4, 120);
}