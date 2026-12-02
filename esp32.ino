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

//
/*brute force...........................................................................
.................................................................................*/

#include <Wire.h>
#include <Adafruit_PN532.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <Preferences.h>
#include <mbedtls/md.h>
#include <string.h>

// ---------------- PIN CONFIGURATION ----------------

#define SDA_PIN 21
#define SCL_PIN 22
#define PN532_IRQ 4
#define BUTTON_PIN 25

Adafruit_PN532 nfc(PN532_IRQ, -1, &Wire);
Adafruit_SH1106G display(128, 64, &Wire, -1);

Preferences prefs;

// ---------------- REGISTERED CARDS ----------------

const uint8_t cardUIDs[4][7] = {
    {0x5A, 0x14, 0x37, 0x96, 0x09, 0x41, 0x89},
    {0x5A, 0xD4, 0x3B, 0x99, 0x09, 0x41, 0x89},
    {0x5A, 0xF4, 0x1A, 0x93, 0x09, 0x41, 0x89},
    {0x5A, 0xE4, 0x0C, 0x96, 0x09, 0x41, 0x89}
};

const char* studentNames[] = {
    "Student 1",
    "Student 2",
    "Student 3",
    "Student 4"
};

// ---------------- SECURITY SETTINGS ----------------

// Replace this with your own randomly generated secret.
// Keep the same key across firmware updates if you
// want previously stored hashes to remain comparable.
const char HMAC_KEY[] =
    "NFC_Project_Key_Change_This_32B";

#define TAP_WINDOW       10000UL
#define WARNING_WINDOW   5000UL
#define MAX_TAPS         3
#define BLOCK_TIME       30000UL

// ---------------- LOCAL ACCESS LOGS ----------------

#define MAX_LOGS 20

struct LogEntry
{
    char uidHash[65];
    char event[20];
    uint32_t sequence;
};

LogEntry logs[MAX_LOGS];

uint8_t logHead = 0;
uint8_t logCount = 0;
uint32_t logSequence = 0;

// ---------------- REPEATED TAP TRACKING ----------------

char lastTapHash[65] = "";
char blockedHash[65] = "";

uint32_t tapWindowStart = 0;
uint32_t blockedUntil = 0;

int tapCount = 0;

// ---------------- BUTTON CONTROL ----------------

const uint32_t DEBOUNCE_MS = 35;
const uint32_t DOUBLE_PRESS_MS = 400;

bool lastButtonReading = HIGH;
bool stableButtonState = HIGH;
bool singlePressPending = false;

uint32_t lastDebounceTime = 0;
uint32_t singlePressTime = 0;

// ---------------- DISPLAY FUNCTION ----------------

void showMessage(
    const char* line1,
    const char* line2,
    const char* line3 = "")
{
    display.clearDisplay();
    display.setCursor(0, 0);

    display.println(line1);
    display.println();
    display.println(line2);

    if (strlen(line3) > 0)
        display.println(line3);

    display.display();
}

// ---------------- HMAC SHA256 ----------------

void generateHash(
    const uint8_t* uid,
    uint8_t uidLength,
    char* output)
{
    uint8_t digest[32];

    const mbedtls_md_info_t* info =
        mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);

    if (info == NULL ||
        mbedtls_md_hmac(
            info,
            (const unsigned char*)HMAC_KEY,
            strlen(HMAC_KEY),
            uid,
            uidLength,
            digest) != 0)
    {
        output[0] = '\0';
        return;
    }

    for (int i = 0; i < 32; i++)
    {
        sprintf(output + (i * 2), "%02X", digest[i]);
    }

    output[64] = '\0';
}

// ---------------- SAVE ACCESS LOG ----------------

void addLog(const char* hash, const char* event)
{
    strncpy(logs[logHead].uidHash, hash, 64);
    logs[logHead].uidHash[64] = '\0';

    strncpy(logs[logHead].event, event, 19);
    logs[logHead].event[19] = '\0';

    logs[logHead].sequence = ++logSequence;

    logHead = (logHead + 1) % MAX_LOGS;

    if (logCount < MAX_LOGS)
        logCount++;

    prefs.putBytes("logs", logs, sizeof(logs));
    prefs.putUChar("head", logHead);
    prefs.putUChar("count", logCount);
    prefs.putUInt("sequence", logSequence);
}

// ---------------- DISPLAY ACCESS LOGS ----------------

void showLogs()
{
    int authorized = 0;
    int denied = 0;
    int blocked = 0;

    for (int i = 0; i < logCount; i++)
    {
        if (strcmp(logs[i].event, "AUTHORIZED") == 0)
            authorized++;

        else if (strcmp(logs[i].event, "DENIED") == 0)
            denied++;

        else if (strcmp(logs[i].event, "RATE_BLOCK") == 0)
            blocked++;
    }

    display.clearDisplay();
    display.setCursor(0, 0);

    display.println("ACCESS LOGS");
    display.println("----------------");

    display.print("Authorized: ");
    display.println(authorized);

    display.print("Denied: ");
    display.println(denied);

    display.print("Blocked: ");
    display.println(blocked);

    display.print("Total logs: ");
    display.println(logCount);

    if (logCount > 0)
    {
        uint8_t latest =
            (logHead + MAX_LOGS - 1) % MAX_LOGS;

        display.println();
        display.print("Last: ");
        display.println(logs[latest].event);

        display.print("Hash: ");
        for (int i = 0; i < 12; i++)
            display.print(logs[latest].uidHash[i]);
    }

    display.display();

    Serial.println("\n--- ACCESS LOGS ---");

    for (int i = 0; i < logCount; i++)
    {
        int index =
            (logHead + MAX_LOGS - logCount + i)
            % MAX_LOGS;

        Serial.print("#");
        Serial.print(logs[index].sequence);

        Serial.print(" ");
        Serial.print(logs[index].event);

        Serial.print(" HASH: ");
        Serial.println(logs[index].uidHash);
    }

    delay(3000);

    showMessage("NFC READY", "Scan your card");
}

// ---------------- RESET LOGS ----------------

void resetLogs()
{
    memset(logs, 0, sizeof(logs));

    logHead = 0;
    logCount = 0;
    logSequence = 0;

    prefs.remove("logs");
    prefs.remove("head");
    prefs.remove("count");
    prefs.remove("sequence");

    tapCount = 0;
    lastTapHash[0] = '\0';
    blockedHash[0] = '\0';
    blockedUntil = 0;

    Serial.println("Access logs reset!");

    showMessage("LOGS RESET", "Data cleared");

    delay(1500);

    showMessage("NFC READY", "Scan your card");
}

// ---------------- BUTTON HANDLING ----------------

void handleButton()
{
    bool reading = digitalRead(BUTTON_PIN);

    if (reading != lastButtonReading)
    {
        lastDebounceTime = millis();
        lastButtonReading = reading;
    }

    if ((millis() - lastDebounceTime) > DEBOUNCE_MS)
    {
        if (reading != stableButtonState)
        {
            stableButtonState = reading;

            if (stableButtonState == LOW)
            {
                uint32_t now = millis();

                if (singlePressPending &&
                    now - singlePressTime <= DOUBLE_PRESS_MS)
                {
                    singlePressPending = false;
                    resetLogs();
                }
                else
                {
                    singlePressPending = true;
                    singlePressTime = now;
                }
            }
        }
    }

    if (singlePressPending &&
        millis() - singlePressTime > DOUBLE_PRESS_MS)
    {
        singlePressPending = false;
        showLogs();
    }
}

// ---------------- CARD AUTHENTICATION ----------------

void processCard(uint8_t* uid, uint8_t uidLength)
{
    char hash[65];

    generateHash(uid, uidLength, hash);

    if (hash[0] == '\0')
    {
        showMessage("HASH ERROR", "Authentication stopped");
        return;
    }

    uint32_t now = millis();

    // Check existing temporary block

    if (strcmp(hash, blockedHash) == 0 &&
        now < blockedUntil)
    {
        addLog(hash, "BLOCKED");

        showMessage(
            "Exceeded limit",
            "Permission Denied",
            "Wait 30 seconds");

        return;
    }

    // Check repeated taps

    if (strcmp(hash, lastTapHash) == 0 &&
        now - tapWindowStart <= TAP_WINDOW)
    {
        tapCount++;
    }
    else
    {
        strcpy(lastTapHash, hash);
        tapWindowStart = now;
        tapCount = 1;
    }

    if (tapCount == 2)
    {
        addLog(hash, "MULTI_TAP");

        if (now - tapWindowStart <= WARNING_WINDOW)
        {
            showMessage(
                "Multiple taps!",
                "Permission Denied");
        }
        else
        {
            showMessage(
                "Repeated tap!",
                "Permission Denied");
        }

        Serial.println("Repeated tap detected");
        return;
    }

    if (tapCount >= MAX_TAPS)
    {
        strcpy(blockedHash, hash);
        blockedUntil = now + BLOCK_TIME;

        addLog(hash, "RATE_BLOCK");

        showMessage(
            "Exceeded limit",
            "Permission Denied",
            "Blocked 30 seconds");

        Serial.println("Card temporarily blocked");
        return;
    }

    // Check authorized UID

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

    if (student >= 0)
    {
        addLog(hash, "AUTHORIZED");

        Serial.print("Authorized: ");
        Serial.println(studentNames[student]);

        showMessage(
            "Card Recognized",
            "Access Granted",
            studentNames[student]);
    }
    else
    {
        addLog(hash, "DENIED");

        Serial.println("Unknown Card");

        showMessage(
            "Unknown Card",
            "Access Denied");
    }
}

// ---------------- WAIT FOR CARD REMOVAL ----------------

void waitForCardRemoval()
{
    uint8_t tempUID[10];
    uint8_t tempLength;

    uint32_t noCardSince = 0;

    while (true)
    {
        handleButton();

        bool found = nfc.readPassiveTargetID(
            PN532_MIFARE_ISO14443A,
            tempUID,
            &tempLength,
            100);

        if (found)
        {
            noCardSince = 0;
        }
        else
        {
            if (noCardSince == 0)
                noCardSince = millis();

            if (millis() - noCardSince >= 400)
                break;
        }
    }
}

// ---------------- SETUP ----------------

void setup()
{
    Serial.begin(115200);

    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Wire.begin(SDA_PIN, SCL_PIN);

    display.begin(0x3C, true);
    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SH110X_WHITE);

    showMessage("Initializing...", "Please wait");

    // Load persistent logs

    prefs.begin("nfcsec", false);

    memset(logs, 0, sizeof(logs));

    if (prefs.getBytesLength("logs") == sizeof(logs))
    {
        prefs.getBytes("logs", logs, sizeof(logs));
    }

    logHead = prefs.getUChar("head", 0);
    logCount = prefs.getUChar("count", 0);
    logSequence = prefs.getUInt("sequence", 0);

    if (logHead >= MAX_LOGS)
        logHead = 0;

    if (logCount > MAX_LOGS)
        logCount = MAX_LOGS;

    // Initialize PN532

    nfc.begin();

    if (!nfc.getFirmwareVersion())
    {
        Serial.println("PN532 not found!");

        showMessage("PN532 ERROR", "Check connections");

        while (1)
            delay(100);
    }

    nfc.SAMConfig();

    Serial.println("NFC security system ready");

    showMessage("NFC READY", "Scan your card");
}

// ---------------- MAIN LOOP ----------------

void loop()
{
    handleButton();

    uint8_t uid[10];
    uint8_t uidLength = 0;

    if (nfc.readPassiveTargetID(
        PN532_MIFARE_ISO14443A,
        uid,
        &uidLength,
        100))
    {
        Serial.print("Card detected. UID: ");

        for (int i = 0; i < uidLength; i++)
        {
            if (uid[i] < 0x10)
                Serial.print("0");

            Serial.print(uid[i], HEX);
            Serial.print(" ");
        }

        Serial.println();

        processCard(uid, uidLength);

        // Require physical card removal
        waitForCardRemoval();

        showMessage("NFC READY", "Scan your card");
    }
}

..............................................................................................
	card add + remove
	
#include <Wire.h>
#include <Adafruit_PN532.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <Preferences.h>
#include <mbedtls/md.h>
#include <string.h>
#include <stdio.h>

// ---------------- PIN CONFIGURATION ----------------

#define SDA_PIN 21
#define SCL_PIN 22
#define PN532_IRQ 4
#define BUTTON_PIN 25

Adafruit_PN532 nfc(PN532_IRQ, -1, &Wire);
Adafruit_SH1106G display(128, 64, &Wire, -1);

Preferences prefs;

// ---------------- REGISTERED CARDS ----------------

#define MAX_CARDS 10
#define UID_LENGTH 7

uint8_t cardUIDs[MAX_CARDS][UID_LENGTH] = {
    {0x5A, 0x14, 0x37, 0x96, 0x09, 0x41, 0x89},
    {0x5A, 0xD4, 0x3B, 0x99, 0x09, 0x41, 0x89},
    {0x5A, 0xF4, 0x1A, 0x93, 0x09, 0x41, 0x89},
    {0x5A, 0xE4, 0x0C, 0x96, 0x09, 0x41, 0x89}
};

char studentNames[MAX_CARDS][20] = {
    "Student 1",
    "Student 2",
    "Student 3",
    "Student 4"
};

uint8_t registeredCount = 4;

// ---------------- SECURITY SETTINGS ----------------

const char HMAC_KEY[] = "NFC_Project_Key_Change_This_32B";

#define TAP_WINDOW       10000UL
#define WARNING_WINDOW   5000UL
#define MAX_TAPS         3
#define BLOCK_TIME       30000UL

// ---------------- ACCESS LOGS ----------------

#define MAX_LOGS 20

struct LogEntry
{
    char uidHash[65];
    char event[20];
    uint32_t sequence;
};

LogEntry logs[MAX_LOGS];

uint8_t logHead = 0;
uint8_t logCount = 0;
uint32_t logSequence = 0;

// ---------------- REPEATED TAP TRACKING ----------------

char lastTapHash[65] = "";
char blockedHash[65] = "";

uint32_t tapWindowStart = 0;
uint32_t blockedUntil = 0;

int tapCount = 0;

// ---------------- BUTTON SETTINGS ----------------

const uint32_t DEBOUNCE_MS = 35;
const uint32_t CLICK_GAP_MS = 500;

bool lastButtonReading = HIGH;
bool stableButtonState = HIGH;

uint32_t lastDebounceTime = 0;
uint32_t lastClickTime = 0;

uint8_t clickCount = 0;

// ---------------- CARD MANAGEMENT ----------------

uint8_t enrollmentMode = 0;
// 0 = normal
// 1 = add card
// 2 = remove card

uint32_t enrollmentStart = 0;

#define ENROLLMENT_TIMEOUT 15000UL

// ---------------- DISPLAY ----------------

void showMessage(
    const char* line1,
    const char* line2,
    const char* line3 = "")
{
    display.clearDisplay();
    display.setCursor(0, 0);

    display.println(line1);
    display.println();
    display.println(line2);

    if (strlen(line3) > 0)
        display.println(line3);

    display.display();
}

// ---------------- HMAC SHA256 ----------------

void generateHash(
    const uint8_t* uid,
    uint8_t uidLength,
    char* output)
{
    uint8_t digest[32];

    const mbedtls_md_info_t* info =
        mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);

    if (info == NULL ||
        mbedtls_md_hmac(
            info,
            (const unsigned char*)HMAC_KEY,
            strlen(HMAC_KEY),
            uid,
            uidLength,
            digest) != 0)
    {
        output[0] = '\0';
        return;
    }

    for (int i = 0; i < 32; i++)
    {
        sprintf(output + (i * 2), "%02X", digest[i]);
    }

    output[64] = '\0';
}

// ---------------- SAVE CARD DATABASE ----------------

void saveCards()
{
    prefs.putBytes("uids", cardUIDs, sizeof(cardUIDs));
    prefs.putBytes("names", studentNames, sizeof(studentNames));
    prefs.putUChar("cardCount", registeredCount);
}

// ---------------- LOAD CARD DATABASE ----------------

void loadCards()
{
    bool validData =
        prefs.getBytesLength("uids") == sizeof(cardUIDs) &&
        prefs.getBytesLength("names") == sizeof(studentNames) &&
        prefs.getUChar("cardCount", 255) <= MAX_CARDS;

    if (validData)
    {
        size_t uidBytes =
            prefs.getBytes("uids", cardUIDs, sizeof(cardUIDs));

        size_t nameBytes =
            prefs.getBytes("names", studentNames, sizeof(studentNames));

        if (uidBytes == sizeof(cardUIDs) &&
            nameBytes == sizeof(studentNames))
        {
            registeredCount = prefs.getUChar("cardCount", 4);

            Serial.println("Card database loaded");
            return;
        }
    }

    // First boot or invalid saved database:
    // retain the four default cards and save them.

    registeredCount = 4;
    saveCards();

    Serial.println("Default cards saved");
}

// ---------------- FIND REGISTERED CARD ----------------

int findRegisteredCard(uint8_t* uid)
{
    for (int i = 0; i < registeredCount; i++)
    {
        if (memcmp(uid, cardUIDs[i], UID_LENGTH) == 0)
            return i;
    }

    return -1;
}

// ---------------- ACCESS LOG STORAGE ----------------

void addLog(const char* hash, const char* event)
{
    strncpy(logs[logHead].uidHash, hash, 64);
    logs[logHead].uidHash[64] = '\0';

    strncpy(logs[logHead].event, event, 19);
    logs[logHead].event[19] = '\0';

    logs[logHead].sequence = ++logSequence;

    logHead = (logHead + 1) % MAX_LOGS;

    if (logCount < MAX_LOGS)
        logCount++;

    prefs.putBytes("logs", logs, sizeof(logs));
    prefs.putUChar("head", logHead);
    prefs.putUChar("count", logCount);
    prefs.putUInt("sequence", logSequence);
}

// ---------------- DISPLAY ACCESS LOGS ----------------

void showLogs()
{
    int authorized = 0;
    int denied = 0;
    int blocked = 0;

    for (int i = 0; i < logCount; i++)
    {
        if (strcmp(logs[i].event, "AUTHORIZED") == 0)
            authorized++;

        else if (strcmp(logs[i].event, "DENIED") == 0)
            denied++;

        else if (strcmp(logs[i].event, "RATE_BLOCK") == 0)
            blocked++;
    }

    display.clearDisplay();
    display.setCursor(0, 0);

    display.println("ACCESS LOGS");
    display.println("----------------");

    display.print("Authorized: ");
    display.println(authorized);

    display.print("Denied: ");
    display.println(denied);

    display.print("Blocked: ");
    display.println(blocked);

    display.print("Total logs: ");
    display.println(logCount);

    if (logCount > 0)
    {
        uint8_t latest =
            (logHead + MAX_LOGS - 1) % MAX_LOGS;

        display.println();
        display.print("Last: ");
        display.println(logs[latest].event);

        display.print("Hash: ");

        for (int i = 0; i < 12; i++)
            display.print(logs[latest].uidHash[i]);
    }

    display.display();

    Serial.println("\n--- ACCESS LOGS ---");

    for (int i = 0; i < logCount; i++)
    {
        int index =
            (logHead + MAX_LOGS - logCount + i)
            % MAX_LOGS;

        Serial.print("#");
        Serial.print(logs[index].sequence);

        Serial.print(" ");
        Serial.print(logs[index].event);

        Serial.print(" HASH: ");
        Serial.println(logs[index].uidHash);
    }

    delay(3000);

    showMessage("NFC READY", "Scan your card");
}

// ---------------- RESET TAP TRACKING ----------------

void resetTapTracking()
{
    tapCount = 0;
    lastTapHash[0] = '\0';
    blockedHash[0] = '\0';
    tapWindowStart = 0;
    blockedUntil = 0;
}

// ---------------- CARD REGISTRATION / REMOVAL ----------------

void manageCard(uint8_t* uid, uint8_t uidLength)
{
    if (uidLength != UID_LENGTH)
    {
        showMessage("Unsupported UID", "7-byte cards only");
        return;
    }

    char hash[65];
    generateHash(uid, uidLength, hash);

    if (hash[0] == '\0')
    {
        showMessage("HASH ERROR", "Operation stopped");
        return;
    }

    int existingCard = findRegisteredCard(uid);

    // ADD CARD

    if (enrollmentMode == 1)
    {
        if (existingCard >= 0)
        {
            showMessage("Already Registered", "No changes made");
            return;
        }

        if (registeredCount >= MAX_CARDS)
        {
            showMessage("Storage Full", "Cannot add card");
            return;
        }

        int newIndex = registeredCount;

        memcpy(cardUIDs[newIndex], uid, UID_LENGTH);

        snprintf(
            studentNames[newIndex],
            sizeof(studentNames[newIndex]),
            "Card %d",
            newIndex + 1
        );

        registeredCount++;

        saveCards();

        addLog(hash, "CARD_ADDED");

        Serial.println("New card registered");

        showMessage(
            "CARD ADDED",
            "Registration successful",
            studentNames[newIndex]
        );
    }

    // REMOVE CARD

    else if (enrollmentMode == 2)
    {
        if (existingCard < 0)
        {
            showMessage("Card Not Found", "No changes made");
            return;
        }

        for (int i = existingCard; i < registeredCount - 1; i++)
        {
            memcpy(
                cardUIDs[i],
                cardUIDs[i + 1],
                UID_LENGTH
            );

            strcpy(
                studentNames[i],
                studentNames[i + 1]
            );
        }

        registeredCount--;

        memset(cardUIDs[registeredCount], 0, UID_LENGTH);
        memset(studentNames[registeredCount], 0, 20);

        saveCards();

        addLog(hash, "CARD_REMOVED");

        Serial.println("Card removed");

        showMessage(
            "CARD REMOVED",
            "Access revoked"
        );
    }
}

// ---------------- BUTTON ACTION ----------------

void executeButtonAction()
{
    resetTapTracking();

    if (clickCount == 1)
    {
        Serial.println("Single press: View logs");
        showLogs();
    }

    else if (clickCount == 2)
    {
        enrollmentMode = 1;
        enrollmentStart = millis();

        showMessage(
            "ADD CARD MODE",
            "Scan new card",
            "15 seconds"
        );

        Serial.println("Add card mode");
    }

    else if (clickCount == 3)
    {
        enrollmentMode = 2;
        enrollmentStart = millis();

        showMessage(
            "REMOVE CARD MODE",
            "Scan existing card",
            "15 seconds"
        );

        Serial.println("Remove card mode");
    }

    clickCount = 0;
}

// ---------------- BUTTON HANDLING ----------------

void handleButton()
{
    bool reading = digitalRead(BUTTON_PIN);

    if (reading != lastButtonReading)
    {
        lastDebounceTime = millis();
        lastButtonReading = reading;
    }

    if (millis() - lastDebounceTime > DEBOUNCE_MS)
    {
        if (reading != stableButtonState)
        {
            stableButtonState = reading;

            if (stableButtonState == LOW)
            {
                clickCount++;
                lastClickTime = millis();
            }
        }
    }

    if (clickCount > 0 &&
        millis() - lastClickTime > CLICK_GAP_MS)
    {
        executeButtonAction();
    }
}

// ---------------- CARD AUTHENTICATION ----------------

void processCard(uint8_t* uid, uint8_t uidLength)
{
    char hash[65];

    generateHash(uid, uidLength, hash);

    if (hash[0] == '\0')
    {
        showMessage("HASH ERROR", "Authentication stopped");
        return;
    }

    uint32_t now = millis();

    // CHECK TEMPORARY BLOCK

    if (strcmp(hash, blockedHash) == 0)
    {
        if ((int32_t)(blockedUntil - now) > 0)
        {
            addLog(hash, "BLOCKED");

            showMessage(
                "Exceeded limit",
                "Permission Denied",
                "Wait 30 seconds"
            );

            return;
        }

        // Block expired
        blockedHash[0] = '\0';
        blockedUntil = 0;
        tapCount = 0;
        lastTapHash[0] = '\0';
    }

    // REPEATED TAP DETECTION

    if (strcmp(hash, lastTapHash) == 0 &&
        now - tapWindowStart <= TAP_WINDOW)
    {
        tapCount++;
    }
    else
    {
        strcpy(lastTapHash, hash);
        tapWindowStart = now;
        tapCount = 1;
    }

    // SECOND TAP

    if (tapCount == 2)
    {
        addLog(hash, "MULTI_TAP");

        if (now - tapWindowStart <= WARNING_WINDOW)
        {
            showMessage(
                "Multiple taps!",
                "Permission Denied"
            );
        }
        else
        {
            showMessage(
                "Repeated tap!",
                "Permission Denied"
            );
        }

        Serial.println("Repeated tap detected");
        return;
    }

    // THIRD TAP: TEMPORARY BLOCK

    if (tapCount >= MAX_TAPS)
    {
        strcpy(blockedHash, hash);
        blockedUntil = now + BLOCK_TIME;

        addLog(hash, "RATE_BLOCK");

        showMessage(
            "Exceeded limit",
            "Permission Denied",
            "Blocked 30 seconds"
        );

        Serial.println("Card temporarily blocked");
        return;
    }

    // CHECK AUTHORIZED UID

    int student = -1;

    if (uidLength == UID_LENGTH)
        student = findRegisteredCard(uid);

    if (student >= 0)
    {
        addLog(hash, "AUTHORIZED");

        Serial.print("Authorized: ");
        Serial.println(studentNames[student]);

        showMessage(
            "Card Recognized",
            "Access Granted",
            studentNames[student]
        );
    }
    else
    {
        addLog(hash, "DENIED");

        Serial.println("Unknown Card");

        showMessage(
            "Unknown Card",
            "Access Denied"
        );
    }
}

// ---------------- WAIT FOR CARD REMOVAL ----------------

void waitForCardRemoval()
{
    uint8_t tempUID[10];
    uint8_t tempLength;

    uint32_t noCardSince = 0;

    while (true)
    {
        bool found = nfc.readPassiveTargetID(
            PN532_MIFARE_ISO14443A,
            tempUID,
            &tempLength,
            100
        );

        if (found)
        {
            noCardSince = 0;
        }
        else
        {
            if (noCardSince == 0)
                noCardSince = millis();

            if (millis() - noCardSince >= 400)
                break;
        }
    }
}

// ---------------- SETUP ----------------

void setup()
{
    Serial.begin(115200);

    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Wire.begin(SDA_PIN, SCL_PIN);

    display.begin(0x3C, true);
    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SH110X_WHITE);

    showMessage("Initializing...", "Please wait");

    // OPEN PREFERENCES

    prefs.begin("nfcsec", false);

    // LOAD CARD DATABASE

    loadCards();

    // LOAD ACCESS LOGS

    memset(logs, 0, sizeof(logs));

    if (prefs.getBytesLength("logs") == sizeof(logs))
    {
        prefs.getBytes("logs", logs, sizeof(logs));
    }

    logHead = prefs.getUChar("head", 0);
    logCount = prefs.getUChar("count", 0);
    logSequence = prefs.getUInt("sequence", 0);

    if (logHead >= MAX_LOGS)
        logHead = 0;

    if (logCount > MAX_LOGS)
        logCount = MAX_LOGS;

    // INITIALIZE PN532

    nfc.begin();

    if (!nfc.getFirmwareVersion())
    {
        Serial.println("PN532 not found!");

        showMessage("PN532 ERROR", "Check connections");

        while (1)
            delay(100);
    }

    nfc.SAMConfig();

    Serial.println("NFC security system ready");

    Serial.print("Registered cards: ");
    Serial.println(registeredCount);

    showMessage("NFC READY", "Scan your card");
}

// ---------------- MAIN LOOP ----------------

void loop()
{
    handleButton();

    uint8_t uid[10];
    uint8_t uidLength = 0;

    // ENROLLMENT MODE

    if (enrollmentMode != 0)
    {
        if (millis() - enrollmentStart >= ENROLLMENT_TIMEOUT)
        {
            enrollmentMode = 0;

            showMessage("MODE TIMEOUT", "NFC READY");

            delay(1000);

            showMessage("NFC READY", "Scan your card");
            return;
        }

        if (nfc.readPassiveTargetID(
            PN532_MIFARE_ISO14443A,
            uid,
            &uidLength,
            100))
        {
            manageCard(uid, uidLength);

            waitForCardRemoval();

            enrollmentMode = 0;

            showMessage("NFC READY", "Scan your card");
        }

        return;
    }

    // NORMAL AUTHENTICATION MODE

    if (nfc.readPassiveTargetID(
        PN532_MIFARE_ISO14443A,
        uid,
        &uidLength,
        100))
    {
        Serial.print("Card detected. UID: ");

        for (int i = 0; i < uidLength; i++)
        {
            if (uid[i] < 0x10)
                Serial.print("0");

            Serial.print(uid[i], HEX);
            Serial.print(" ");
        }

        Serial.println();

        processCard(uid, uidLength);

        waitForCardRemoval();

        showMessage("NFC READY", "Scan your card");
    }
}


