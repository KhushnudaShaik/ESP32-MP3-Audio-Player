#include <Arduino.h>
#include <SPI.h>
#include <SD.h>

#include "AudioFileSourceSD.h"
#include "AudioGeneratorMP3.h"
#include "AudioOutputI2S.h"

// =====================================
// SD CARD CONNECTIONS
// =====================================
#define SD_CS       5
#define SD_SCK      18
#define SD_MISO     19
#define SD_MOSI     23

// =====================================
// MAX98357A I2S CONNECTIONS
// =====================================
#define I2S_BCLK    14
#define I2S_LRC     27
#define I2S_DOUT    22

// =====================================
// MP3 FILE LOCATION
// =====================================
#define MP3_FILE "/VIDEOS/sadeep.mp3"

// =====================================
// AUDIO OBJECTS
// =====================================
AudioFileSourceSD *audioFile = nullptr;
AudioGeneratorMP3 *mp3 = nullptr;
AudioOutputI2S *i2sOutput = nullptr;

// =====================================
// SETUP
// =====================================
void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("ESP32 MP3 PLAYER");
    Serial.println("======================");

    // Initialize SPI
    SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);

    // Initialize SD card
    Serial.println("Initializing SD Card...");

    if (!SD.begin(SD_CS, SPI, 10000000))
    {
        Serial.println("ERROR: SD Card initialization failed!");
        while (true)
        {
            delay(1000);
        }
    }

    Serial.println("SD Card initialized successfully!");

    // Check MP3 file
    if (!SD.exists(MP3_FILE))
    {
        Serial.println("ERROR: MP3 file not found!");
        while (true)
        {
            delay(1000);
        }
    }

    Serial.println("MP3 file found!");

    // Initialize I2S output
    Serial.println("Initializing MAX98357A...");

    i2sOutput = new AudioOutputI2S();

    i2sOutput->SetPinout(
        I2S_BCLK,
        I2S_LRC,
        I2S_DOUT
    );

    // Set initial volume
    i2sOutput->SetGain(0.25);

    // Initialize MP3 source
    audioFile = new AudioFileSourceSD();

    if (!audioFile->open(MP3_FILE))
    {
        Serial.println("ERROR: Cannot open MP3 file!");
        while (true)
        {
            delay(1000);
        }
    }

    // Initialize MP3 decoder
    mp3 = new AudioGeneratorMP3();

    Serial.println("Starting MP3 playback...");

    if (!mp3->begin(audioFile, i2sOutput))
    {
        Serial.println("ERROR: MP3 decoder initialization failed!");
        while (true)
        {
            delay(1000);
        }
    }

    Serial.println("MP3 PLAYBACK STARTED!");
}

// =====================================
// MAIN LOOP
// =====================================
void loop()
{
    if (mp3 && mp3->isRunning())
    {
        if (!mp3->loop())
        {
            Serial.println("Song finished. Restarting...");

            mp3->stop();

            audioFile->close();

            if (audioFile->open(MP3_FILE))
            {
                if (mp3->begin(audioFile, i2sOutput))
                {
                    Serial.println("Playing song again!");
                }
                else
                {
                    Serial.println("MP3 restart failed!");
                }
            }
            else
            {
                Serial.println("Cannot reopen MP3 file!");
            }
        }
    }
    else
    {
        delay(10);
    }
}
