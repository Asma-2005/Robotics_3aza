#ifndef STATUS_LEDS_H
#define STATUS_LEDS_H

#include <Arduino.h>

// Drives the 5 mm Red LED (D10), 5 mm Clear LED (D11), and Piezo Buzzer (D12).
// Each LED must be wired in series with a 220 Ohm resistor to GND.
class StatusLeds {
public:
    void begin();
    void show(bool redOn, bool clearOn);

    // Non-blocking audio cues using Timer2 tone().
    void beepLock();
    void beepArrived();
};

#endif // STATUS_LEDS_H
