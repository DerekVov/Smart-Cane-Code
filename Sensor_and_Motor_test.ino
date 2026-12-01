#include <Servo.h>

const byte echoLeft   = 2;
const byte trigLeft   = 3;
const byte echoRight  = 4;
const byte trigRight  = 5;
const byte echoCenter = 6;
const byte trigCenter = 7;

const byte servoPin = 9;
const float detectionLimitCm = 50.0;

Servo obstacleServo;

int angle = 45;
int direction = 1;
unsigned long lastMoveTime = 0;
const unsigned long moveIntervalMs = 20; // Lower is faster

float readDistanceCm(byte echoPin, byte trigPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 30000UL);
  if (duration == 0) return -1; // No echo

  return duration / 58.0;
}

void setup() {
  Serial.begin(9600);

  pinMode(trigLeft, OUTPUT);
  pinMode(echoLeft, INPUT);
  pinMode(trigCenter, OUTPUT);
  pinMode(echoCenter, INPUT);
  pinMode(trigRight, OUTPUT);
  pinMode(echoRight, INPUT);

  obstacleServo.attach(servoPin);
  obstacleServo.write(90);
}

void loop() {
  float leftDistance   = readDistanceCm(echoLeft, trigLeft);
  float centerDistance = readDistanceCm(echoCenter, trigCenter);
  float rightDistance  = readDistanceCm(echoRight, trigRight);

  bool obstacleDetected =
      (leftDistance > 0 && leftDistance <= detectionLimitCm) ||
      (centerDistance > 0 && centerDistance <= detectionLimitCm) ||
      (rightDistance > 0 && rightDistance <= detectionLimitCm);

  if (obstacleDetected) {
    // Sweep between 45° and 135° while any sensor detects an obstacle.
    if (millis() - lastMoveTime >= moveIntervalMs) {
      lastMoveTime = millis();
      angle += direction;

      if (angle >= 135) {
        angle = 135;
        direction = -1;
      } else if (angle <= 45) {
        angle = 45;
        direction = 1;
      }

      obstacleServo.write(angle);
    }
  } else {
    // Stop sweeping and center the servo when all sensors are clear.
    angle = 90;
    direction = 1;
    obstacleServo.write(90);
  }

  Serial.print("Left: ");
  Serial.print(leftDistance);
  Serial.print(" cm, Center: ");
  Serial.print(centerDistance);
  Serial.print(" cm, Right: ");
  Serial.print(rightDistance);
  Serial.print(" cm, Detected: ");
  Serial.println(obstacleDetected ? "Yes" : "No");

  delay(10); // Brief pause between sensor readings
}