# Speech-to-Sign Language Robotic Hand

**Graduation project | Rated Excellent**

## Overview
A voice-controlled robotic hand: a person speaks, Python processes the input, and the hand performs a corresponding preset gesture. The Arduino Uno sketch controls five finger servos mounted inside the arm.

## System architecture
![System architecture](docs/system-architecture.svg)

## My contribution
- Wrote the Python number-processing component.
- Connected the Python project to the Arduino Uno to operate the hand.
- Participated in assembling the robotic hand.
- Helped troubleshoot and solve problems during assembly and integration.

## Arduino sketch
The Arduino source is available at [arduino/robotic_hand.ino](arduino/robotic_hand.ino). It uses the Servo library, reads newline-terminated serial commands at 9600 baud, and controls five servos on pins D3, D5, D6, D9, and D10.

The current sketch handles these preset commands: **A, B, C, D, NO, LOVE, QUESTION, LAUGH, 0, 1, OPEN, and CLOSE**.

## Python number-processing component
The Python number-handling code I contributed is available at [python/number_commands.py](python/number_commands.py). It normalizes supported Arabic number words and numerals, then maps 1, 2, and 3 to the project’s command labels. I organized the supplied logic into a standalone helper that takes recognized text as input.

This component does not capture speech or send data over Serial. Its labels, such as “move the first servo,” also differ from the commands currently handled by the Arduino sketch. The complete voice-recognition and Serial communication sections are still needed to align both sides and document the full working flow.

## Still to add
- The remaining Python code for voice recognition and Serial communication.
- Real project photos or a demo video.
- The full wiring and power details.

## Technologies
Python · Arduino Uno · Servo motors · Robotics
