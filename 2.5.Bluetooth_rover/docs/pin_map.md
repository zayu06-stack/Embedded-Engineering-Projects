# Pin map

| Arduino pin | Connects to | Purpose |
|-------------|-------------|---------|
| D2 | HC-05 TXD | Bluetooth RX (SoftwareSerial) |
| D3 | HC-05 RXD | Bluetooth TX (use a voltage divider: HC-05 RX is 3.3 V) |
| D8 | L298N IN1 | Left motor |
| D9 | L298N IN2 | Left motor |
| D10 | L298N IN3 | Right motor |
| D11 | L298N IN4 | Right motor |

Power: L298N motor supply from the battery pack; share GND between the battery, L298N and Arduino.
