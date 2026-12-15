#include <LiquidCrystal.h>;
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
int led1 = 9;
int led2 = 12;
int buzzer = 11;
int button = 8;
int pot = A0;
int lastbuttonstate = HIGH;
unsigned long statestarttime = 0;


enum systemstate {
  STANDBY,
  STARTING,
  ONLINE,
  SHUTTING_DOWN
};

systemstate currentstate = STANDBY;

void setup() {
  lcd.begin(16, 2);
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(button, INPUT_PULLUP);

}

void loop() {
int  buttonstate = digitalRead(button);
  
  if (buttonstate == LOW && lastbuttonstate == HIGH) {
    if (currentstate == STANDBY) {
      currentstate = STARTING;
      statestarttime = millis();
    } else if (currentstate == ONLINE) {
      currentstate = SHUTTING_DOWN;
      statestarttime = millis();
    }
  }
  lastbuttonstate = buttonstate;
  unsigned long elapsed = millis()-statestarttime;

  switch (currentstate) {
    case STANDBY:
    lcd.print("                ");
    lcd.setCursor(0,0);
    lcd.print("Standby");
    analogWrite(led1,0);
    digitalWrite(led2,LOW);
    noTone(buzzer);
      break;

    case STARTING:
    if(elapsed<1000){
      lcd.setCursor(0,0);
      lcd.print("Initialising");
    }
    else if(elapsed<1300){
        analogWrite(led1,255);
        tone(buzzer,500);
      }
        else if(elapsed<2000){
          digitalWrite(led2,HIGH);
          tone(buzzer,1000);
        } else{
          noTone(buzzer);
          currentstate = ONLINE;
      
    }
      break;

    case ONLINE:{
    int potv = analogRead(pot);
    lcd.setCursor(0,0);
    lcd.print("Power=");
    int power = map(potv,0,1023,0,100);
    int brightness = map(potv,0,1023,0,255);
    lcd.print(power);
    lcd.print("%");
    lcd.print("               ");
    analogWrite(led1,brightness);
    digitalWrite(led2,HIGH);
    }
    
    
      break;

    case SHUTTING_DOWN:
    lcd.setCursor(0,0);
    lcd.print("SHUTTING DOWN");
    if(elapsed<500){
      tone(buzzer,1000);
      analogWrite(led1,50);
    }else if(elapsed<750){
      digitalWrite(led2,LOW);
      analogWrite(led1,25);
    }else if(elapsed<1000){
      tone(buzzer,500);
      analogWrite(led1,10);
      digitalWrite(led2,HIGH);
    }else{
      currentstate = STANDBY;
    }
      break;
  }



}
