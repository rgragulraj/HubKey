# Hardware and wiring

## Parts

- ESP32-S3-DevKitC-1U-N8R8, with ESP32-S3-WROOM-1U-N8R8 module.
- PN5180-NFC reader board shown in the project photo. Its header is labeled `5V`, `3.3V`, `RST`, `NSS`, `MOSI`, `MISO`, `SCK`, `BUSY`, `GND`, and additional pins.
- USB cable, jumper wires, and a separate test tag if available.

The PN5180 communicates over SPI. This project uses the ESP32-S3 pins from the PN5180 component's ESP32-S3 example. Check the printed labels on both boards before connecting power. Connect by **signal name**, not by physical header position.

| PN5180-NFC | ESP32-S3-DevKitC-1U-N8R8 | Purpose |
| --- | --- | --- |
| `5V` | `5V` | Reader RF supply |
| `3.3V` | `3V3` | Reader logic supply |
| `GND` | `GND` | Common ground |
| `RST` | `GPIO4` | Reader reset |
| `BUSY` | `GPIO5` | Reader busy signal |
| `SCK` | `GPIO6` | SPI clock |
| `MOSI` | `GPIO7` | SPI data to reader |
| `MISO` | `GPIO8` | SPI data from reader |
| `NSS` | `GPIO9` | SPI chip select |

Leave the reader's other pins unconnected for this first test. ESP32 GPIO signals are 3.3 V; do not connect `5V` to a GPIO. The board's GPIO35–37 are occupied by its octal PSRAM and are not used here.

The `1U` ESP32 module uses an external antenna connector for Wi-Fi/Bluetooth. The first test uses USB serial and does not need wireless connectivity. The PN5180 has its own printed NFC antenna.

Sources: [Espressif board guide](https://docs.espressif.com/projects/esp-idf/en/v5.1.2/esp32s3/hw-reference/esp32s3/user-guide-devkitc-1.html), [PN5180 component wiring and API](https://components.espressif.com/components/jef-sure/pn5180/versions/0.8.2), [NXP PN5180 specifications](https://www.nxp.com/products/PN5180).
