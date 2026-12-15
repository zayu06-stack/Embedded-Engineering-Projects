\# Engineering Log — P5 Servo Gauge



\## Objective



Create a physical pointer mechanism controlled by a potentiometer.



\## Implementation



The potentiometer is connected to analog pin A0.



Arduino reads the potentiometer using:



`analogRead()`



The Arduino Uno returns values from:



`0–1023`



These values are mapped to:



`0–180°`



The resulting angle is sent to the SG90 servo.



\## Issues Encountered



The original servo did not operate reliably and initially appeared to have a power-related problem.



A replacement SG90 was tested and worked correctly.



The working version successfully responds to the potentiometer across its range and holds intermediate positions.



\## Final Result



The control chain works correctly:



`Potentiometer → ADC reading → angle mapping → servo position`



\## Skills Practiced



\- Analog input

\- Servo control

\- Input/output mapping

\- Actuator testing

\- Hardware troubleshooting

\- Mechanical position control



\## Status



\*\*P5 functional build complete.\*\*



Remaining work:



\- CAD model

\- Final gauge/pointer mechanical design

