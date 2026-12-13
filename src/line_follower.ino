#define pwmA 5
#define pwmB 9
#define Ain1 6
#define Ain2 7
#define Bin1 10
#define Bin2 11

#define NUM_SENSORS 8
int sensorPins[NUM_SENSORS] = {A0, A1, A2, A3, A4, A5, A6, A7};
int sensorValues[NUM_SENSORS];

int baseSpeed = 190;
int kp = 75, ki = 0.001, kd = 30; // PID constants
int lastError = 0;
int integral = 0; // Integral term

// Threshold to determine if a sensor detects a dark line or light surface
int threshold = 800;

void setup() {
 pinMode(pwmA, OUTPUT);
 pinMode(pwmB, OUTPUT);
 pinMode(Ain1, OUTPUT);
 pinMode(Ain2, OUTPUT);
 pinMode(Bin1, OUTPUT);
 pinMode(Bin2, OUTPUT);
 Serial.begin(9600);
}

void loop() {
 int position = readSensors();
 int error = position - (NUM_SENSORS - 1) / 2;

 integral += error;
 int derivative = error - lastError;
 int correction = kp * error + ki * integral + kd * derivative;
 lastError = error;

 if (abs(error) > 4) {
   sharpTurn(error);
 } else {
   int leftSpeed = constrain(baseSpeed - correction, 0, 255);
   int rightSpeed = constrain(baseSpeed + correction, 0, 255);
   moveMotors(leftSpeed, rightSpeed);
 }
}

int readSensors() {
 int weightedSum = 0;
 int sum = 0;
 for (int i = 0; i < NUM_SENSORS; i++) {
   sensorValues[i] = analogRead(sensorPins[i]);
   if (sensorValues[i] > threshold) {
     weightedSum += i * sensorValues[i];
     sum += sensorValues[i];
   }
 }
 return sum > 0 ? weightedSum / sum : (NUM_SENSORS - 1) / 2;
}

void moveMotors(int left, int right) {
 analogWrite(pwmA, left);
 analogWrite(pwmB, right);
 digitalWrite(Ain1, left > 0);
 digitalWrite(Ain2, left == 0);
 digitalWrite(Bin1, right > 0);
 digitalWrite(Bin2, right == 0);
}

void sharpTurn(int error) {
 int leftSpeed = 0;
 int rightSpeed = 0;
 if (error > 0) {
   leftSpeed = baseSpeed;
   rightSpeed = -baseSpeed*1.5;
 } else {
   leftSpeed = -baseSpeed*1.5;
   rightSpeed = baseSpeed;
 }
 moveMotors(leftSpeed, rightSpeed);
}
