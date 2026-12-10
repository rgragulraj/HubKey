# Read-only PN5180 scanner firmware

This is an ESP-IDF project for the ESP32-S3-DevKitC-1U-N8R8. It uses the [jef-sure/pn5180 component, version 0.8.2](https://components.espressif.com/components/jef-sure/pn5180/versions/0.8.2) to poll ISO14443A and ISO15693 tags. The component manager downloads that dependency during the first build.

After wiring the boards according to [hardware.md](../docs/hardware.md), from this directory run:

```sh
idf.py set-target esp32s3
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```

Replace `/dev/ttyUSB0` with the serial port shown on your computer. The firmware prints the protocol and hexadecimal identifier of detected tags. It does not save scans or change card contents. Press `Ctrl+]` to exit the ESP-IDF monitor.

The scan loop alternates ISO14443A and ISO15693, switching the RF field off between them. It reports a card again while it remains in range; that is expected for this diagnostic test.
