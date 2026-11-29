#include <Servo.h>

Servo thumbR;
Servo indexR;
Servo middleR;
Servo ringR;
Servo pinkyR;

const int thumbPin = 3;
const int indexPin = 5;
const int middlePin = 6;
const int ringPin = 9;
const int pinkyPin = 10;

const int OPEN = 0;
const int MID = 90;
const int FULL = 180;

String cmd = "";

void setup() {
  Serial.begin(9600);
  thumbR.attach(thumbPin);
  indexR.attach(indexPin);
  middleR.attach(middlePin);
  ringR.attach(ringPin);
  pinkyR.attach(pinkyPin);
  allOpen();
}

void loop() {
  if (Serial.available() > 0) {
    cmd = Serial.readStringUntil('\n');
    cmd.trim();
    cmd.toUpperCase();

    if (cmd == "A") signMain();
    else if (cmd == "B") signYeah();
    else if (cmd == "C") signMeIn();
    else if (cmd == "D") signHa();
    else if (cmd == "NO") signNO();
    else if (cmd == "LOVE") signLOVE();
    else if (cmd == "QUESTION") signQUESTION();
    else if (cmd == "LAUGH") signLAUGH();
    else if (cmd == "0") signNUM0();
    else if (cmd == "1") signNUM1();
    else if (cmd == "OPEN") allOpen();
    else if (cmd == "CLOSE") allclose();
  }
}

void allOpen() {
  thumbR.write(OPEN);
  indexR.write(OPEN);
  middleR.write(OPEN);
  ringR.write(OPEN);
  pinkyR.write(OPEN);
}

void allclose() {
  thumbR.write(FULL);
  indexR.write(FULL);
  middleR.write(FULL);
  ringR.write(FULL);
  pinkyR.write(FULL);
}

void signMain() {
  thumbR.write(OPEN);
  indexR.write(MID);
  middleR.write(MID);
  ringR.write(MID);
  pinkyR.write(MID);
}

void signYeah() {
  thumbR.write(OPEN);
  indexR.write(FULL);
  middleR.write(FULL);
  ringR.write(FULL);
  pinkyR.write(OPEN);
}

void signMeIn() {
  thumbR.write(OPEN);
  indexR.write(FULL);
  middleR.write(FULL);
  ringR.write(FULL);
  pinkyR.write(FULL);
}

void signHa() {
  allclose();
}

void signNO() {
  thumbR.write(MID);
  indexR.write(MID);
  middleR.write(MID);
  ringR.write(FULL);
  pinkyR.write(FULL);
}

void signLOVE() {
  thumbR.write(OPEN);
  indexR.write(OPEN);
  middleR.write(FULL);
  ringR.write(FULL);
  pinkyR.write(OPEN);
}

void signQUESTION() {
  thumbR.write(FULL);
  indexR.write(MID);
  middleR.write(FULL);
  ringR.write(FULL);
  pinkyR.write(FULL);
}

void signLAUGH() {
  thumbR.write(OPEN);
  indexR.write(FULL);
  middleR.write(FULL);
  ringR.write(OPEN);
  pinkyR.write(FULL);
}

void signNUM0() {
  allclose();
}

void signNUM1() {
  thumbR.write(FULL);
  indexR.write(OPEN);
  middleR.write(FULL);
  ringR.write(FULL);
  pinkyR.write(FULL);
}
