# Hardware and wiring

## Parts

- ESP32-S3-DevKitC-1U-N8R8, with ESP32-S3-WROOM-1U-N8R8 module.
- PN5180-NFC reader board shown in the project photo. Its header is labeled `5V`, `3.3V`, `RST`, `NSS`, `MOSI`, `MISO`, `SCK`, `BUSY`, `GND`, and additional pins.
- USB cable, jumper wires, and a separate test tag if available.

The PN5180 communicates over SPI. This project uses the ESP32-S3 pins from the PN5180 component's ESP32-S3 example. Check the printed labels on both boards before connecting power. Connect by **signal name**, not by physical header position.

## Prototype schematic

```text
Computer USB ──> ESP32-S3-DevKitC-1U         PN5180 reader module
                    5V  ────────────────────> 5V    (RF supply)
                    3V3 ────────────────────> 3.3V  (logic supply)*
                    GND ────────────────────> GND
                    GPIO4 ───────────────────> RST
                    GPIO5 <─────────────────── BUSY
                    GPIO6 ───────────────────> SCK
                    GPIO7 ───────────────────> MOSI
                    GPIO8 <─────────────────── MISO
                    GPIO9 ───────────────────> NSS

                   PN5180 antenna )))  13.56 MHz iCLASS side of card
```

`*` This power connection is for the 13-pin PN5180 module whose `5V` and `3.3V` header pins are **both inputs**, as used by the driver example. Some PN5180 boards instead regulate 3.3 V on board and expose `3V3` as an **output**. The pin label alone does not establish its direction. Confirm the exact module schematic or board markings before connecting `3V3`; do not tie two regulator outputs together. The module pictured in the project notes is not available in this repository, so this point remains unverified for the physical board.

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

## ASU HID iCLASS Px card compatibility

HID's marking guide says `iCLASS` denotes a 13.56 MHz credential and `Px` denotes an additional 125 kHz prox technology. The PN5180 is a 13.56 MHz reader and cannot read that prox component. The reported `DY ID` marking does not establish the exact iCLASS chip or its programming; the exact printed characters should be checked on the card. ASU has documented iCLASS use in Sun Cards, but that historical information does not identify this specific card revision.

The firmware currently inventories ISO14443A and standard ISO15693 tags. HID's iCLASS documentation describes a nonstandard anticollision scheme, so even a correctly wired PN5180 may produce no UID for this card with the current firmware. A successful read would identify a radio response only; it would not retrieve the protected credential or prove cardholder identity. Start with a known ISO15693 test tag to verify wiring, then test an ASU-authorized card and record only protocol, UID length, and whether the result is stable.

The `1U` ESP32 module uses an external antenna connector for Wi-Fi/Bluetooth. The first test uses USB serial and does not need wireless connectivity. The PN5180 has its own printed NFC antenna.

Sources: [Espressif board guide](https://docs.espressif.com/projects/esp-idf/en/v5.1.2/esp32s3/hw-reference/esp32s3/user-guide-devkitc-1.html), [PN5180 component wiring and API](https://github.com/jef-sure/esp32-component-pn5180), [NXP PN5180 specifications](https://www.nxp.com/products/PN5180), [HID card marking guide](https://manuals.plus/m/fc47081f35de9f8f5f4d44d9380745759a8ed8d1b881ba066c264ce1a347edf1.pdf), [HID iCLASS technology paper](https://rfip.eu/papers/hid_iso_standards_smartcards.pdf), [ASU Sun Card history](https://news.asu.edu/content/jensen-retires-asu-after-27-years-leadership).
