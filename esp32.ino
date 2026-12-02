//led toggle using button
/*
Component	ESP32
Button terminal 1	GPIO 25
Button terminal 2	GND
LED long leg (+)	GPIO 18 through 220Ω resistor
LED short leg (−)	GND
*/

#define BTN 4
#define LED 5

int ledState=LOW;
int lastButtonState=HIGH;

void setup(){
	pinMode(BTN,INPUT_PULLUP);
	pinMode(LED,OUTPUT);
	Serial.begin(115200);
}

void loop(){
	int buttonState=digitalRead(BTN);
	if(buttonState==LOW && lastButtonState==HIGH){
		ledState=!ledState;
		digitalWrite(LED,ledState);
		
		Serial.println(ledState?"LED ON":"LED OFF");
		delay(50);
	}
	lastButtonState=buttonState;
}


//oled + led + button
/*
	OLED connections
OLED	ESP32
VCC	3.3V
GND	GND
SDA	GPIO 21
SCL	GPIO 22
	Component	ESP32
Button terminal 1	GPIO 25
Button terminal 2	GND
LED long leg (+)	GPIO 18 through 220Ω resistor
LED short leg (−)	GND
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define BTN 4
#define LED 5
#define SDA 21
#define SCL 22

Adafruit_SH1106G display(128,64,&Wire,-1);

int ledState=LOW;
int lastButtonState=HIGH;

void setup(){
	pinMode(BTN,INPUT_PULLUP);
	pinMode(LED,OUTPUT);
	
	Serial.begin(115200);
	Wire.begin(SDA,SCL);
	
	display.begin(0x3C,true);
	display.clearDisplay();
	
	display.setTextSize(1);
	display.setTextColor(SH110X_WHITE);
	display.setCursor(0,0);
	display.println("ESP32 Ready");
	display.display();
}

void loop(){
	int buttonState=digitalRead(BTN);
	if(buttonState==LOW && lastButtonState==HIGH){
		ledState=!ledState;
		digitalWrite(LED,ledState);
		display.clearDisplay();
		display.setCursor(0,0);
		if(ledState==HIGH){
			Serial.println("LED ON");
			display.println("LED ON");
		}
		else{
			Serial.println("LED OFF");
			display.println("LED OFF");
		}
		display.display();
		delay(300);
	}
	lastButtonState=buttonState;
}

//nfc+oled - i2c
/*
PN532 V3	ESP32
SDA	GPIO 21
SCL	GPIO 22
IRQ	GPIO 4
RSTO	Not connected
VCC	3.3V*
GND	GND

OLED	ESP32
SDA	GPIO 21
SCL	GPIO 22
VCC	3.3V
GND	GND
*/

#include <Wire.h>
#include <Adafruit_PN532.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <string.h>

#define SDA_PIN 21
#define SCL_PIN 22
#define PN532_IRQ 4

// No external reset input connected
Adafruit_PN532 nfc(PN532_IRQ, -1, &Wire);

Adafruit_SH1106G display(128, 64, &Wire, -1);

const char* studentNames[] = {
    "Student 1",
    "Student 2",
    "Student 3",
    "Student 4"
};

const uint8_t cardUIDs[4][7] = {
    {0x5A, 0x14, 0x37, 0x96, 0x09, 0x41, 0x89},
    {0x5A, 0xD4, 0x3B, 0x99, 0x09, 0x41, 0x89},
    {0x5A, 0xF4, 0x1A, 0x93, 0x09, 0x41, 0x89},
    {0x5A, 0xE4, 0x0C, 0x96, 0x09, 0x41, 0x89}
};

void setup()
{
    Serial.begin(115200);

    Wire.begin(SDA_PIN, SCL_PIN);

    display.begin(0x3C, true);
    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SH110X_WHITE);
    display.setCursor(0, 0);
    display.println("Initializing...");
    display.display();

    nfc.begin();

    if (!nfc.getFirmwareVersion())
    {
        Serial.println("PN532 not found!");

        display.clearDisplay();
        display.setCursor(0, 0);
        display.println("PN532 Error!");
        display.display();

        while (1);
    }

    nfc.SAMConfig();

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("NFC Ready");
    display.println("Scan your card");
    display.display();

    Serial.println("NFC Ready");
}

void loop()
{
    uint8_t uid[7];
    uint8_t uidLength;

    if (nfc.readPassiveTargetID(
        PN532_MIFARE_ISO14443A,
        uid,
        &uidLength,
        1000))
    {
        int student = -1;

        if (uidLength == 7)
        {
            for (int i = 0; i < 4; i++)
            {
                if (memcmp(uid, cardUIDs[i], 7) == 0)
                {
                    student = i;
                    break;
                }
            }
        }

        Serial.print("UID: ");

        for (int i = 0; i < uidLength; i++)
        {
            if (uid[i] < 0x10)
                Serial.print("0");

            Serial.print(uid[i], HEX);
            Serial.print(" ");
        }

        Serial.println();

        display.clearDisplay();
        display.setCursor(0, 0);

        if (student >= 0)
        {
            Serial.println(studentNames[student]);

            display.println("Card Recognized");
            display.println();
            display.print("Welcome ");
            display.println(studentNames[student]);
        }
        else
        {
            Serial.println("Unknown Card");

            display.println("Unknown Card");
            display.println();
            display.println("Access Denied");
        }

        display.display();

        delay(1500);
    }
}


