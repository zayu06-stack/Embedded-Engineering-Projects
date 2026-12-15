# Pin map

| Arduino pin | Part | Purpose |
|-------------|------|---------|
| D11 | Servo signal | Sweep and aim angle |
| D9 | Ultrasonic TRIG | Trigger pulse |
| D10 | Ultrasonic ECHO | Echo timing |
| D8 | Laser module | On when a target is locked |

Power: servo and sensor from 5 V with a shared GND. Do not power the laser or servo from a pin if they draw more than the Arduino can supply.