#include <Wire.h>

void setup(){
	Wire.begin(21,22);
	
}
void loop(){
	Wire.beginTransmission(0x3C);
	Wire.write(val);
	Wire.endTransmission();
	val++;
	if(val==64){
		val=0;
	}
	delay(500);
}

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

