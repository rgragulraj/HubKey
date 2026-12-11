# ESP32-S3 RGB LED blink test

This temporary hardware test blinks the onboard RGB LED green every second. The original ESP32-S3-DevKitC-1 uses GPIO48; v1.1 uses GPIO38, so it drives both pins.

With the cable in the board's **UART** port, run from this directory:

```sh
idf.py set-target esp32s3
idf.py -p /dev/ttyUSB0 flash monitor
```

Flashing this test replaces the HubKey scanner on the ESP32. To restore the scanner, run `idf.py -p /dev/ttyUSB0 flash` from `firmware/`.

Source for board LED pins: [Espressif hardware revision guide](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.1.html).
