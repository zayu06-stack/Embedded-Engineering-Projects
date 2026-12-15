#include <LiquidCrystal.h>

#define IR_RECEIVE_PIN 11
#include <TinyIRReceiver.hpp>

LiquidCrystal lcd(7, 6, 5, 4, 3, 2); 
int led1 = 9; 
int led2 = 10; 
int buzzer = 8; 
bool systemon = false; 
unsigned long previoustime = 0; 
int brightness = 50; 
bool mute = false;
 
 
enum command { 
  CMD_NONE, 
  CMD_POWER, 
  CMD_MODE1, 
  CMD_MODE2, 
  CMD_MODE3, 
  CMD_UP, 
  CMD_DOWN, 
  CMD_MUTE 
}; 
 
enum mode { 
  MODE1, 
  MODE2, 
  MODE3 
}; 
 
mode current_mode = MODE1; 
command current_cmd = CMD_NONE; 
 
void playsound(int frequency) { 
  if (!mute) { 
    tone(buzzer, frequency); 
  } else { 
    noTone(buzzer); 
  }
}

 void feedbackbeep(){
  tone(buzzer,500);
  delay(50);
  noTone(buzzer);
 }
 
void setup() { 
  Serial.begin(9600); 
  lcd.begin(16, 2); 
  pinMode(led1, OUTPUT); 
  pinMode(led2, OUTPUT); 
  pinMode(buzzer, OUTPUT);

  initPCIInterruptForTinyIRReceiver(); 
  
} 
 
void loop() { 

  if (TinyIRReceiverDecode()) { 

    uint8_t input = TinyIRReceiverData.Command;

    if (!(TinyIRReceiverData.Flags & IRDATA_FLAGS_IS_REPEAT)) {

      switch (input) { 

        case 0x09: 
          current_cmd = CMD_POWER; 
          break; 
 
        case 0x0C: 
          current_cmd = CMD_MODE1; 
          break; 
 
        case 0x18: 
          current_cmd = CMD_MODE2; 
          break; 
 
        case 0x5E: 
          current_cmd = CMD_MODE3; 
          break; 
 
        case 0x15: 
          current_cmd = CMD_UP; 
          break; 
 
        case 0x07: 
          current_cmd = CMD_DOWN; 
          break; 
 
        case 0x44: 
          current_cmd = CMD_MUTE; 
          break; 
      }
    }
  }
  
 
  switch (current_cmd) { 
 
    case CMD_NONE: 
      break; 

    case CMD_POWER: 
      feedbackbeep(); 
 
      systemon = !systemon; 

      if (systemon) { 
        Serial.println("System On"); 
      } else { 
        Serial.println("System Off"); 
      } 

      current_cmd = CMD_NONE; 
      break; 

    case CMD_MODE1: 
      feedbackbeep();  
      current_mode = MODE1; 
      brightness = 50; 
      current_cmd = CMD_NONE; 
      break; 

    case CMD_MODE2: 
      feedbackbeep();  
      current_mode = MODE2; 
      previoustime = millis(); 
      current_cmd = CMD_NONE; 
      break; 

    case CMD_MODE3: 
      feedbackbeep();  
      brightness = 255; 
      current_mode = MODE3; 
      current_cmd = CMD_NONE; 
      break; 
 
    case CMD_UP:
      feedbackbeep(); 

      if (current_mode != MODE2) {  
        brightness += 25;
       
        if (brightness > 255) { 
          brightness = 255; 
        } 
      }

      current_cmd = CMD_NONE; 
      break; 

    case CMD_DOWN:
      feedbackbeep(); 

      if (current_mode != MODE2) { 
        brightness -= 25; 

        if (brightness < 0) { 
          brightness = 0; 
        } 
      }

      current_cmd = CMD_NONE;
      break; 
 
    case CMD_MUTE: 
      feedbackbeep(); 
      mute = !mute; 
 
      current_cmd = CMD_NONE; 
      break; 
  } 
 
 
  if (systemon) { 

    switch (current_mode) { 

      case MODE1: 
 
        analogWrite(led1, brightness); 
        analogWrite(led2, brightness); 
        noTone(buzzer); 
        lcd.setCursor(0, 0);
        lcd.print("                ");
        lcd.setCursor(0,0); 
        lcd.print("Standby Mode1"); 
        break; 
 
      case MODE2: { 

        unsigned long currentime = millis(); 
        unsigned long elapsed = currentime - previoustime; 
        lcd.setCursor(0,0);
        lcd.print("                ");
        lcd.setCursor(0,0); 
        lcd.print("Mode 2:Flicker"); 

        if (elapsed < 200) { 
          analogWrite(led1, 100); 
          analogWrite(led2, 0); 
          playsound(500); 

        } else if (elapsed < 400) { 
          analogWrite(led1, 0); 
          analogWrite(led2, 100); 
          playsound(1000); 

        } else if (elapsed < 600) { 
          analogWrite(led1, 100); 
          analogWrite(led2, 0); 
          playsound(500); 

        } else if (elapsed < 800) { 
          analogWrite(led1, 0); 
          analogWrite(led2, 100); 
          playsound(1000); 

        } else { 
          previoustime = currentime; 
        } 

        break; 
      } 

      case MODE3:
        lcd.setCursor(0,0); 
        lcd.print("                 ");
        lcd.setCursor(0,0); 
        lcd.print("maximum mode"); 
 
        analogWrite(led1, brightness); 
        analogWrite(led2, brightness); 
        playsound(2000); 
        break; 
    } 

  } else { 
    lcd.setCursor(0,0);
    lcd.print("                    ");
    lcd.setCursor(0,0); 
    lcd.print("System Off"); 
    analogWrite(led1, 0); 
    analogWrite(led2, 0); 
    noTone(buzzer); 
  } 
}
