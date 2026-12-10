#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "pn5180.h"
#include "pn5180-14443.h"
#include "pn5180-15693.h"

static const char *TAG = "hubkey";

// ESP32-S3 pin assignment; see docs/hardware.md before wiring.
#define PIN_RST GPIO_NUM_4
#define PIN_BUSY GPIO_NUM_5
#define PIN_SCK GPIO_NUM_6
#define PIN_MOSI GPIO_NUM_7
#define PIN_MISO GPIO_NUM_8
#define PIN_NSS GPIO_NUM_9

static void scan_protocol(pn5180_t *reader, pn5180_proto_t *protocol,
                          const char *protocol_name, bool is_14443)
{
    pn5180_set_rf_off(reader);
    pn5180_delay_us(PN5180_RF_OFF_TIME_US);
    protocol->setup_rf(protocol);

    pn5180_poll_status_t status;
    pn5180_uids_array_t *cards = is_14443
        ? pn5180_14443_get_all_uids_ex(protocol, &status)
        : pn5180_15693_get_all_uids_ex(protocol, &status);

    if (status == PN5180_POLL_TRANSPORT_ERROR) {
        ESP_LOGW(TAG, "%s transport error; resetting reader", protocol_name);
        pn5180_recover(reader);
    } else if (cards != NULL) {
        for (int i = 0; i < cards->uids_count; ++i) {
            const pn5180_uid_t *card = &cards->uids[i];
            printf("%s UID:", protocol_name);
            for (int j = 0; j < card->uid_length; ++j) {
                printf("%02X", card->uid[j]);
            }
            printf("\n");
        }
        fflush(stdout);
    }

    free(cards);
}

void app_main(void)
{
    pn5180_spi_t *spi = pn5180_spi_init(SPI3_HOST, PIN_SCK, PIN_MISO,
                                        PIN_MOSI, 7000000);
    pn5180_t *reader = spi ? pn5180_init(spi, PIN_NSS, PIN_BUSY, PIN_RST) : NULL;
    if (reader == NULL) {
        ESP_LOGE(TAG, "PN5180 not found; check power and wiring");
        if (spi != NULL) {
            pn5180_spi_deinit(spi, true);
        }
        return;
    }

    pn5180_proto_t *iso14443a = pn5180_14443_init(reader, 0);
    pn5180_proto_t *iso15693 = pn5180_15693_init(reader, PN5180_15693_26KASK100);
    if (iso14443a == NULL || iso15693 == NULL) {
        ESP_LOGE(TAG, "Could not initialize card protocols");
        free(iso14443a);
        free(iso15693);
        pn5180_deinit(reader, true);
        return;
    }

    ESP_LOGI(TAG, "Read-only scan started: ISO14443A and ISO15693");
    while (true) {
        scan_protocol(reader, iso14443a, "ISO14443A", true);
        scan_protocol(reader, iso15693, "ISO15693", false);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
