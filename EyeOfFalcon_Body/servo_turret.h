#ifndef SERVO_TURRET_H
#define SERVO_TURRET_H

#include <Arduino.h>
#include <Servo.h>

// Non-blocking pan turret driver for the SG90 micro servo on D9.
// Uses a smooth 1-degree glide interval to avoid sudden current spikes on 5V.
// Sign convention (relative to center): NEGATIVE (-) = LEFT, POSITIVE (+) = RIGHT.
class ServoTurret {
public:
    void begin();

    // Advances the servo by at most 1 degree per _intervalMs toward _targetDeg.
    void update();

    // Sets target relative to forward center [-85 .. +85] (- = left, + = right).
    void setTargetRelDeg(int relDeg);

    // Shifts target relative to current angle (- = left, + = right).
    void moveRelativeDeg(int deltaDeg);

    // Freezes target at current position.
    void stop();

    void setStepIntervalMs(unsigned long intervalMs);

    // Returns current angle relative to forward center [-85 .. +85].
    int getRelAngleDeg() const;
    int getServoDeg()    const { return _currentDeg; }

    bool atTarget() const { return _currentDeg == _targetDeg; }

private:
    Servo         _servo;
    int           _currentDeg = 90;
    int           _targetDeg  = 90;
    unsigned long _intervalMs = 20UL;
    unsigned long _lastMoveMs = 0;

    int clampServoDeg(int deg) const;
    int relToServoDeg(int relDeg) const;
    int servoToRelDeg(int servoDeg) const;
};

#endif // SERVO_TURRET_H
