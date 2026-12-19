#ifndef RED_DETECTOR_H
#define RED_DETECTOR_H

#include <Arduino.h>
#include <esp_camera.h>

// Summary of red detection for a single camera frame.
struct RedTarget {
    bool    found;    // true when red pixel area >= MIN_RED_AREA
    int     cx;       // Horizontal centroid in pixels [0 .. width-1]
    int     cy;       // Vertical centroid in pixels [0 .. height-1]
    int     area;     // Count of filtered red pixels
    int     errX;     // Normalized horizontal error [-100 .. +100] (- = left, + = right)
    uint8_t centerR;  // Red channel of center pixel (for exam-room calibration)
    uint8_t centerG;  // Green channel of center pixel
    uint8_t centerB;  // Blue channel of center pixel
};

// Decodes a big-endian RGB565 pixel (OV2640 byte order: hi byte then lo byte)
// into 8-bit R, G, B channels [0..255].
void decodeRGB565(uint8_t hi, uint8_t lo, uint8_t &r, uint8_t &g, uint8_t &b);

// Returns true if (r, g, b) satisfies the exam-room red filter rules.
bool isRedPixel(uint8_t r, uint8_t g, uint8_t b);

// Scans an RGB565 camera frame and returns centroid, area, and center-pixel RGB.
RedTarget detectRedTarget(const camera_fb_t *fb);

#endif // RED_DETECTOR_H
