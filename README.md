# Arabic Voice-Controlled Robotic Hand

**Graduation project | Project grade: Excellent**

A prototype that recognizes a small set of spoken Egyptian Arabic commands with Python and sends matching serial commands to an Arduino Uno. The Arduino controls five servo motors inside the robotic hand to display preset finger poses.

> **Scope:** This prototype supports the spoken digits 1, 2, and 3, plus open and close commands. It is not a general speech-to-sign-language translator and does not translate full sentences. The digit poses are prototype movements and should be checked with sign-language users before being presented as formal signs.

## System architecture

```mermaid
flowchart LR
    A[Microphone] --> B[Python speech recognition and Arabic command mapping]
    B -->|USB Serial: 1, 2, 3, OPEN, CLOSE| C[Arduino Uno]
    C -->|PWM pins D3, D5, D6, D9, D10| D[Five finger servos inside the robotic hand]
```

## My contribution

- Wrote the Python logic for recognizing and normalizing spoken Arabic numbers.
- Contributed to the Arduino servo-control code and connecting the software commands to the hand.
- Participated in assembling the robotic hand.
- Helped identify and solve problems during assembly and integration.

## Project files

- [Arduino Uno firmware](arduino/robotic_hand.ino): five servos on D3, D5, D6, D9, and D10; serial speed 9600 baud.
- [Python voice controller](python/voice_to_hand.py): Egyptian Arabic speech recognition, Arabic number normalization, serial port selection, and command/response handling.
- [Python number helper](python/number_commands.py): number processing based on the contributed Python logic.
- [Python dependencies](requirements.txt).

The commands understood by both sides are `1`, `2`, `3`, `OPEN`, `CLOSE`, and `0`. The Python program sends each command followed by a newline. The Arduino replies with `OK:<command>` or an error message.

## Setup

### 1. Upload the Arduino sketch

1. Open `arduino/robotic_hand.ino` in the Arduino IDE.
2. Select **Arduino Uno** and the correct USB/COM port.
3. Upload the sketch. Close the Arduino Serial Monitor before running Python; only one program can use the serial port at a time.

### 2. Install Python dependencies

Use Python 3.10 or newer. From the repository folder, run:

```bash
python -m venv .venv
```

On Windows, activate the environment with:

```powershell
.venv\Scripts\Activate.ps1
python -m pip install -r requirements.txt
```

The voice recognizer uses Google's speech-recognition service and needs an internet connection and a working microphone.

### 3. Run voice control

First list available serial ports:

```bash
python python/voice_to_hand.py --list-ports
```

Then replace `COM3` with the Arduino's port:

```bash
python python/voice_to_hand.py --port COM3
```

Say **واحد**, **اتنين**, **تلاتة**, **افتح**, or **اقفل**. Say **خروج** or press Ctrl+C to stop.

## Hardware notes

- The servo positions are set to 0° and 180° in the sketch. Calibrate those limits for the actual servos and mechanical linkage before use; reduce the range if a finger binds or a servo strains.
- Power the servos from a suitable external supply for their current demand, not from the Uno 5V pin. Connect the servo supply ground and Arduino ground together. Verify the project's actual wiring before applying power.
- The exact power supply, complete wiring diagram, and real demo video still need to be added when available.

## Current limitations

- Speech recognition is online and depends on network availability and Google's recognition service.
- Only digits 1-3, OPEN, and CLOSE are mapped to movements in the Python controller.
- The exact Arabic sign-language vocabulary and pose accuracy have not been validated in this repository.
- The code is documented, but still needs to be compiled and tested with the physical arm and its actual servo calibration.

## Technologies

Python · Arduino Uno · C++ · Speech Recognition · Serial Communication · Servo Motors · Robotics
