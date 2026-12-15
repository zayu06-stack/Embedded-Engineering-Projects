#include <SoftwareSerial.h>
SoftwareSerial bluetooth(2,3);

const int in1_motorleft = 8;
const int in2_motorleft = 9;
const int in3_motorright = 10;
const int in4_motorright = 11;

unsigned long lastcommandtime = 0;
const unsigned long timeout = 500;

void setup() {
  Serial.begin(9600);
  bluetooth.begin(9600);
  pinMode(in1_motorleft,OUTPUT);
  pinMode(in2_motorleft,OUTPUT);
  pinMode(in3_motorright,OUTPUT);
  pinMode(in4_motorright,OUTPUT);
   digitalWrite(in1_motorleft,LOW);
  digitalWrite(in2_motorleft,LOW);
  digitalWrite(in3_motorright,LOW);
  digitalWrite(in4_motorright,LOW);

}

void moveforward(){
  digitalWrite(in1_motorleft,HIGH);
  digitalWrite(in2_motorleft,LOW);
  digitalWrite(in3_motorright,HIGH);
  digitalWrite(in4_motorright,LOW);
  
}


void reverse(){
  digitalWrite(in1_motorleft,LOW);
  digitalWrite(in2_motorleft,HIGH);
  digitalWrite(in3_motorright,LOW);
  digitalWrite(in4_motorright,HIGH);
  
}


void brake(){
  digitalWrite(in1_motorleft,LOW);
  digitalWrite(in2_motorleft,LOW);
  digitalWrite(in3_motorright,LOW);
  digitalWrite(in4_motorright,LOW);
  
}

void turnleft(){
   digitalWrite(in1_motorleft,HIGH);
  digitalWrite(in2_motorleft,LOW);
  digitalWrite(in3_motorright,LOW);
  digitalWrite(in4_motorright,HIGH);
  }

void turnright(){
   digitalWrite(in1_motorleft,LOW);
  digitalWrite(in2_motorleft,HIGH);
  digitalWrite(in3_motorright,HIGH);
  digitalWrite(in4_motorright,LOW);
    
}

void loop() {

  
  if(bluetooth.available()>0){
    char command = bluetooth.read();
    Serial.println((int)command);
    switch(command){
   
    
      case 'F':
         lastcommandtime = millis();
        moveforward();
       
      break;

      case 'Z':
         lastcommandtime = millis();
        reverse();
      break;

      case 'P':
        
       brake();
       break;

      case 'L':
        lastcommandtime = millis();
       turnleft();
      break;

      case 'R':
        lastcommandtime = millis();
       turnright();
       break;


    case '\r':
case '\n':
  break;

default:
  brake();
  break;
    }

   
    }

     if(millis()-lastcommandtime>timeout){
      brake();
  }

 
}
