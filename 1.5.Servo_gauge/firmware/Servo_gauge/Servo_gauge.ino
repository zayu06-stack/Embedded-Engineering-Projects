#include<Servo.h>
Servo myservo;
int pot = A0;




void setup() {
  myservo.attach(8);

}

void loop() {
  int potvalue = analogRead(pot);
  int meter = map(potvalue,0,1023,0,180);
  myservo.write(meter);

 
  }
