#include "robot_controller.h"
#include "config.h"
#include <stdio.h>
#include <stdlib.h>

RobotController::RobotController(ServoTurret    &turret,
                                 MotorDriver    &motors,
                                 DistanceSensor &distance,
                                 StatusLeds     &leds,
                                 LcdDisplay     &lcd)
    : _turret(turret),
      _motors(motors),
      _distance(distance),
      _leds(leds),
      _lcd(lcd) {}

void RobotController::begin() {
    _scanDir = 1;
    _lastKnownDir = 1;
    enterState(STATE_SCAN);
}

const char *RobotController::getStateName() const {
    switch (_state) {
        case STATE_SCAN:     return "SCAN";
        case STATE_ALIGN:    return "ALIGN";
        case STATE_APPROACH: return "APPROACH";
        case STATE_ARRIVED:  return "ARRIVED";
        default:             return "UNKNOWN";
    }
}

void RobotController::enterState(RobotState next) {
    _state = next;
    _confirmCount = 0;
    _stopConfirmCount = 0;

    switch (next) {
        case STATE_SCAN:
            _motors.stop();
            _turret.setStepIntervalMs(SERVO_SCAN_INTERVAL_MS);
            _scanDir = _lastKnownDir;
            _turret.setTargetRelDeg(_scanDir * 85);
            // Red LED OFF, Clear LED ON while scanning
            _leds.show(false, true);
            break;

        case STATE_ALIGN:
            _motors.stop();
            _turret.setStepIntervalMs(SERVO_TRACK_INTERVAL_MS);
            _alignDir = _lastKnownDir;
            _alignEnterMs = millis();
            _pulseStartMs = _alignEnterMs;
            _pulseActive = false;
            // Center the camera straight ahead; chassis pulse-turns to face the goal.
            _turret.setTargetRelDeg(0);
            // Red LED ON, Clear LED OFF when locked on goal
            _leds.show(true, false);
            break;

        case STATE_APPROACH:
            _turret.setStepIntervalMs(SERVO_TRACK_INTERVAL_MS);
            _leds.show(true, false);
            break;

        case STATE_ARRIVED:
            _motors.stop();
            _turret.setStepIntervalMs(SERVO_TRACK_INTERVAL_MS);
            // Both LEDs ON when stopped 10-20 cm from goal
            _leds.show(true, true);
            break;
    }
}

void RobotController::update(const SerialReceiver &receiver, bool gotNewFrame) {
    unsigned long nowMs = millis();
    const CamPacket &pkt = receiver.getLatest();

    // Update "last seen" timestamp whenever a fresh frame actually sees red.
    if (gotNewFrame && pkt.found && pkt.area >= MIN_TRACK_AREA) {
        _lastSeenMs = nowMs;
        updateLastKnownDir(pkt);
    }

    // Safety guard: if camera link drops during tracking/driving, stop and scan.
    if (_state != STATE_SCAN && !receiver.isLinkAlive(nowMs)) {
        enterState(STATE_SCAN);
    }

    switch (_state) {
        case STATE_SCAN:
            handleScan(pkt, gotNewFrame);
            break;
        case STATE_ALIGN:
            handleAlign(pkt, gotNewFrame, nowMs);
            break;
        case STATE_APPROACH:
            handleApproach(pkt, gotNewFrame, nowMs);
            break;
        case STATE_ARRIVED:
            handleArrived(pkt, gotNewFrame, nowMs);
            break;
    }

    int distCm = _distance.getDistanceCm();
    _lcd.update(getStateName(), _turret.getRelAngleDeg(), distCm, pkt.found, pkt.area);
    printTelemetry(pkt, distCm, nowMs);
}

void RobotController::handleScan(const CamPacket &pkt, bool gotNewFrame) {
    _motors.stop();

    if (gotNewFrame) {
        if (pkt.found && pkt.area >= MIN_TRACK_AREA) {
            _confirmCount++;
            _turret.stop();
            trackCameraOnTarget(pkt);

            if (_confirmCount >= CONFIRM_FRAMES) {
                _lastSeenMs = millis();
                _leds.beepLock();
                enterState(STATE_ALIGN);
                return;
            }
        } else {
            _confirmCount = 0;
        }
    }

    // Sweep smoothly back and forth between -85 deg (left) and +85 deg (right).
    if (_confirmCount == 0 && _turret.atTarget()) {
        _scanDir = (_turret.getRelAngleDeg() >= 0) ? -1 : 1;
        _turret.setTargetRelDeg(_scanDir * 85);
    }
}

void RobotController::handleAlign(const CamPacket &pkt, bool gotNewFrame, unsigned long nowMs) {
    // Safety timeout: if chassis still can't face the target, re-scan.
    if (nowMs - _alignEnterMs > ALIGN_TIMEOUT_MS) {
        _motors.stop();
        enterState(STATE_SCAN);
        return;
    }

    // Step 1: Wait until the pan servo finishes returning to 0 deg (straight ahead).
    if (!_turret.atTarget()) {
        _motors.stop();
        _pulseStartMs = nowMs;
        _pulseActive = false;
        return;
    }

    // Step 2: Check fresh camera frames looking straight ahead.
    if (gotNewFrame && pkt.found && pkt.area >= MIN_TRACK_AREA) {
        if (abs(pkt.errX) <= ALIGN_EXIT_ERRX) {
            _motors.stop();
            _lastSeenMs = nowMs;
            enterState(STATE_APPROACH);
            return;
        }
        _alignDir = (pkt.errX > 0) ? 1 : -1;
    }

    // Step 3: Short pivot pulses + settle pauses so chassis never overshoots.
    bool targetInView = pkt.found && (nowMs - _lastSeenMs < 250UL);
    unsigned long onMs = targetInView ? ALIGN_FINE_PULSE_MS : ALIGN_PULSE_MS;
    unsigned long elapsed = nowMs - _pulseStartMs;

    if (_pulseActive) {
        if (elapsed >= onMs) {
            _motors.stop();
            _pulseActive = false;
            _pulseStartMs = nowMs;
        } else {
            int spd = targetInView ? PIVOT_MIN_SPEED : PIVOT_MAX_SPEED;
            if (_alignDir > 0) {
                _motors.drive(spd, -spd);
            } else {
                _motors.drive(-spd, spd);
            }
        }
    } else {
        _motors.stop();
        if (elapsed >= ALIGN_PAUSE_MS) {
            _pulseActive = true;
            _pulseStartMs = nowMs;
        }
    }
}

void RobotController::handleApproach(const CamPacket &pkt, bool gotNewFrame, unsigned long nowMs) {
    if (nowMs - _lastSeenMs > LOST_TIMEOUT_MS) {
        enterState(STATE_SCAN);
        return;
    }

    if (gotNewFrame && pkt.found) {
        trackCameraOnTarget(pkt);
    }

    int distCm = _distance.getDistanceCm();

    // Primary stopping check: HC-SR04 ultrasonic distance (10-20 cm target window).
    if (isTargetCloseEnough(pkt, distCm)) {
        _stopConfirmCount++;
        if (_stopConfirmCount >= STOP_CONFIRM_FRAMES) {
            _leds.beepArrived();
            enterState(STATE_ARRIVED);
            return;
        }
    } else {
        _stopConfirmCount = 0;
    }

    int camRelDeg = _turret.getRelAngleDeg();
    if (abs(camRelDeg) > BODY_REALIGN_DEG) {
        // Goal shifted sharply to the side ("Catch Me If You Can"): pivot first.
        enterState(STATE_ALIGN);
        return;
    }

    // Slow down smoothly within SLOW_DIST_CM (35 cm).
    bool closeZone = (distCm >= MIN_VALID_DIST_CM && distCm <= SLOW_DIST_CM);
    int forwardSpeed = closeZone ? SLOW_DRIVE_SPEED : BASE_DRIVE_SPEED;

    // Differential steering combines servo pan angle and in-frame pixel offset.
    int errX = pkt.found ? pkt.errX : 0;
    int steer = (int)((float)camRelDeg * STEER_KP_ANGLE + (float)errX * STEER_KP_PIXEL);

    int leftSpeed  = constrain(forwardSpeed + steer, -MAX_WHEEL_PWM, MAX_WHEEL_PWM);
    int rightSpeed = constrain(forwardSpeed - steer, -MAX_WHEEL_PWM, MAX_WHEEL_PWM);
    _motors.drive(leftSpeed, rightSpeed);
}

void RobotController::handleArrived(const CamPacket &pkt, bool gotNewFrame, unsigned long nowMs) {
    _motors.stop();

    if (nowMs - _lastSeenMs > LOST_TIMEOUT_MS) {
        enterState(STATE_SCAN);
        return;
    }

    if (gotNewFrame && pkt.found) {
        trackCameraOnTarget(pkt);
    }

    int distCm    = _distance.getDistanceCm();
    int camRelDeg = _turret.getRelAngleDeg();

    // If the movable goal shifts away or moves far off-axis, resume chasing!
    if (abs(camRelDeg) > BODY_REALIGN_DEG) {
        enterState(STATE_ALIGN);
    } else if (gotNewFrame && pkt.found && isTargetFarEnoughToResume(pkt, distCm)) {
        enterState(STATE_APPROACH);
    }
}

void RobotController::trackCameraOnTarget(const CamPacket &pkt) {
    if (!pkt.found) {
        return;
    }

    if (abs(pkt.errX) <= CAM_ERR_DEADBAND) {
        _turret.stop();
        return;
    }

    // Convert normalized pixel error (-100..+100) into pan servo degrees.
    float errDeg = ((float)pkt.errX * (CAM_HFOV_DEG * 0.5f)) / 100.0f;
    int deltaDeg = (int)(errDeg * CAM_TRACK_GAIN);

    // Ensure at least 1 degree outside the deadband to track slow target motion.
    if (deltaDeg == 0) {
        deltaDeg = (pkt.errX > 0) ? 1 : -1;
    }

    _turret.moveRelativeDeg(deltaDeg);
}

bool RobotController::isTargetCloseEnough(const CamPacket &pkt, int distCm) const {
    bool usClose = (distCm >= MIN_VALID_DIST_CM && distCm <= STOP_DIST_CM);
#if USE_AREA_STOP_BACKUP
    bool areaClose = (pkt.found && pkt.area >= STOP_RED_AREA);
    return usClose || areaClose;
#else
    (void)pkt;
    return usClose;
#endif
}

bool RobotController::isTargetFarEnoughToResume(const CamPacket &pkt, int distCm) const {
    (void)pkt;
    // Ignore transient -1 ultrasonic misses so the car never lunges into the goal after arriving.
    return (distCm >= RESUME_DIST_CM);
}

void RobotController::updateLastKnownDir(const CamPacket &pkt) {
    int frameDeg = (int)(((float)pkt.errX * (CAM_HFOV_DEG * 0.5f)) / 100.0f);
    int totalDeg = _turret.getRelAngleDeg() + frameDeg;
    if (totalDeg != 0) {
        _lastKnownDir = (totalDeg > 0) ? 1 : -1;
    }
}

void RobotController::printTelemetry(const CamPacket &pkt, int distCm, unsigned long nowMs) {
    if (nowMs - _lastTelemetryMs < TELEMETRY_INTERVAL_MS) {
        return;
    }
    _lastTelemetryMs = nowMs;

    char line[72];
    snprintf(
        line,
        sizeof(line),
        "[BODY] %-8s cam=%+4d | f=%d errX=%+4d area=%5d | d=%dcm",
        getStateName(),
        _turret.getRelAngleDeg(),
        pkt.found ? 1 : 0,
        pkt.errX,
        pkt.area,
        distCm
    );
    Serial.println(line);
}
