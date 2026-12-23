
#include <Wire.h>
#include <Adafruit_PN532.h>
#include <cstring>

#define PN532_IRQ 4

Adafruit_PN532 nfc(PN532_IRQ, -1, &Wire);

// Timing configuration
const unsigned long WINDOW = 30000;
const unsigned long BLOCK_TIME = 60000;
const int MAX_TAPS = 5;
const int STUDENT_COUNT = 4;

// Student structure
struct student
{
    uint8_t uid[7];
    int unique_id;
    bool valid;
    int counter;

    unsigned long firstTapTime;
    unsigned long blockedAt;
    bool blocked;
};

// Student database
student students[STUDENT_COUNT] =
{
    {{0x5A, 0x14, 0x37, 0x96, 0x09, 0x41, 0x89}, 101, true, 0, 0, 0, false},
    {{0x5A, 0xD4, 0x3B, 0x99, 0x09, 0x41, 0x89}, 102, true, 0, 0, 0, false},
    {{0x5A, 0xF4, 0x1A, 0x93, 0x09, 0x41, 0x89}, 103, true, 0, 0, 0, false},
    {{0x5A, 0xE4, 0x0C, 0x96, 0x09, 0x41, 0x89}, 104, true, 0, 0, 0, false}
};


// Initialize hardware
void setup()
{
    Serial.begin(115200);

    Wire.begin(21, 22);

    nfc.begin();
    nfc.SAMConfig();

    Serial.println("NFC Access System Ready");
}


// Find student using UID
int findStudent(uint8_t scanned_uid[])
{
    for (int i = 0; i < STUDENT_COUNT; i++)
    {
        if (memcmp(scanned_uid, students[i].uid, 7) == 0)
        {
            return i;
        }
    }

    return -1;
}


// Check whether student is temporarily blocked
bool isBlocked(student &s, unsigned long now)
{
    if (!s.blocked)
    {
        return false;
    }

    if (now - s.blockedAt < BLOCK_TIME)
    {
        return true;
    }

    // Lockout period expired
    s.blocked = false;
    s.counter = 0;

    Serial.println("Block expired");

    return false;
}


// Apply temporary block
void blockStudent(student &s, unsigned long now)
{
    s.blocked = true;
    s.blockedAt = now;
    s.counter = 0;

    Serial.print("Student ");
    Serial.print(s.unique_id);
    Serial.println(" blocked for 60 seconds");
}


// Update repeated-tap counter
void updateTapCounter(student &s, unsigned long now)
{
    if (s.counter == 0 ||
        now - s.firstTapTime > WINDOW)
    {
        s.counter = 1;
        s.firstTapTime = now;
    }
    else
    {
        s.counter++;
    }

    Serial.print("Tap count: ");
    Serial.println(s.counter);

    if (s.counter >= MAX_TAPS)
    {
        blockStudent(s, now);
    }
}


// Process valid student card
void processStudent(student &s)
{
    unsigned long now = millis();

    if (!s.valid)
    {
        Serial.println("Student access disabled");
        return;
    }

    if (isBlocked(s, now))
    {
        Serial.println("Card temporarily blocked");
        return;
    }

    updateTapCounter(s, now);

    if (s.blocked)
    {
        return;
    }

    Serial.print("Welcome Student: ");
    Serial.println(s.unique_id);
}


// Main NFC scanning function
void scanCard()
{
    uint8_t scanned_uid[7];
    uint8_t uidLength = 0;

    bool success = nfc.readPassiveTargetID(
        PN532_MIFARE_ISO14443A,
        scanned_uid,
        &uidLength,
        1000
    );

    if (!success)
    {
        return;
    }

    if (uidLength != 7)
    {
        Serial.println("Invalid UID length");
        return;
    }

    int index = findStudent(scanned_uid);

    if (index == -1)
    {
        Serial.println("Invalid card");
        return;
    }

    processStudent(students[index]);
}


// Main execution loop
void loop()
{
    scanCard();
    delay(1000);
}
