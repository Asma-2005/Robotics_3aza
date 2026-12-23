// Simple SG90 Servo Test for Arduino Uno R3 (camera pan turret on D9)
// Uses the exact same pin, limits, and smooth 1-degree stepping as EyeOfFalcon_Body.

#include <Servo.h>

const int SERVO_PIN     = 9;   // D9 -> SG90 signal wire
const int SERVO_CENTER  = 90;  // Straight ahead
const int SERVO_MIN     = 5;   // Left limit
const int SERVO_MAX     = 175; // Right limit
const int STEP_DELAY_MS = 16;  // Smooth 1-degree glide to avoid 5V spikes

Servo turretServo;
int currentDeg = SERVO_CENTER;

void smoothMove(int targetDeg) {
  targetDeg = constrain(targetDeg, SERVO_MIN, SERVO_MAX);
  while (currentDeg != targetDeg) {
    if (targetDeg > currentDeg) {
      currentDeg++;
    } else {
      currentDeg--;
    }
    turretServo.write(currentDeg);
    delay(STEP_DELAY_MS);
  }
}

void setup() {
  Serial.begin(9600);
  turretServo.attach(SERVO_PIN);
  turretServo.write(SERVO_CENTER);
  currentDeg = SERVO_CENTER;

  Serial.println("Servo Test Ready! Centered at 90 deg.");
  delay(1500);
}

void loop() {
  Serial.println("Center (90 deg)");
  smoothMove(SERVO_CENTER);
  delay(1500);

  Serial.println("Sweep LEFT (5 deg)");
  smoothMove(SERVO_MIN);
  delay(1000);

  Serial.println("Sweep RIGHT (175 deg)");
  smoothMove(SERVO_MAX);
  delay(1000);
}
