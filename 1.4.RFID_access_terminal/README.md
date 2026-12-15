# 1.4 RFID Access Terminal

An MFRC522 RFID reader checks each card's UID against an authorised UID stored in the sketch and prints "access granted" or "Access Denied" over serial.

## How it works
1. The reader polls for a new card and reads its 4-byte UID.
2. UIDs that are not 4 bytes long are reported as invalid.
3. Each byte is compared with the stored UID; any mismatch means denied.
4. After every read the card is halted and encryption stopped, so the reader is ready for the next one.

## Hardware
Arduino (Uno-class), MFRC522 RFID module over SPI, RFID cards or tags. Pins are in [docs/pin_map.md](docs/pin_map.md).

## Files
- [firmware/rfid_access/rfid_access.ino](firmware/rfid_access/rfid_access.ino)
- Demo video: [images/IMG_6468(1).mp4](images/IMG_6468(1).mp4)

## Limits
The authorised UID is hard-coded, and a card UID alone can be cloned, so this is a learning project, not real access control.

## Skills shown
SPI peripherals, a third-party library (`MFRC522`), byte-array comparison, serial debugging.