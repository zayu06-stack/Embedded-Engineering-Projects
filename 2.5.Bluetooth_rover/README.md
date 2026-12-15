# 2.5 Bluetooth Rover

A 2WD rover driven from a phone over Bluetooth. An Arduino reads single-character commands from an HC-05 module and drives two DC motors through an L298N H-bridge.

## Hardware
- Arduino (Uno/Nano class)
- HC-05 Bluetooth module (9600 baud)
- L298N motor driver
- 2WD chassis with two DC motors

## Commands
Sent as one ASCII character over Bluetooth serial.

| Char | Action |
|------|--------|
| `F` | Forward |
| `Z` | Reverse |
| `L` | Turn left (spin) |
| `R` | Turn right (spin) |
| `P` | Brake |
| anything else | Brake |

`\r` and `\n` are ignored.

## Safety behaviour
Every movement command refreshes a timer. If no command arrives for 500 ms the rover brakes, so losing the Bluetooth link stops the motors.

## Pins
See [docs/pin_map.md](docs/pin_map.md).

## Firmware
[firmware/CL_p5_btrover/CL_p5_btrover.ino](firmware/CL_p5_btrover/CL_p5_btrover.ino). Uses `SoftwareSerial` on D2/D3, so the hardware serial stays free for debug output at 9600 baud.

## Notes
- Speed is fixed (no PWM on the enable pins); `ENA`/`ENB` are assumed to be jumpered high on the L298N.
- Wiring below is read from the sketch; check it against the physical build before relying on it.
