# Arabic Voice-Controlled Robotic Hand

**Team graduation project | Project grade: Excellent**

A prototype that recognizes a limited set of spoken Egyptian Arabic commands in Python and sends matching serial commands to an Arduino Uno. The Arduino controls five servos, mounted in the forearm, which pull tendons to move the robotic fingers.

> **Scope:** The Python voice controller supports the spoken digits 1, 2, and 3, plus open and close. The firmware retains additional preset commands from the project sketch, but the report does not provide a verified speech-to-gesture dictionary for them. This is not a general translator for full spoken sentences. The digit poses are prototype movements and should be checked with sign-language users before being presented as formal signs.

## Robotic Hand – Graduation Project Showcase

<img src="https://github.com/user-attachments/assets/b42106e7-042d-4920-b4e6-1ef25a3175a3" alt="Original photograph of the assembled robotic hand, forearm, and exposed wiring" width="303" />

*Original photograph of the graduation team’s assembled prototype.*

> This edited showcase includes illustrative AI-assisted animations. The animated hand movements do not represent recorded movement of the physical prototype.

https://github.com/user-attachments/assets/efc514c8-e682-4760-a8d4-4f6a13fa429b

## How it works

```mermaid
flowchart LR
    A[Microphone] --> B[Python speech recognition and Arabic command mapping]
    B -->|USB Serial: 1, 2, 3, OPEN, CLOSE| C[Arduino Uno]
    C -->|PWM pins D3, D5, D6, D9, D10| D[Five MG90S servos in forearm]
    D -->|Nylon tendon lines| E[Robotic fingers]
```

## Team project and individual contributions

Our graduation team developed the robotic hand prototype together. The project received an **Excellent** grade at the Higher Institute of Engineering and Technology in the Fifth Settlement, Cairo, Egypt.

### Mohamed Osama’s contributions

- Contributed to multiple parts of the Python code for Arabic speech recognition and command processing.
- Contributed to Arduino Uno servo-control programming.
- Helped integrate the Python software with the robotic hand hardware.
- Helped assemble and test the prototype and worked with teammates to identify and resolve operational problems.

## Project files

- [Arduino Uno firmware](arduino/robotic_hand.ino): five servos on D3, D5, D6, D9, and D10; serial speed 9600 baud. It supports the preset commands A, B, C, D, NO, LOVE, QUESTION, LAUGH, 0–3, OPEN, and CLOSE.
- [Python voice controller](python/voice_to_hand.py): Egyptian Arabic speech recognition, Arabic number normalization, serial port selection, and command/response handling. It sends 1, 2, 3, OPEN, or CLOSE.
- [Python number helper](python/number_commands.py): normalizes the Arabic number words and returns the matching digit command.
- [Python dependencies](requirements.txt).

The Python program sends each command followed by a newline. The Arduino replies with `OK:<command>` or an error message.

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

## Hardware notes from the final report

- The report identifies five MG90S micro servos, one per finger, mounted in the forearm. Nylon tendon lines pull the fingers, and the hand structure is described as 3D-printed PLA.
- The report lists an external 5V DC supply with a total current of 2–3A for the servos. Check the actual servo labels and power supply rating before use; do not power the five servos from the Uno 5V pin. Connect the external supply ground and Arduino ground together.
- The sketch uses nominal angles 0° (open), 90° (middle), and 180° (closed). Calibrate the open/closed limits to the actual tendons and servo direction before operating the assembled hand; reduce the range if a finger binds or a servo strains.

## Current limitations and work still needed

- Speech recognition is online and depends on network availability and Google's recognition service.
- The Python controller maps only digits 1-3 and open/close to voice commands. The Arduino's extra preset gestures need a verified spoken-command mapping before they can be triggered through this Python program.
- The exact Arabic sign-language vocabulary and pose accuracy have not been validated in this repository.
- The source code still needs to be compiled and tested with the physical arm and its actual servo calibration.
- A recording of the physical hand in motion and a wiring diagram based on the actual build would help document the prototype.

## Technologies

Python · Arduino Uno · C++ · Speech Recognition · Serial Communication · MG90S Servo Motors · Robotics
