#include<SPI.h>
#include<MFRC522.h>
#define SSpin 10
#define RSTpin 9
MFRC522 rfid(SSpin,RSTpin);
byte authoriseduid[4] = {0x99, 0x61, 0xA8, 0xE3};

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  rfid.PCD_DumpVersionToSerial();

}

void loop() {
  if(rfid.PICC_IsNewCardPresent()&&rfid.PICC_ReadCardSerial()){
    if(rfid.uid.size!=4){
      Serial.print("UID Size Invalid");
    }
    if(rfid.uid.size==4){
    for(int i=0;i<rfid.uid.size;i++){
      
    }
   
  

  bool match = true;
    for(int i=0;i<4;i++){
      if(authoriseduid[i]==rfid.uid.uidByte[i]){
        
       }else{
        match = false;
       
       }
       
      
  }
   if(match){
        Serial.print("access granted");
          for(int i=0;i<rfid.uid.size;i++){
        Serial.print(" ");
        Serial.print(rfid.uid.uidByte[i],HEX);}
        Serial.println();
       }else{
       
         Serial.print("Access Denied");
        Serial.println();
       }
      
       } 
       }
rfid.PICC_HaltA();
rfid.PCD_StopCrypto1();

  

}
  
