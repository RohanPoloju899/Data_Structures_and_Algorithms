//made a 5 bit counter using esp32
#define LED1 18
#define LED2 19
#define LED3 21
#define LED4 22
#define LED5 23

void setup(){
	pinMode(LED1,OUTPUT);
	pinMode(LED2,OUTPUT);
	pinMode(LED3,OUTPUT);
	pinMode(LED4,OUTPUT);
	pinMode(LED5,OUTPUT);
	Serial.begin(115200);
}

void loop(){
	for(int i=0;i<32;i++){
		digitalWrite(LED1,i&1);
		digitalWrite(LED2,(i>>1)&1);
		digitalWrite(LED3,(i>>2)&1);
		digitalWrite(LED4,(i>>3)&1);
		digitalWrite(LED5,(i>>4)&1);
		Serial.print("Binary: ");
		Serial.println(i,BIN);
		delay(1000);
	}
}
