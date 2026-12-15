\# P5 — Servo Gauge / Pointer Mechanism



\## Overview



A potentiometer controls the position of an SG90 servo, creating a simple analog-style gauge.



The Arduino reads the potentiometer value, maps it to an angle, and commands the servo to move to the corresponding position.



\## Hardware



\- Arduino Uno

\- SG90 micro servo

\- Potentiometer

\- Breadboard

\- Jumper wires



\## Pin Assignment



| Component | Arduino Pin |

|---|---|

| Potentiometer output | A0 |

| SG90 signal | D8 |

| SG90 VCC | 5V |

| SG90 GND | GND |



\## Core Operation



1\. Read potentiometer using `analogRead()`.

2\. Receive a value from 0–1023.

3\. Map the value to a servo angle from 0–180°.

4\. Command the SG90 to that position.



\## Skills Learned



\- Arduino Servo library

\- Analog input

\- ADC values

\- `map()`

\- Servo position control

\- Mapping an input value to a physical output

\- Basic actuator calibration



\## Status



\*\*Functional project complete.\*\*



CAD work for the final gauge/mechanical assembly is still pending.

