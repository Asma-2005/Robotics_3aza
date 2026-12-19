#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include <Arduino.h>

// 1602 LCD (4-bit parallel mode on A0-A5):
// - When no red target is seen: shows state/angle on Row 0 and scrolls the
//   idle message smoothly to the right on Row 1.
// - When red target is seen: shows live state, pan angle, ultrasonic distance
//   (cm), and red pixel area.
class LcdDisplay {
public:
    void begin();
    void update(const char *stateName, int camRelDeg, int distCm, bool found, int area);

private:
    unsigned long _lastRefreshMs = 0;
    unsigned long _lastScrollMs  = 0;
    uint8_t       _scrollOffset  = 0;
    bool          _wasFound      = false;
};

#endif // LCD_DISPLAY_H
