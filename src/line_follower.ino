/*
  PID Line-Following Robot
  Hardware: Arduino Nano (classic ATmega328P), QTR-8RC, TB6612FNG

  QTR-8RC sensors are read by charging each sensor output HIGH, switching
  the pin to INPUT, and timing how long it takes to discharge LOW.

  Sensor order MUST be left-to-right as viewed from the robot.
  Tune LINE_THRESHOLD_US and the PID gains on the actual track.
*/

#include <Arduino.h>

// ---------------- Motor driver: TB6612FNG ----------------
// Motor A is treated as the LEFT motor; Motor B as the RIGHT motor.
const uint8_t PWM_A = 5;
const uint8_t PWM_B = 9;
const uint8_t AIN1 = 6;
const uint8_t AIN2 = 7;
const uint8_t BIN1 = 10;
const uint8_t BIN2 = 11;
const uint8_t STBY_PIN = A2;  // Connect TB6612FNG STBY to Arduino A2.

// ---------------- QTR-8RC sensor array ----------------
// A0 and A1 are used as digital I/O pins. A6/A7 are NOT used because
// they are analog-input-only on the classic Arduino Nano.
const uint8_t SENSOR_COUNT = 8;
const uint8_t SENSOR_PINS[SENSOR_COUNT] = {
  2, 3, 4, 8, 12, 13, A0, A1
};

const uint16_t SENSOR_TIMEOUT_US = 2500;
const uint16_t LINE_THRESHOLD_US = 1000; // Adjust after testing your track.

// ---------------- Control parameters ----------------
const int BASE_SPEED = 130;             // PWM range: 0..255
const float KP = 35.0f;
const float KI = 0.0f;
const float KD = 0.8f;

const uint32_t LOOP_PERIOD_US = 10000UL; // 100 Hz nominal control loop
const float INTEGRAL_LIMIT = 20.0f;
const int MAX_CORRECTION = 180;

// Set to true if the corresponding motor runs backwards for a positive command.
const bool LEFT_MOTOR_INVERTED = false;
const bool RIGHT_MOTOR_INVERTED = false;

// ---------------- Runtime state ----------------
uint16_t sensorValues[SENSOR_COUNT];
float lastError = 0.0f;
float integral = 0.0f;
float lastPosition = 3.5f;
bool lineDetected = false;
uint32_t lastLoopTimeUs = 0;

// Read all eight RC sensors. A larger discharge time generally indicates
// a darker surface for the common black-line-on-white-track arrangement.
void readQTR8RC() {
  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    pinMode(SENSOR_PINS[i], OUTPUT);
    digitalWrite(SENSOR_PINS[i], HIGH);
  }

  delayMicroseconds(10);

  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    pinMode(SENSOR_PINS[i], INPUT);
    sensorValues[i] = SENSOR_TIMEOUT_US;
  }

  bool pending[SENSOR_COUNT];
  uint8_t remaining = SENSOR_COUNT;

  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    pending[i] = true;
  }

  const uint32_t startTime = micros();

  while (remaining > 0) {
    const uint32_t elapsed = micros() - startTime;

    if (elapsed >= SENSOR_TIMEOUT_US) {
      break;
    }

    for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
      if (pending[i] && digitalRead(SENSOR_PINS[i]) == LOW) {
        sensorValues[i] = (uint16_t)elapsed;
        pending[i] = false;
        remaining--;
      }
    }
  }
}

// Estimate line position from 0 (far left) to 7 (far right).
// Only readings above LINE_THRESHOLD_US contribute to the weighted average.
float readLinePosition() {
  readQTR8RC();

  uint32_t weightedSum = 0;
  uint32_t strengthSum = 0;

  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    if (sensorValues[i] > LINE_THRESHOLD_US) {
      const uint16_t strength = sensorValues[i] - LINE_THRESHOLD_US;
      weightedSum += (uint32_t)i * strength;
      strengthSum += strength;
    }
  }

  if (strengthSum == 0) {
    lineDetected = false;
    return lastPosition;
  }

  lineDetected = true;
  lastPosition = (float)weightedSum / (float)strengthSum;
  return lastPosition;
}

// Signed speed controls direction; analogWrite always receives 0..255.
void setMotor(uint8_t pwmPin, uint8_t in1, uint8_t in2,
              int speed, bool inverted) {
  speed = constrain(speed, -255, 255);

  if (inverted) {
    speed = -speed;
  }

  if (speed > 0) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    analogWrite(pwmPin, speed);
  } else if (speed < 0) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    analogWrite(pwmPin, -speed);
  } else {
    analogWrite(pwmPin, 0);
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW); // Coast/standby for this motor channel.
  }
}

void moveMotors(int leftSpeed, int rightSpeed) {
  setMotor(PWM_A, AIN1, AIN2, leftSpeed, LEFT_MOTOR_INVERTED);
  setMotor(PWM_B, BIN1, BIN2, rightSpeed, RIGHT_MOTOR_INVERTED);
}

// If the line is lost, rotate slowly toward the last known line side.
void searchForLine() {
  integral = 0.0f;

  if (lastError >= 0.0f) {
    moveMotors(85, -85);
  } else {
    moveMotors(-85, 85);
  }
}

void setup() {
  pinMode(PWM_A, OUTPUT);
  pinMode(PWM_B, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);

  pinMode(STBY_PIN, OUTPUT);
  digitalWrite(STBY_PIN, HIGH); // Enable TB6612FNG.

  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    pinMode(SENSOR_PINS[i], INPUT);
  }

  Serial.begin(9600);
  moveMotors(0, 0);
  lastLoopTimeUs = micros();
}

void loop() {
  const uint32_t now = micros();
  const uint32_t elapsedUs = now - lastLoopTimeUs;

  if (elapsedUs < LOOP_PERIOD_US) {
    return;
  }

  lastLoopTimeUs = now;
  const float dt = elapsedUs / 1000000.0f;

  const float position = readLinePosition();

  if (!lineDetected) {
    searchForLine();
    return;
  }

  // Sensor index increases from left to right.
  // Positive error means the line is to the robot's right.
  const float error = position - 3.5f;

  integral += error * dt;
  integral = constrain(integral, -INTEGRAL_LIMIT, INTEGRAL_LIMIT);

  const float derivative = (error - lastError) / dt;
  float correction = KP * error + KI * integral + KD * derivative;
  correction = constrain(correction, (float)-MAX_CORRECTION,
                         (float)MAX_CORRECTION);

  lastError = error;

  // Positive error: speed up left wheel and slow down right wheel.
  const int leftSpeed = constrain((int)(BASE_SPEED + correction), -255, 255);
  const int rightSpeed = constrain((int)(BASE_SPEED - correction), -255, 255);

  moveMotors(leftSpeed, rightSpeed);
}
