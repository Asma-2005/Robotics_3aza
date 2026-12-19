#ifndef DISTANCE_SENSOR_H
#define DISTANCE_SENSOR_H

#include <Arduino.h>

// HC-SR04 ultrasonic distance sensor on D2 (ECHO) and D3 (TRIG).
// Uses a 3-sample median filter to reject stray echo spikes.
class DistanceSensor {
public:
    void begin();

    // Triggers a reading every ~60 ms without blocking the control loop.
    void update();

    // Returns filtered distance in cm, or -1 if out of range / no echo.
    int getDistanceCm() const { return _filteredCm; }

private:
    unsigned long _lastPingMs  = 0;
    int           _samples[3]  = { -1, -1, -1 };
    uint8_t       _sampleIdx   = 0;
    uint8_t       _validCount  = 0;
    int           _filteredCm  = -1;

    int computeMedian() const;
};

#endif // DISTANCE_SENSOR_H
