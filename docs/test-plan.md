# Read-only card test

1. With USB unplugged, check each connection against [hardware.md](hardware.md). Confirm `5V` and `3.3V` go to supply pins, not GPIO pins.
2. Build and flash the firmware using [firmware/README.md](../firmware/README.md).
3. Present one separate test tag to the PN5180 antenna. The serial monitor should print `ISO14443A` or `ISO15693` followed by a hexadecimal identifier.
4. Remove and rescan the tag several times. Restart the ESP32 and scan it again. Check whether the protocol and identifier stay the same.
5. Only after the reader works with the test tag, scan your own ASU-approved Sun Card. Repeat the same checks. The firmware polls ISO14443A and ISO15693; no output may mean a different protocol, reader configuration issue, or a card that does not expose an identifier through this setup.
6. Keep the raw identifiers out of issues, screenshots, chat, and Git commits. Record only the observed protocol, identifier length, whether it was stable, and any error messages in project notes.

This test only inventories cards. It does not authenticate a card or read its protected applications. The reader does not write to a tag.
