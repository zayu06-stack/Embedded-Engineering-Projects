# 2.3 Radar Scanner

A servo sweeps an ultrasonic distance sensor through 180 degrees and streams `angle,distance` readings over serial, ready to plot as a radar view.

## How it works
- The servo moves in 10 degree steps from 0 to 180 and back, pausing 100 ms per step so the reading is taken on a still sensor.
- At each step the sketch sends a 10 microsecond trigger pulse, times the echo with `pulseIn()`, and converts to centimetres with `distance = duration x 0.034 / 2`.
- Output at 9600 baud, one line per step: `angle,distance` (for example `90,42`).

## Hardware
Arduino (Uno-class), hobby servo, HC-SR04-type ultrasonic sensor. Pins are in [docs/pin_map.md](docs/pin_map.md).

## Files
- [firmware/radar_scanner/radar_scanner.ino](firmware/radar_scanner/radar_scanner.ino)
- Demo video: [images/IMG_6471.mp4](images/IMG_6471.mp4)

## Limits
`pulseIn()` waits up to one second when nothing echoes back, which slows the sweep when no object is in range. Adding a timeout is the next improvement.

## Skills shown
Servo control, ultrasonic ranging, timing and unit conversion, a serial data format that a plotting tool can read.