#include <Servo.h>

// Speech-to-hand serial protocol: send one command followed by a newline.
// Servo angles may need calibration for the project’s linkage and servo direction.
Servo thumbF, indexF, middleF, ringF, pinkyF;

const byte THUMB_PIN = 3;
const byte INDEX_PIN = 5;
const byte MIDDLE_PIN = 6;
const byte RING_PIN = 9;
const byte PINKY_PIN = 10;

const int OPEN_ANGLE = 0;
const int CLOSED_ANGLE = 180;
const int MID_ANGLE = 90;
const byte MAX_COMMAND_LENGTH = 20;
char commandBuffer[MAX_COMMAND_LENGTH];
byte commandLength = 0;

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
    char incoming = Serial.read();
    if (incoming == '\r') continue;
    if (incoming == '\n') {
      commandBuffer[commandLength] = '\0';
      handleCommand(commandBuffer);
      commandLength = 0;
    } else if (commandLength < MAX_COMMAND_LENGTH - 1) {
      commandBuffer[commandLength++] = incoming;
    } else {
      commandLength = 0;
      Serial.println("ERR:COMMAND_TOO_LONG");
    }
  }
}

void handleCommand(char *command) {
  for (byte i = 0; command[i] != '\0'; i++) {
    if (command[i] >= 'a' && command[i] <= 'z') command[i] -= ('a' - 'A');
  }

  if (strcmp(command, "1") == 0) numberOne();
  else if (strcmp(command, "2") == 0) numberTwo();
  else if (strcmp(command, "3") == 0) numberThree();
  else if (strcmp(command, "OPEN") == 0) openHand();
  else if (strcmp(command, "CLOSE") == 0 || strcmp(command, "0") == 0) closeHand();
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

void closeHand() {
  setFingers(CLOSED_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE);
}

// Prototype finger poses for displaying digits; confirm the pose vocabulary
// with a sign-language user before describing these as formal signs.
void numberOne() {
  setFingers(CLOSED_ANGLE, OPEN_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE);
}

void numberTwo() {
  setFingers(CLOSED_ANGLE, OPEN_ANGLE, OPEN_ANGLE, CLOSED_ANGLE, CLOSED_ANGLE);
}

void numberThree() {
  setFingers(CLOSED_ANGLE, OPEN_ANGLE, OPEN_ANGLE, OPEN_ANGLE, CLOSED_ANGLE);
}
