/*
 * Autonomous Fire Fighter Robot Car
 * Author: Mohamed Ahmed Hemida (Mechatronics Engineering)
 *
 * Description:
 * 4WD autonomous firefighting robot equipped with 3 directional IR flame sensors
 * (Left, Center, Right), an MQ-2 gas/smoke sensor, an L298N motor driver, a
 * relay-controlled mini water pump, and a servo-mounted sweeping water nozzle.
 */

#include <Servo.h>

// ===================== PIN CONFIGURATION =====================
// Flame Sensors (Digital, active-LOW when flame is detected)
const uint8_t PIN_FLAME_LEFT   = 2;
const uint8_t PIN_FLAME_CENTER = 3;
const uint8_t PIN_FLAME_RIGHT  = 4;

// Gas / Smoke Sensor
const uint8_t PIN_GAS_ANALOG   = A0;
const int     GAS_THRESHOLD    = 400;

// L298N Motor Driver
const uint8_t ENA = 5;
const uint8_t IN1 = 6;
const uint8_t IN2 = 7;
const uint8_t IN3 = 8;
const uint8_t IN4 = 9;
const uint8_t ENB = 10;

// Extinguishing Actuators
const uint8_t PIN_PUMP_RELAY   = 11;
const uint8_t PIN_NOZZLE_SERVO = 12;
const uint8_t PIN_BUZZER       = 13;

const uint8_t DRIVE_SPEED      = 150;
const uint8_t TURN_SPEED       = 130;

Servo nozzleServo;

// ===================== MOTION HELPERS =====================
void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);    analogWrite(ENB, 0);
}

void moveForward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, DRIVE_SPEED);
  analogWrite(ENB, DRIVE_SPEED);
}

void turnLeft() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void turnRight() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void extinguishFire() {
  stopMotors();
  digitalWrite(PIN_BUZZER, HIGH);
  digitalWrite(PIN_PUMP_RELAY, HIGH);

  // Sweep water nozzle across the flame zone
  for (int angle = 55; angle <= 125; angle += 5) {
    nozzleServo.write(angle);
    delay(40);
  }
  for (int angle = 125; angle >= 55; angle -= 5) {
    nozzleServo.write(angle);
    delay(40);
  }

  nozzleServo.write(90);
  digitalWrite(PIN_PUMP_RELAY, LOW);
  digitalWrite(PIN_BUZZER, LOW);
}

// ===================== SETUP & LOOP =====================
void setup() {
  pinMode(PIN_FLAME_LEFT,   INPUT);
  pinMode(PIN_FLAME_CENTER, INPUT);
  pinMode(PIN_FLAME_RIGHT,  INPUT);

  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT); pinMode(ENB, OUTPUT);

  pinMode(PIN_PUMP_RELAY, OUTPUT);
  pinMode(PIN_BUZZER,     OUTPUT);

  digitalWrite(PIN_PUMP_RELAY, LOW);
  digitalWrite(PIN_BUZZER, LOW);
  stopMotors();

  nozzleServo.attach(PIN_NOZZLE_SERVO);
  nozzleServo.write(90);

  Serial.begin(9600);
}

void loop() {
  bool flameLeft   = (digitalRead(PIN_FLAME_LEFT)   == LOW);
  bool flameCenter = (digitalRead(PIN_FLAME_CENTER) == LOW);
  bool flameRight  = (digitalRead(PIN_FLAME_RIGHT)  == LOW);
  int  gasLevel    = analogRead(PIN_GAS_ANALOG);

  if (gasLevel > GAS_THRESHOLD) {
    digitalWrite(PIN_BUZZER, HIGH);
  } else {
    digitalWrite(PIN_BUZZER, LOW);
  }

  if (flameCenter) {
    // Approach briefly, then activate water pump & sweeping nozzle
    moveForward();
    delay(350);
    extinguishFire();
  } else if (flameLeft) {
    turnLeft();
    delay(150);
  } else if (flameRight) {
    turnRight();
    delay(150);
  } else {
    stopMotors();
  }
}
