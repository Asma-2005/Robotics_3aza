#include "distance_sensor.h"
#include "config.h"

void DistanceSensor::begin() {
    pinMode(US_TRIG_PIN, OUTPUT);
    pinMode(US_ECHO_PIN, INPUT);
    digitalWrite(US_TRIG_PIN, LOW);
    _filteredCm = -1;
}

void DistanceSensor::update() {
    unsigned long now = millis();
    if (now - _lastPingMs < 60UL) {
        return;
    }
    _lastPingMs = now;

    digitalWrite(US_TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(US_TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(US_TRIG_PIN, LOW);

    // 15 ms timeout (~258 cm max) keeps servo & serial loop responsive.
    unsigned long durationUs = pulseIn(US_ECHO_PIN, HIGH, 15000UL);
    int cm = -1;
    if (durationUs > 0UL) {
        cm = (int)(durationUs / 58UL);
        if (cm < MIN_VALID_DIST_CM || cm > MAX_VALID_DIST_CM) {
            cm = -1;
        }
    }

    if (cm < 0) {
        // Reset filter if target is out of range.
        _validCount = 0;
        _filteredCm = -1;
        return;
    }

    _samples[_sampleIdx] = cm;
    _sampleIdx = (_sampleIdx + 1) % 3;
    if (_validCount < 3) {
        _validCount++;
    }

    if (_validCount < 3) {
        _filteredCm = cm;
    } else {
        _filteredCm = computeMedian();
    }
}

int DistanceSensor::computeMedian() const {
    int a = _samples[0];
    int b = _samples[1];
    int c = _samples[2];

    if (a > b) { int t = a; a = b; b = t; }
    if (b > c) { int t = b; b = c; c = t; }
    if (a > b) { int t = a; a = b; b = t; }
    return b;
}
