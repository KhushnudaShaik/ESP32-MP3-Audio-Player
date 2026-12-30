# ESP32-Based MP3 Audio Player Using I2S

An embedded audio playback system developed using ESP32, MicroSD card storage, and the MAX98357A I2S digital audio amplifier.

## Project Overview

This project implements an MP3 audio player using the ESP32 DevKit V1. It reads an MP3 audio file stored on a MicroSD card, decodes the audio data, and transmits the digital audio stream through the I2S interface to a MAX98357A audio amplifier.

The system automatically restarts the selected audio track after playback finishes, enabling continuous repeat playback.

## Hardware Components

- ESP32 DevKit V1
- MicroSD Card Module
- MAX98357A I2S Audio Amplifier
- Speaker
- MicroSD Card
- Jumper Wires

## Software and Technologies

- Arduino IDE
- Embedded C/C++
- SPI Communication
- I2S Communication
- SD Library
- SPI Library
- ESP8266Audio Library

## Hardware Connections

### 1. MicroSD Card – SPI Interface

| MicroSD Module | ESP32 |
|---|---|
| CS | GPIO 5 |
| SCK | GPIO 18 |
| MISO | GPIO 19 |
| MOSI | GPIO 23 |
| VCC | 3.3V (module dependent) |
| GND | GND |

### 2. MAX98357A – I2S Interface

| MAX98357A | ESP32 |
|---|---|
| BCLK | GPIO 14 |
| LRC / WS | GPIO 27 |
| DIN | GPIO 22 |
| VIN | 5V |
| GND | GND |
| SPK+ / SPK- | Speaker |

## Circuit Diagram

The following circuit diagram illustrates the hardware connections between the ESP32, MicroSD card module, and MAX98357A I2S amplifier.

![ESP32 MP3 Player Circuit Diagram](ESP32_MP3_Player_circuit_diagram.jpeg)

## System Architecture

The audio playback process follows this sequence:

**MicroSD Card → MP3 File Reading → MP3 Decoding → I2S Audio Transmission → MAX98357A Amplifier → Speaker Output**

## Working Principle

1. The ESP32 initializes SPI communication to interface with the MicroSD card.
2. The SD card is initialized using the configured chip-select pin and SPI interface.
3. The program checks whether the specified MP3 file exists.
4. The MAX98357A audio output is configured using the I2S interface.
5. The MP3 file is opened from the MicroSD card.
6. The MP3 decoder reads and decodes the audio data.
7. The decoded audio is transmitted through I2S to the MAX98357A amplifier.
8. The amplifier drives the connected speaker to produce audio output.
9. When playback finishes, the program stops the decoder, reopens the audio file, and starts playback again automatically.

## Key Features

- MP3 audio playback using ESP32.
- MicroSD-based audio file storage.
- SPI-based SD card communication.
- I2S digital audio transmission.
- MAX98357A audio amplification.
- Automatic track restart and repeat playback.
- Serial Monitor status messages.
- Basic error handling for SD card and audio file initialization.

## Hardware Setup

The following image shows the physical hardware assembly of the ESP32 MP3 audio player.

![ESP32 MP3 Player Hardware Setup](hardware_setup_MP3_Player_SD_Card.jpeg)

## Audio File Configuration

The MicroSD card should be formatted using FAT32.

Place the MP3 audio file in the following directory:

`/VIDEOS/sadeep.mp3`

The audio file path is configured in the source code using the `MP3_FILE` definition.

## Important Implementation Details

| Parameter | Configuration |
|---|---|
| Microcontroller | ESP32 DevKit V1 |
| SD Card Interface | SPI |
| SPI Clock Frequency | 10 MHz |
| Audio Interface | I2S |
| Serial Baud Rate | 115200 |
| Initial Audio Gain | 0.25 |
| Audio Decoder | AudioGeneratorMP3 |
| Audio Source | AudioFileSourceSD |
| Audio Output | AudioOutputI2S |

## Project Demonstration

Watch the working demonstration of the ESP32-based MP3 audio player.

[▶ Watch MP3 Audio Player Demonstration](MP3_Player_Demo.mp4)

## Source Code

The complete Arduino source code is available in the following directory:

[src/ – ESP32 MP3 Audio Player Source Code](src/)

## Applications

- Embedded audio playback systems.
- Digital music players.
- Microcontroller-based multimedia systems.
- IoT-based audio applications.
- Educational embedded electronics projects.

## Learning Outcomes

Through this project, I gained practical experience in:

- Interfacing MicroSD cards with ESP32 using SPI.
- Understanding I2S digital audio communication.
- Implementing MP3 decoding using an audio library.
- Configuring an external I2S audio amplifier.
- Managing audio file operations.
- Implementing continuous playback using embedded programming logic.
- Debugging hardware and software integration issues.

## Future Improvements

- Multiple audio track selection.
- Playlist-based playback.
- Volume control.
- Push-button playback controls.
- Bluetooth-based audio control.

## Author

**Khushnuda Shaik**

B.Tech – Electronics and Communication Engineering

Interested in Embedded Systems, Microcontrollers, and Hardware–Software Integration.

---

*Designed and implemented as part of my hands-on Embedded Systems learning journey.*
