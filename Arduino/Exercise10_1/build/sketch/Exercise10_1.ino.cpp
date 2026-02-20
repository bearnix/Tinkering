#include <Arduino.h>
#line 1 "/home/bearnix/Arduino/Exercise10_1/Exercise10_1.ino"
// H-bryggan, riktning
const int controlPin1 = 2;
const int controlPin2 = 7;
// Av-på
const int enablePin = 9;
// Nedre knappen - byter riktning
const int directionSwitchPin = 4;
// Övre knappen
const int onOffSwitchStateSwitchPin = 5;
// Hastighetsregleing via potentiometer
const int potPin = A0;
// Knappreglerad hastighet
const int speedUpPin = 12;
const int speedDownPin = 13;

int onOffSwitchState = 0;
int previousOnOffSwitchState = 0;
int directionSwitchState = 0;
int previousDirectionSwitchState = 0;
int speedUpState = 0;
int previousSpeedUpState = 0;
int speedDownState = 0;
int previousSpeedDownState = 0;


int motorEnabled = 0;
int motorSpeed = 0;
int motorDirection = 1;

#line 30 "/home/bearnix/Arduino/Exercise10_1/Exercise10_1.ino"
void setup();
#line 45 "/home/bearnix/Arduino/Exercise10_1/Exercise10_1.ino"
void loop();
#line 30 "/home/bearnix/Arduino/Exercise10_1/Exercise10_1.ino"
void setup() {
  Serial.begin(9600);



  pinMode(directionSwitchPin, INPUT);
  pinMode(onOffSwitchStateSwitchPin, INPUT);
  pinMode(speedUpPin, INPUT_PULLUP);
  pinMode(speedDownPin, INPUT_PULLUP);
  pinMode(controlPin1, OUTPUT);
  pinMode(controlPin2, OUTPUT);
  pinMode(enablePin, OUTPUT);
  pinMode(enablePin, LOW);
}

void loop() {
  onOffSwitchState = digitalRead(onOffSwitchStateSwitchPin);
  delay(1);
  directionSwitchState = digitalRead(directionSwitchPin);
  delay(1);
  //motorSpeed = analogRead(potPin)/4;

  speedUpState = digitalRead(speedUpPin);
  speedDownState = digitalRead(speedDownPin);
  if (speedUpState == LOW && previousSpeedUpState == HIGH) {
    motorSpeed = constrain(motorSpeed+5, 0, 255);
  }
  if (speedDownState == LOW && previousSpeedDownState == HIGH) {
    motorSpeed = constrain(motorSpeed-5, 0, 255);
  }
  previousSpeedUpState = speedUpState;
  previousSpeedDownState = speedDownState;

  if (onOffSwitchState != previousOnOffSwitchState)  {
    if (onOffSwitchState == HIGH) {
      motorEnabled = !motorEnabled;
    }
  }

  if (directionSwitchState != previousDirectionSwitchState) {
    if (directionSwitchState == HIGH) {
      motorDirection = !motorDirection;
    }
  }

  if (motorDirection == 1) {
    digitalWrite(controlPin1, HIGH);
    digitalWrite(controlPin2, LOW);
  }
  else {
    digitalWrite(controlPin1, LOW);
    digitalWrite(controlPin2, HIGH);
  }

  if (motorEnabled == 1) {
    analogWrite(enablePin, motorSpeed);
  }
  else {
    analogWrite(enablePin, 0);
  }

  previousDirectionSwitchState = directionSwitchState;
  previousOnOffSwitchState = onOffSwitchState;

  delay(20);
  Serial.print("Status ");
  // Serial.print(onOffSwitchState);
  // Serial.print(previousOnOffSwitchState);
  // Serial.print(directionSwitchState);
  // Serial.print(previousDirectionSwitchState);

  Serial.print(motorEnabled);
  Serial.print(" ");
  Serial.print(motorSpeed);
  Serial.print(" ");
  Serial.print(motorDirection);
  Serial.println();
}

