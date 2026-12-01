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
	
//nfc+oled
/*
1. Wiring connections
PN532 to ESP32 (SPI mode)
PN532	ESP32
VCC	3.3V
GND	GND
SCK	GPIO 18
MISO	GPIO 19
MOSI	GPIO 23
SS / SDA	GPIO 5

Make sure your PN532 module is configured for SPI mode.

OLED to ESP32 (I2C mode)
OLED	ESP32
VCC	3.3V
GND	GND
SDA	GPIO 21
SCL	GPIO 22
*/


#include <SPI.h>
#include <Wire.h>
#include <Adafruit_PN532.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define PN532_SS 5

Adafruit_PN532 nfc(PN532_SS);

Adafruit_SH1106G display(128, 64, &Wire, -1);

void setup()
{
    Serial.begin(115200);

    // OLED initialization
    Wire.begin(21, 22);

    if (!display.begin(0x3C, true))
    {
        Serial.println("OLED not found");
        while (1);
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SH110X_WHITE);
    display.setCursor(0, 0);
    display.println("NFC Scanner");
    display.println("Initializing...");
    display.display();

    // NFC initialization
    SPI.begin(18, 19, 23, PN532_SS);

    nfc.begin();

    uint32_t version = nfc.getFirmwareVersion();

    if (!version)
    {
        Serial.println("PN532 not found");

        display.clearDisplay();
        display.setCursor(0, 0);
        display.println("PN532 Error!");
        display.display();

        while (1);
    }

    nfc.SAMConfig();

    Serial.println("NFC Ready");

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("NFC Ready");
    display.println("Scan your card");
    display.display();
}

void loop()
{
    uint8_t uid[7];
    uint8_t uidLength;

    bool success = nfc.readPassiveTargetID(
        PN532_MIFARE_ISO14443A,
        uid,
        &uidLength
    );

    if (success)
    {
        Serial.println("Card Detected!");

        Serial.print("UID: ");

        display.clearDisplay();
        display.setCursor(0, 0);
        display.println("Card Detected!");
        display.println();

        display.print("UID: ");

        for (uint8_t i = 0; i < uidLength; i++)
        {
            if (uid[i] < 0x10)
            {
                Serial.print("0");
                display.print("0");
            }

            Serial.print(uid[i], HEX);
            display.print(uid[i], HEX);

            if (i < uidLength - 1)
            {
                Serial.print(" ");
                display.print(" ");
            }
        }

        Serial.println();

        display.display();

        delay(1500);
    }
}
