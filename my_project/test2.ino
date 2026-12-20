//added bruteforce function

#include <Wire.h>
#include <Adafruit_PN532.h>
#include <cstring>

#define PN532_IRQ 4

Adafruit_PN532 nfc(PN532_IRQ, -1, &Wire);

struct student
{
    uint8_t uid[7];
    int unique_id;
    bool valid;
    int counter;

    unsigned long firstTapTime;
    unsigned long blockUntil;
};

student students[4] = {
    {{0x5A, 0x14, 0x37, 0x96, 0x09, 0x41, 0x89}, 101, true, 0, 0, 0},
    {{0x5A, 0xD4, 0x3B, 0x99, 0x09, 0x41, 0x89}, 102, true, 0, 0, 0},
    {{0x5A, 0xF4, 0x1A, 0x93, 0x09, 0x41, 0x89}, 103, true, 0, 0, 0},
    {{0x5A, 0xE4, 0x0C, 0x96, 0x09, 0x41, 0x89}, 104, true, 0, 0, 0}
};

const unsigned long WINDOW = 30000;
const unsigned long BLOCK_TIME = 60000;
const int MAX_TAPS = 5;

void setup()
{
    Serial.begin(115200);
    Wire.begin(21, 22);

    nfc.begin();
    nfc.SAMConfig();
}

void loop()
{
    uint8_t scanned_uid[7];
    uint8_t uidLength;

    bool success = nfc.readPassiveTargetID(
        PN532_MIFARE_ISO14443A,
        scanned_uid,
        &uidLength,
        1000
    );

    if (success && uidLength == 7)
    {
        for (int i = 0; i < 4; i++)
        {
            if (memcmp(scanned_uid, students[i].uid, 7) == 0)
            {
                unsigned long now = millis();

                if (!students[i].valid)
                    break;

                // Check whether this card is blocked
                if (now < students[i].blockUntil)
                {
                    Serial.println("Card temporarily blocked");
                    break;
                }

                // Start or update the counting window
                if (students[i].counter == 0 ||
                    now - students[i].firstTapTime > WINDOW)
                {
                    students[i].counter = 1;
                    students[i].firstTapTime = now;
                }
                else
                {
                    students[i].counter++;
                }

                // Block this specific card
                if (students[i].counter >= MAX_TAPS)
                {
                    students[i].blockUntil = now + BLOCK_TIME;
                    students[i].counter = 0;

                    Serial.println("Card blocked for 60 seconds");
                    break;
                }

                Serial.print("Welcome Student: ");
                Serial.println(students[i].unique_id);

                break;
            }

            if (i == 3)
            {
                Serial.println("Invalid card");
            }
        }
    }

    delay(1000);
}
