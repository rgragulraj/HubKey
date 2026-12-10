# HubKey

HubKey is an ASU Innovation Hub prototype for checking whether a student has completed training for a machine, starting with the laser engraver.

## Current milestone: read-only card test

The ESP32-S3 and PN5180 scan a test tag and print its radio protocol and card identifier to a USB serial monitor. This milestone does not read protected card contents, write to a card, store student information, grant access, or control a workstation.

See [hardware and wiring](docs/hardware.md) and the [test procedure](docs/test-plan.md) before powering the reader. The firmware is an [ESP-IDF project](firmware/README.md). The future staff app is outlined in [app/README.md](app/README.md).

## Planned milestones

1. Confirm the reader works with a test tag, then check the protocol and identifier behavior of an approved Sun Card.
2. Add a staff workflow to enroll a card, record a laser training pass, and revoke it.
3. Show **Access granted** or **Access denied** on the connected computer. The storage format is undecided; no CSV implementation is included now.
4. Work with ASU IT on an approved way for the laser workstation to enforce a decision.

Card identifiers may change between scans or be copied. The read-only result is a compatibility test, not proof of student identity or authorization.

## Repository data

Keep card identifiers, student IDs, names, and training records out of Git. The `.gitignore` excludes local `data/` files and CSV files, but review staged changes before publishing this repository.
