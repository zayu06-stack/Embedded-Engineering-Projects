# 2.4 Radar Lock-on

Builds on the 2.3 radar scanner: the servo sweeps an ultrasonic sensor, remembers the closest object in range, then points at it and switches on a laser pointer.

## How it works
1. Sweep 0 to 180 degrees and back in 1 degree steps (20 ms per step), measuring distance at every step and streaming `angle,distance` over serial at 9600 baud.
2. Across both sweeps, keep the smallest distance that is greater than 0 and at most 30 cm, with its angle.
3. If a target was found, print `LOCK:angle,distance`, turn the servo to that angle and switch the laser on for 10 seconds.
4. The laser is switched off at the start of the next scan.

If nothing is within 30 cm, the scan simply repeats and the laser stays off.

## Hardware
Arduino (Uno-class), hobby servo, HC-SR04-type ultrasonic sensor, laser pointer module driven from a digital pin. Pins are in [docs/pin_map.md](docs/pin_map.md).

## Safety
Use only a low-power, eye-safe laser module, never aim it at a person or animal, and keep the sensor and laser mounted so they cannot swing toward anyone.

## Files
- [firmware/radar_lockon/radar_lockon.ino](firmware/radar_lockon/radar_lockon.ino)

## Limits
- `pulseIn()` waits up to a second when nothing echoes, so empty sweeps are slow; a timeout would fix that.
- The 10 s lock uses `delay()`, so the sensor is blind while locked.
- A narrow ultrasonic beam gives angular error of several degrees, so the lock is approximate.

## Skills shown
Sensor fusion of two actuators, minimum search over a sweep, thresholding, digital output control.