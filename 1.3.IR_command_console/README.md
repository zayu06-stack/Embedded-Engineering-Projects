# 1.3 IR Command Console

An infrared remote controls an Arduino "console": power, three modes, brightness up/down and mute, with an LCD readout, two PWM LEDs and a buzzer for feedback.

## Controls (NEC remote)
| Button | Action |
|--------|--------|
| Power | System on / off |
| Mode 1 | Standby: LEDs at a steady, adjustable brightness |
| Mode 2 | Flicker: LEDs alternate every 200 ms with two buzzer tones |
| Mode 3 | Maximum: LEDs full, buzzer 2 kHz |
| Up / Down | Brightness +/- 25 (not in flicker mode) |
| Mute | Silences the buzzer |

Each accepted button gives a short 500 Hz feedback beep. Held-down repeat codes are ignored, so one press is one action.

## How it works
- Interrupt-driven decoding with the `TinyIRReceiver` library, so the main loop never blocks waiting for the remote.
- Commands are decoded into an `enum`, then handled in a separate `switch`, which keeps input and behaviour apart.
- Mode 2 timing uses `millis()` instead of `delay()`.
- Brightness is clamped to 0 to 255.

## Hardware
Arduino (Uno-class), IR receiver module, 16x2 LCD, 2 LEDs, passive buzzer, NEC remote. Pins are in [docs/pinmap.md](docs/pinmap.md).

## Files
- [firmware/IR_command_console/IR_command_console.ino](firmware/IR_command_console/IR_command_console.ino)
- Demo video: [images/IMG_6407.mp4](images/IMG_6407.mp4)

## Skills shown
Interrupt-based input, command decoding, state handling, PWM, LCD output, non-blocking timing.