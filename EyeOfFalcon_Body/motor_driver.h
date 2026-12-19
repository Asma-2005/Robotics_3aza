#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include <Arduino.h>

// Controls the L298N Dual H-Bridge in 4-pin complementary PWM mode on Arduino Uno.
// Leave ENA and ENB jumpers INSTALLED on the L298N!
// Uses D5 and D6 (Timer0 PWM) so Servo (Timer1) and tone() (Timer2) never conflict.
class MotorDriver {
public:
    void begin();

    // Commands left and right wheels in range [-255 .. +255].
    // Positive = forward, Negative = reverse, 0 = stop.
    void drive(int leftSpeed, int rightSpeed);

    // Stops both motors immediately.
    void stop();

private:
    int scaleDuty(int speed, bool invert, float trim, bool &forwardOut) const;
};

#endif // MOTOR_DRIVER_H
