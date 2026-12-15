
#include <Servo.h>
int trig = 9;
int echo = 10;
Servo myservo;
int laser = 8;

void setup() {
 myservo.attach(11);
 pinMode(trig,OUTPUT);
 pinMode(echo,INPUT);
 pinMode(laser,OUTPUT);
 Serial.begin(9600);

}

void loop() {
  
int closest_distance = 999;
int closest_angle = 90;
digitalWrite(laser,LOW);
 for(int angle = 0;angle<=180;angle++){
  myservo.write(angle);
  delay(20);
  digitalWrite(trig,LOW);
  delayMicroseconds(2);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);

   long duration = pulseIn(echo,HIGH);
  long distance = duration*0.034/2;
  Serial.print(angle);
Serial.print(",");
Serial.println(distance);


  if(distance>0&&distance<=30&&distance<closest_distance){
  closest_distance = distance;
  closest_angle = angle;
}
 }

 for(int angle = 180;angle>=0;angle--){
  myservo.write(angle);
  delay(20);
  digitalWrite(trig,LOW);
  delayMicroseconds(2);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);

  long duration = pulseIn(echo,HIGH);
  long distance = duration*0.034/2;
  Serial.print(angle);
Serial.print(",");
Serial.println(distance);


  if(distance>0&&distance<=30&&distance<closest_distance){
  closest_distance = distance;
  closest_angle = angle;
  
 }
 }

 if (closest_distance <= 30) {

    Serial.print("LOCK:");
    Serial.print(closest_angle);
    Serial.print(",");
    Serial.println(closest_distance);

    myservo.write(closest_angle);
    digitalWrite(laser,HIGH);

    delay(10000);
}
  
 

}
