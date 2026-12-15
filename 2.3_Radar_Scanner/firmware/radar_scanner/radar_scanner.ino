#include <Servo.h>
Servo myservo;
int trig = 9;
int echo = 10;
void setup() {
  myservo.attach(8);
  Serial.begin(9600);
  pinMode(trig,OUTPUT);
  pinMode(echo,INPUT);
  

}

void loop() {
  

  for(int angle = 0;angle<=180;angle+=10){
    myservo.write(angle);
    delay(100);
    digitalWrite(trig,LOW);
  delayMicroseconds(2);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);

  long duration = pulseIn(echo,HIGH);

  long distance = (duration*0.034)/2;
  
  Serial.print(angle);
  Serial.print(",");
  Serial.println(distance);

  delay(100);

  }

 for(int angle=180;angle>=0;angle-=10){
      myservo.write(angle);
      delay(100);
    digitalWrite(trig,LOW);
  delayMicroseconds(2);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);

  long duration = pulseIn(echo,HIGH);

  long distance = (duration*0.034)/2;
  
  Serial.print(angle);
  Serial.print(",");
  Serial.println(distance);

  delay(100);

    }

}
