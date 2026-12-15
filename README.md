# Embedded Engineering Projects

Arduino projects documenting my progression through sensors, control, state machines and robotics. Each folder has the firmware, a pin map and a short demo video.

| # | Project | What it does | Key skills |
|---|---------|--------------|------------|
| 1.1 | [ARC Control Console Mk I](1.1Control-console) | Button, potentiometer, LCD, LEDs and audio feedback in one console | Digital and analog I/O, PWM, LCD |
| 1.2 | [Startup Sequencer](1.2.StartupsequenceCompli) | Timed startup and shutdown sequence with a power dial | State machines, `millis()` timing |
| 1.3 | [IR Command Console](1.3.IR_command_console) | Remote-controlled modes, brightness and mute | Interrupt-driven IR decoding |
| 1.4 | [RFID Access Terminal](1.4.RFID_access_terminal) | Grants or denies access by card UID | SPI, MFRC522 |
| 1.5 | [Servo Gauge](1.5.Servo_gauge) | Potentiometer drives a servo pointer | Analog input, servo control |
| 2.2 | [Alarm State Machine](2.2.Startup_sequence) | Idle, armed and alarm states on a button and timer | Enum state machines |
| 2.3 | [Radar Scanner](2.3_Radar_Scanner) | Servo-swept ultrasonic scan streamed as angle,distance | Ultrasonic ranging, serial data |
| 2.4 | [Radar Lock-on](2.4.Radar_lock0n) | Scans, then aims a laser at the nearest object within 30 cm | Target search, servo and laser control |
| 2.5 | [Bluetooth Rover](2.5.Bluetooth_rover) | Phone-driven 2WD rover with a link-loss failsafe | HC-05, L298N motor driver |

## Tools
Arduino (C/C++), Arduino IDE, breadboard prototyping, serial debugging.

## About
Computer Science student in Dubai, interested in IoT and embedded systems. More at [github.com/zayu06-stack](https://github.com/zayu06-stack).