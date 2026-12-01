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
	

