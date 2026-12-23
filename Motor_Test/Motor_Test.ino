// Simple Motor Test for Arduino Uno R3 + L298N (4-pin complementary PWM)
// Uses the exact same pins and logic as EyeOfFalcon_Body/motor_driver.cpp.
// Keep ENA and ENB jumpers INSTALLED on the L298N!

const int MOTOR_L_IN1 = 4;  // D4 -> L298N IN1 (Left digital)
const int MOTOR_L_IN2 = 5;  // D5 -> L298N IN2 (Left PWM)
const int MOTOR_R_IN3 = 6;  // D6 -> L298N IN3 (Right PWM)
const int MOTOR_R_IN4 = 7;  // D7 -> L298N IN4 (Right digital)

const bool LEFT_INVERT  = false;
const bool RIGHT_INVERT = false;

const int TEST_SPEED = 115; // Safe PWM (0..255) for yellow TT motors

void stopMotors() {
  digitalWrite(MOTOR_L_IN1, LOW);
  digitalWrite(MOTOR_L_IN2, LOW);
  digitalWrite(MOTOR_R_IN3, LOW);
  digitalWrite(MOTOR_R_IN4, LOW);
}

void driveMotors(int leftSpeed, int rightSpeed) {
  if (LEFT_INVERT)  leftSpeed  = -leftSpeed;
  if (RIGHT_INVERT) rightSpeed = -rightSpeed;

  leftSpeed  = constrain(leftSpeed,  -255, 255);
  rightSpeed = constrain(rightSpeed, -255, 255);

  // Left motor: IN1 = D4 (digital), IN2 = D5 (PWM)
  if (leftSpeed == 0) {
    digitalWrite(MOTOR_L_IN1, LOW);
    digitalWrite(MOTOR_L_IN2, LOW);
  } else if (leftSpeed > 0) {
    digitalWrite(MOTOR_L_IN1, HIGH);
    analogWrite(MOTOR_L_IN2, 255 - leftSpeed);
  } else {
    digitalWrite(MOTOR_L_IN1, LOW);
    analogWrite(MOTOR_L_IN2, -leftSpeed);
  }

  // Right motor: IN3 = D6 (PWM), IN4 = D7 (digital)
  if (rightSpeed == 0) {
    digitalWrite(MOTOR_R_IN3, LOW);
    digitalWrite(MOTOR_R_IN4, LOW);
  } else if (rightSpeed > 0) {
    digitalWrite(MOTOR_R_IN4, LOW);
    analogWrite(MOTOR_R_IN3, rightSpeed);
  } else {
    digitalWrite(MOTOR_R_IN4, HIGH);
    analogWrite(MOTOR_R_IN3, 255 + rightSpeed);
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(MOTOR_L_IN1, OUTPUT);
  pinMode(MOTOR_L_IN2, OUTPUT);
  pinMode(MOTOR_R_IN3, OUTPUT);
  pinMode(MOTOR_R_IN4, OUTPUT);
  stopMotors();

  Serial.println("Motor Test Ready! Keep car lifted off the floor.");
  delay(2000);
}

void loop() {
  Serial.println("1) LEFT ONLY -> FORWARD");
  driveMotors(TEST_SPEED, 0);
  delay(2000);
  stopMotors();
  delay(1000);

  Serial.println("2) LEFT ONLY -> REVERSE");
  driveMotors(-TEST_SPEED, 0);
  delay(2000);
  stopMotors();
  delay(1000);

  Serial.println("3) RIGHT ONLY -> FORWARD");
  driveMotors(0, TEST_SPEED);
  delay(2000);
  stopMotors();
  delay(1000);

  Serial.println("4) RIGHT ONLY -> REVERSE");
  driveMotors(0, -TEST_SPEED);
  delay(2000);
  stopMotors();
  delay(1000);

  Serial.println("5) BOTH -> FORWARD");
  driveMotors(TEST_SPEED, TEST_SPEED);
  delay(2500);
  stopMotors();
  delay(1500);

  Serial.println("6) BOTH -> REVERSE");
  driveMotors(-TEST_SPEED, -TEST_SPEED);
  delay(2500);
  stopMotors();
  delay(2000);
}
