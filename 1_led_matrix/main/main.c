#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_log.h>
#include <esp_err.h>

#include "led_matrix.h"
#include "led_matrix_font.h"

static const char *TAG = "MAIN";

#define SCROLL_DELAY_MS 500
#define LETTER_WIDTH     CONFIG_LED_MATRIX_COLUMNS
#define LETTER_HEIGHT    CONFIG_LED_MATRIX_ROWS
#define GAP_COLS 2 //blank column between letters

static void scroll_text(led_matrix *m, const char *text)
{
    led_matrix_data_arr_t frame;

    for (const char *p = text; *p; p++) {
        const led_matrix_data_arr_t *glyph = &led_matrix_chars[(uint8_t)*p];
        for (int shift = 0; shift < LETTER_WIDTH + GAP_COLS; shift++) {
            for (int r = 0; r < LETTER_HEIGHT; r++) {
                for (int c = 0; c < LETTER_WIDTH; c++) {
                    int src = c - shift;
                    frame[r][c] =
                        (src >= 0 && src < LETTER_WIDTH)
                            ? (*glyph)[r][src]
                            : 0;
                }
            }
            ESP_ERROR_CHECK(
                led_matrix_set_data(m, bool_to_uint32(frame)));
            ESP_ERROR_CHECK(
                led_matrix_write(m, LED_MATRIX_OUTPUT_SEQ) );
            vTaskDelay(pdMS_TO_TICKS(SCROLL_DELAY_MS));
        }
    }
}

void app_main(void)
{
    led_matrix matrix = led_matrix_init();

    if (matrix.config.num_shift_reg == 0) {
        ESP_LOGE(TAG, "LED matrix init failed");
        return;
    }

    scroll_text(&matrix, "SRA");

    while (1)
        vTaskDelay(pdMS_TO_TICKS(1000));
}