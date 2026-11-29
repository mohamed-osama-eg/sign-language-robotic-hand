# Speech-to-Sign Language Robotic Hand

**Graduation project | Rated Excellent**

## Overview
A voice-controlled robotic hand: a person speaks, Python processes the input, and the hand performs a corresponding preset gesture. The Arduino Uno sketch controls five finger servos mounted inside the arm.

## System architecture
![System architecture](docs/system-architecture.svg)

## My contribution
- Wrote Python code and developed a custom Python component.
- Connected the Python project to the Arduino Uno to operate the hand.
- Participated in assembling the robotic hand.
- Helped troubleshoot and solve problems during assembly and integration.

## Arduino sketch
The Arduino source is available at [arduino/robotic_hand.ino](arduino/robotic_hand.ino). It uses the Servo library, reads newline-terminated serial commands at 9600 baud, and controls five servos on pins D3, D5, D6, D9, and D10.

The current sketch handles these preset commands: **A, B, C, D, NO, LOVE, QUESTION, LAUGH, 0, 1, OPEN, and CLOSE**.

## Python code status
The Python code shared so far is only a fragment. It includes Arabic number-text replacements for 1, 2, and 3 and prints a result label, but it does not include the complete voice-recognition flow or the serial-send code. I have not added it as a runnable Python file.

There is also a command mismatch to resolve: the Python fragment creates labels such as “move the first servo,” while the Arduino sketch currently accepts the preset commands listed above. The complete Python code is needed to align the commands and document the working end-to-end flow accurately.

## Still to add
- The complete Python program, including the actual voice-recognition and serial communication sections.
- Real project photos or a demo video.
- The full wiring and power details.

## Technologies
Python · Arduino Uno · Servo motors · Robotics
