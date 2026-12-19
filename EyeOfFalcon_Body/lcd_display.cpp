#include "lcd_display.h"
#include "config.h"
#include <LiquidCrystal.h>
#include <stdio.h>
#include <string.h>

#if USE_LCD
static LiquidCrystal s_lcd(
    LCD_RS_PIN,
    LCD_E_PIN,
    LCD_D4_PIN,
    LCD_D5_PIN,
    LCD_D6_PIN,
    LCD_D7_PIN
);
#endif

void LcdDisplay::begin() {
#if USE_LCD
    s_lcd.begin(16, 2);
    s_lcd.clear();
    s_lcd.setCursor(0, 0);
    s_lcd.print("Eye of Falcon   ");
    s_lcd.setCursor(0, 1);
    s_lcd.print("Initializing... ");
#endif
    _lastRefreshMs = 0;
    _lastScrollMs  = 0;
    _scrollOffset  = 0;
    _wasFound      = false;
}

void LcdDisplay::update(const char *stateName, int camRelDeg, int distCm, bool found, int area) {
#if USE_LCD
    unsigned long now = millis();
    if (now - _lastRefreshMs < LCD_REFRESH_MS) {
        return;
    }
    _lastRefreshMs = now;

    if (camRelDeg < -99) camRelDeg = -99;
    if (camRelDeg >  99) camRelDeg =  99;

    char row0[17];
    char row1[17];

    // Row 0: "SCAN     A:+012 " (exactly 16 chars)
    snprintf(row0, sizeof(row0), "%-8s A:%+04d ", stateName, camRelDeg);
    row0[16] = '\0';

    if (found) {
        char distBuf[6];
        if (distCm >= 0 && distCm <= 999) {
            snprintf(distBuf, sizeof(distBuf), "%3dcm", distCm);
        } else {
            snprintf(distBuf, sizeof(distBuf), " --- ");
        }
        // Row 1: "D: 15cm R:1420  "
        snprintf(row1, sizeof(row1), "D:%s R:%-5d ", distBuf, area);
        row1[16] = '\0';
        _wasFound = true;
    } else {
        const char *msg = LCD_IDLE_MESSAGE;
        size_t msgLen = strlen(msg);

        if (_wasFound) {
            // Reset scroll cleanly to start when target disappears.
            _scrollOffset = 0;
            _lastScrollMs = now;
            _wasFound = false;
        } else if (msgLen > 0 && (now - _lastScrollMs >= LCD_SCROLL_INTERVAL_MS)) {
            _lastScrollMs = now;
            // Decrementing offset shifts the visible text smoothly to the RIGHT.
            _scrollOffset = (uint8_t)((_scrollOffset + msgLen - 1) % msgLen);
        }

        for (uint8_t i = 0; i < 16; i++) {
            row1[i] = (msgLen > 0) ? msg[(_scrollOffset + i) % msgLen] : ' ';
        }
        row1[16] = '\0';
    }

    s_lcd.setCursor(0, 0);
    s_lcd.print(row0);
    s_lcd.setCursor(0, 1);
    s_lcd.print(row1);
#else
    (void)stateName;
    (void)camRelDeg;
    (void)distCm;
    (void)found;
    (void)area;
#endif
}
