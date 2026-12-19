#include "motor_driver.h"
#include "config.h"

void MotorDriver::begin() {
    pinMode(MOTOR_L_IN1, OUTPUT);
    pinMode(MOTOR_L_IN2, OUTPUT);
    pinMode(MOTOR_R_IN3, OUTPUT);
    pinMode(MOTOR_R_IN4, OUTPUT);
    stop();
}

int MotorDriver::scaleDuty(int speed, bool invert, float trim, bool &forwardOut) const {
    if (invert) {
        speed = -speed;
    }
    if (speed > 255)  speed = 255;
    if (speed < -255) speed = -255;

    if (speed == 0) {
        forwardOut = true;
        return 0;
    }

    forwardOut = (speed > 0);
    int mag = forwardOut ? speed : -speed;
    int duty = (int)((float)mag * trim);
    if (duty > 255) duty = 255;
    if (duty < MIN_EFFECTIVE_PWM) duty = MIN_EFFECTIVE_PWM;
    return duty;
}

void MotorDriver::drive(int leftSpeed, int rightSpeed) {
    bool leftFwd = true;
    int leftDuty = scaleDuty(leftSpeed, LEFT_MOTOR_INVERT, LEFT_MOTOR_TRIM, leftFwd);

    // Left motor: IN1 = D4 (digital), IN2 = D5 (Timer0 PWM)
    if (leftDuty == 0) {
        digitalWrite(MOTOR_L_IN1, LOW);
        digitalWrite(MOTOR_L_IN2, LOW);
    } else if (leftFwd) {
        digitalWrite(MOTOR_L_IN1, HIGH);
        analogWrite(MOTOR_L_IN2, 255 - leftDuty);
    } else {
        digitalWrite(MOTOR_L_IN1, LOW);
        analogWrite(MOTOR_L_IN2, leftDuty);
    }

    bool rightFwd = true;
    int rightDuty = scaleDuty(rightSpeed, RIGHT_MOTOR_INVERT, RIGHT_MOTOR_TRIM, rightFwd);

    // Right motor: IN3 = D6 (Timer0 PWM), IN4 = D7 (digital)
    if (rightDuty == 0) {
        digitalWrite(MOTOR_R_IN3, LOW);
        digitalWrite(MOTOR_R_IN4, LOW);
    } else if (rightFwd) {
        digitalWrite(MOTOR_R_IN4, LOW);
        analogWrite(MOTOR_R_IN3, rightDuty);
    } else {
        digitalWrite(MOTOR_R_IN4, HIGH);
        analogWrite(MOTOR_R_IN3, 255 - rightDuty);
    }
}

void MotorDriver::stop() {
    digitalWrite(MOTOR_L_IN1, LOW);
    digitalWrite(MOTOR_L_IN2, LOW);
    digitalWrite(MOTOR_R_IN3, LOW);
    digitalWrite(MOTOR_R_IN4, LOW);
}
