# 1.2 Startup Sequencer

A four-state startup and shutdown sequence on an Arduino: a button powers the "system" up with a timed LED and buzzer sequence, a potentiometer sets the power level on an LCD, and a second press runs a shutdown sequence.

## States
`STANDBY` -> (button) -> `STARTING` -> (2 s) -> `ONLINE` -> (button) -> `SHUTTING_DOWN` -> (1 s) -> `STANDBY`

| State | LCD | LED 1 (PWM) | LED 2 | Buzzer |
|-------|-----|-------------|-------|--------|
| Standby | Standby | off | off | off |
| Starting | Initialising | full at 1.0 s | on at 1.3 s | 500 Hz, then 1000 Hz |
| Online | Power = 0-100 % | brightness follows the pot | on | off |
| Shutting down | SHUTTING DOWN | steps down 50, 25, 10 | blinks | 1000 Hz, then 500 Hz |

## How it works
- Non-blocking timing with `millis()`; no `delay()` anywhere, so the button is always read.
- Button edge detection (falling edge on `INPUT_PULLUP`) so one press is one transition.
- `enum` state machine with a `switch` per state.
- Potentiometer read with `analogRead`, scaled with `map()` to a percentage and to PWM brightness.

## Hardware
Arduino (Uno-class), 16x2 LCD, 2 LEDs, passive buzzer, pushbutton, potentiometer. Pins are in [docs/pin_map.md](docs/pin_map.md).

## Files
- [firmware/StartupSequencecompli.ino](firmware/StartupSequencecompli.ino)
- Demo video: [images/IMG_6373.mp4](images/IMG_6373.mp4)

## Skills shown
State machines, non-blocking timing, edge detection, PWM, LCD output, analog input.