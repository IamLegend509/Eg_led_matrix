#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_log.h>
#include <esp_err.h>
#include "led_matrix.h"
#include "esp_random.h"

static const char *TAG = "led_matrix";

static void blink_all(led_matrix *m)
{
    ESP_ERROR_CHECK(led_matrix_set_data_raw(m, 0xFFFFFFFF));
    ESP_ERROR_CHECK(led_matrix_write(m, LED_MATRIX_OUTPUT_PAR));
    vTaskDelay(pdMS_TO_TICKS(1500));

    ESP_ERROR_CHECK(led_matrix_set_data_raw(m, 0x00000000));
    ESP_ERROR_CHECK(led_matrix_write(m, LED_MATRIX_OUTPUT_PAR));
    vTaskDelay(pdMS_TO_TICKS(200));
}

static void game_of_life(led_matrix *m, int rows, int cols, TickType_t frame_ms)
{
    int total = rows * cols;
    uint32_t frame = 0, next;

    // random initial grid
    for (int i = 0; i < total; i++)
        if (esp_random() % 4 == 0)
            frame |= (1UL << i);

    while (1) {
        next = 0;

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {

                int idx = r * cols + c;
                int alive = (frame >> idx) & 1;

                int n = 0;
                for (int dr = -1; dr <= 1; dr++)
                    for (int dc = -1; dc <= 1; dc++) {
                        if (dr == 0 && dc == 0) continue;
                        int rr = r + dr, cc = c + dc;
                        if (rr < 0 || rr >= rows || cc < 0 || cc >= cols) continue;
                        int nidx = rr * cols + cc;
                        n += (frame >> nidx) & 1;
                    }

                int new_state = alive ? (n == 2 || n == 3) : (n == 3);

                if (new_state)
                    next |= (1UL << idx);
            }
        }

        frame = next;

        ESP_ERROR_CHECK(led_matrix_set_data_raw(m, frame));
        ESP_ERROR_CHECK(led_matrix_write(m, LED_MATRIX_OUTPUT_PAR));
        vTaskDelay(pdMS_TO_TICKS(frame_ms));
    }
}

void app_main(void)
{
    led_matrix m = led_matrix_init();
    ESP_LOGI(TAG, "Shift register pins -> SDATA: %d, SRCLK: %d, RCLK: %d",
             m.config.sdata, m.config.srclk, m.config.rclk);

    blink_all(&m);
    game_of_life(&m, CONFIG_LED_MATRIX_ROWS, CONFIG_LED_MATRIX_COLUMNS, 250);
}