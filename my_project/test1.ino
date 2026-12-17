//detects uid which is valid one
#include <Wire.h>
#include <Adafruit_PN532.h>
#include <cstring>

#define PN532_IRQ 4

Adafruit_PN532 nfc(PN532_IRQ,-1,&Wire);

struct student{
    uint8_t uid[7];
    int unique_id;
    bool valid;
    int counter;
};

student students[4]={
    {{0x5A, 0x14, 0x37, 0x96, 0x09, 0x41, 0x89}, 101, true, 0},
    {{0x5A, 0xD4, 0x3B, 0x99, 0x09, 0x41, 0x89}, 102, true, 0},
    {{0x5A, 0xF4, 0x1A, 0x93, 0x09, 0x41, 0x89}, 103, true, 0},
    {{0x5A, 0xE4, 0x0C, 0x96, 0x09, 0x41, 0x89}, 104, true, 0}
};
    
void setup(){
    Serial.begin(115200);
    Wire.begin(21,22);
    nfc.begin();
    nfc.SAMConfig();
    /*uint32_t version=nfc.getFirmwareVersion();
    Serial.println(version);*/
}

void loop(){
    uint8_t scanned_uid[7];
    uint8_t uidLength;
    bool success = nfc.readPassiveTargetID(
        PN532_MIFARE_ISO14443A,
        scanned_uid,
        &uidLength,
        1000
    );
    if(success){
        /*Serial.println("Card detected.");
        Serial.print("UID: ");
        for(int i=0;i<uidLength;i++){
            if(uid[i]<0x10){
                Serial.print("0");
            }
            Serial.print(uid[i],HEX);
            Serial.print(" ");
        }
        Serial.println();*/
        bool found=false;
        for(int i=0;i<4;i++){
            if(memcmp(scanned_uid,students[i].uid,7)==0){
                Serial.print("Welcome Student:");
                Serial.println(students[i].unique_id);
                found=true;
                break;
            }
            
        }
        if(!found){
                Serial.println("invalid card");
        }
    }
    delay(1000);
}



