#include <Servo.h>
#include <string.h>

// Commands arrive from Python as one newline-terminated word at 9600 baud.
// Calibrate these limits to the actual tendons and servo direction before use.
Servo thumbF, indexF, middleF, ringF, pinkyF;

const byte THUMB_PIN = 3;
const byte INDEX_PIN = 5;
const byte MIDDLE_PIN = 6;
const byte RING_PIN = 9;
const byte PINKY_PIN = 10;

const int OPEN_ANGLE = 0;
const int MID_ANGLE = 90;
const int CLOSED_ANGLE = 180;
const byte MAX_COMMAND_LENGTH = 20;
char commandBuffer[MAX_COMMAND_LENGTH];
byte commandLength = 0;
bool commandOverflowed = false;

void setup() {
  Serial.begin(9600);
  thumbF.attach(THUMB_PIN);
  indexF.attach(INDEX_PIN);
  middleF.attach(MIDDLE_PIN);
  ringF.attach(RING_PIN);
  pinkyF.attach(PINKY_PIN);
  openHand();
  Serial.println("READY");
}

void loop() {
  while (Serial.available() > 0) {
    const char incoming = Serial.read();
    if (incoming == '\r') continue;
    if (incoming == '\n') {
      if (commandOverflowed) {
        Serial.println("ERR:COMMAND_TOO_LONG");
      } else {
        commandBuffer[commandLength] = '\0';
        handleCommand(commandBuffer);
      }
      commandLength = 0;
      commandOverflowed = false;
    } else if (!commandOverflowed) {
      if (commandLength < MAX_COMMAND_LENGTH - 1) {
        commandBuffer[commandLength++] = incoming;
      } else {
        commandOverflowed = true;
      }
    }
  }
}

void handleCommand(char *command) {
  for (byte i = 0; command[i] != '\0'; i++) {
    if (command[i] >= 'a' && command[i] <= 'z') command[i] -= ('a' - 'A');
  }

  if (strcmp(command, "A") == 0) signMain();
  else if (strcmp(command, "B") == 0) signYeah();
  else if (strcmp(command, "C") == 0) signMeIn();
  else if (strcmp(command, "D") == 0) signHa();
  else if (strcmp(command, "NO") == 0) signNO();
  else if (strcmp(command, "LOVE") == 0) signLOVE();
  else if (strcmp(command, "QUESTION") == 0) signQUESTION();
  else if (strcmp(command, "LAUGH") == 0) signLAUGH();
  else if (strcmp(command, "0") == 0) signNUM0();
  else if (strcmp(command, "1") == 0) signNUM1();
  else if (strcmp(command, "2") == 0) signNUM2();
  else if (strcmp(command, "3") == 0) signNUM3();
  else if (strcmp(command, "OPEN") == 0) openHand();
  else if (strcmp(command, "CLOSE") == 0) allclose();
  else {
    Serial.print("ERR:UNKNOWN_COMMAND:");
    Serial.println(command);
    return;
  }

  Serial.print("OK:");
  Serial.println(command);
}

void setFingers(int thumb, int index, int middle, int ring, int pinky) {
  thumbF.write(thumb);
  indexF.write(index);
  middleF.write(middle);
  ringF.write(ring);
  pinkyF.write(pinky);
}

void openHand() {
  setFingers(OPEN_ANGLE, OPEN_ANGLE, OPEN_ANGLE, OPEN_ANGLE, OPEN_ANGLE);
}

void allclose() {
  setFingers(CLOSED_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE);
}

void signMain() {
  setFingers(OPEN_ANGLE, MID_ANGLE, MID_ANGLE, MID_ANGLE, MID_ANGLE);
}

void signYeah() {
  setFingers(OPEN_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE, OPEN_ANGLE);
}

void signMeIn() {
  setFingers(OPEN_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE);
}

void signHa() { allclose(); }

void signNO() {
  setFingers(MID_ANGLE, MID_ANGLE, MID_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE);
}

void signLOVE() {
  setFingers(OPEN_ANGLE, OPEN_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE, OPEN_ANGLE);
}

void signQUESTION() {
  setFingers(CLOSED_ANGLE, MID_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE);
}

void signLAUGH() {
  setFingers(OPEN_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE, OPEN_ANGLE, CLOSED_ANGLE);
}

void signNUM0() { allclose(); }

void signNUM1() {
  setFingers(CLOSED_ANGLE, OPEN_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE);
}

// Prototype poses for displaying digits 2 and 3; validate their sign-language meaning.
void signNUM2() {
  setFingers(CLOSED_ANGLE, OPEN_ANGLE, OPEN_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE);
}

void signNUM3() {
  setFingers(CLOSED_ANGLE, OPEN_ANGLE, OPEN_ANGLE, OPEN_ANGLE, CLOSED_ANGLE);
}
