//basic version just displays uid

#include <Wire.h>
#include <Adafruit_PN532.h>

#define PN532_IRQ 4

Adafruit_PN532 nfc(PN532_IRQ,-1,&Wire);

void setup(){
    Serial.begin(115200);
    Wire.begin(21,22);
    nfc.begin();
    nfc.SAMConfig();
    uint32_t version=nfc.getFirmwareVersion();
    Serial.println(version);
}

void loop(){
    uint8_t uid[7];
    uint8_t uidLength;
    bool success = nfc.readPassiveTargetID(
        PN532_MIFARE_ISO14443A,
        uid,
        &uidLength,
        1000
    );
    if(success){
        Serial.println("Card detected.");
        Serial.print("UID: ");
        for(int i=0;i<uidLength;i++){
            if(uid[i]<0x10){
                Serial.print("0");
            }
            Serial.print(uid[i],HEX);
            Serial.print(" ");
        }
        Serial.println();
    }
    delay(1000);
}




