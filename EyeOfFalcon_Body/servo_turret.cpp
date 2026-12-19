#include "servo_turret.h"
#include "config.h"

void ServoTurret::begin() {
    _servo.attach(SERVO_PIN);
    _currentDeg = SERVO_CENTER_DEG;
    _targetDeg  = SERVO_CENTER_DEG;
    _intervalMs = SERVO_SCAN_INTERVAL_MS;
    _lastMoveMs = millis();
    _servo.write(_currentDeg);
}

int ServoTurret::clampServoDeg(int deg) const {
    if (deg < SERVO_MIN_DEG) return SERVO_MIN_DEG;
    if (deg > SERVO_MAX_DEG) return SERVO_MAX_DEG;
    return deg;
}

int ServoTurret::relToServoDeg(int relDeg) const {
    int raw = SERVO_INVERT ? (SERVO_CENTER_DEG - relDeg) : (SERVO_CENTER_DEG + relDeg);
    return clampServoDeg(raw);
}

int ServoTurret::servoToRelDeg(int servoDeg) const {
    int diff = servoDeg - SERVO_CENTER_DEG;
    return SERVO_INVERT ? -diff : diff;
}

void ServoTurret::setTargetRelDeg(int relDeg) {
    _targetDeg = relToServoDeg(relDeg);
}

void ServoTurret::moveRelativeDeg(int deltaDeg) {
    int currentRel = servoToRelDeg(_currentDeg);
    _targetDeg = relToServoDeg(currentRel + deltaDeg);
}

void ServoTurret::stop() {
    _targetDeg = _currentDeg;
}

void ServoTurret::setStepIntervalMs(unsigned long intervalMs) {
    _intervalMs = (intervalMs < 8UL) ? 8UL : intervalMs;
}

void ServoTurret::update() {
    if (_currentDeg == _targetDeg) {
        return;
    }

    unsigned long now = millis();
    if (now - _lastMoveMs < _intervalMs) {
        return;
    }
    _lastMoveMs = now;

    if (_targetDeg > _currentDeg) {
        _currentDeg++;
    } else {
        _currentDeg--;
    }

    _currentDeg = clampServoDeg(_currentDeg);
    _servo.write(_currentDeg);
}

int ServoTurret::getRelAngleDeg() const {
    return servoToRelDeg(_currentDeg);
}
