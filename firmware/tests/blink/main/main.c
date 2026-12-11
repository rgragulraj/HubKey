#include "esp_check.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_strip.h"

static const char *TAG = "hubkey_blink";

// DevKitC-1 v1.1 uses GPIO38; the original board uses GPIO48.
static const int led_pins[] = {38, 48};
static led_strip_handle_t leds[2];

void app_main(void)
{
    for (int i = 0; i < 2; ++i) {
        led_strip_config_t config = {
            .strip_gpio_num = led_pins[i],
            .max_leds = 1,
        };
        led_strip_rmt_config_t rmt = {
            .resolution_hz = 10 * 1000 * 1000,
            .flags.with_dma = false,
        };
        ESP_ERROR_CHECK(led_strip_new_rmt_device(&config, &rmt, &leds[i]));
        ESP_ERROR_CHECK(led_strip_clear(leds[i]));
    }

    ESP_LOGI(TAG, "Blinking the onboard RGB LED on GPIO38 or GPIO48");
    while (1) {
        for (int i = 0; i < 2; ++i) {
            ESP_ERROR_CHECK(led_strip_set_pixel(leds[i], 0, 0, 32, 0));
            ESP_ERROR_CHECK(led_strip_refresh(leds[i]));
        }
        vTaskDelay(pdMS_TO_TICKS(500));
        for (int i = 0; i < 2; ++i) {
            ESP_ERROR_CHECK(led_strip_clear(leds[i]));
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
