#ifndef ROBOT_CONTROLLER_H
#define ROBOT_CONTROLLER_H

#include <Arduino.h>
#include "serial_receiver.h"
#include "servo_turret.h"
#include "motor_driver.h"
#include "distance_sensor.h"
#include "status_leds.h"
#include "lcd_display.h"

enum RobotState {
    STATE_SCAN,
    STATE_ALIGN,
    STATE_APPROACH,
    STATE_ARRIVED
};

// Coordinates the pan servo scanner, wheel steering, LEDs/buzzer, LCD, and
// HC-SR04 ultrasonic stopping logic.
class RobotController {
public:
    RobotController(ServoTurret    &turret,
                    MotorDriver    &motors,
                    DistanceSensor &distance,
                    StatusLeds     &leds,
                    LcdDisplay     &lcd);

    void begin();

    // Runs one non-blocking tick of the state machine.
    void update(const SerialReceiver &receiver, bool gotNewFrame);

    RobotState  getState() const { return _state; }
    const char *getStateName() const;

private:
    ServoTurret    &_turret;
    MotorDriver    &_motors;
    DistanceSensor &_distance;
    StatusLeds     &_leds;
    LcdDisplay     &_lcd;

    RobotState    _state            = STATE_SCAN;
    int           _scanDir          = 1;     // +1 = right, -1 = left
    int           _lastKnownDir     = 1;     // Remember last side goal was seen on
    int           _alignDir         = 1;     // +1 = pivot right, -1 = pivot left
    int           _confirmCount     = 0;
    int           _stopConfirmCount = 0;
    unsigned long _lastSeenMs       = 0;
    unsigned long _lastTelemetryMs  = 0;
    unsigned long _alignEnterMs     = 0;
    unsigned long _pulseStartMs     = 0;
    bool          _pulseActive      = false;

    void enterState(RobotState next);
    void handleScan(const CamPacket &pkt, bool gotNewFrame);
    void handleAlign(const CamPacket &pkt, bool gotNewFrame, unsigned long nowMs);
    void handleApproach(const CamPacket &pkt, bool gotNewFrame, unsigned long nowMs);
    void handleArrived(const CamPacket &pkt, bool gotNewFrame, unsigned long nowMs);

    void trackCameraOnTarget(const CamPacket &pkt);
    bool isTargetCloseEnough(const CamPacket &pkt, int distCm) const;
    bool isTargetFarEnoughToResume(const CamPacket &pkt, int distCm) const;
    void updateLastKnownDir(const CamPacket &pkt);
    void printTelemetry(const CamPacket &pkt, int distCm, unsigned long nowMs);
};

#endif // ROBOT_CONTROLLER_H
