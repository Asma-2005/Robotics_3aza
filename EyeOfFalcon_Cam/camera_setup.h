#ifndef CAMERA_SETUP_H
#define CAMERA_SETUP_H

#include <Arduino.h>
#include <esp_camera.h>

// Initializes the OV2640 camera in QQVGA (160x120) RGB565 mode, applies
// orientation/sensor tuning, and discards initial auto-exposure warmup frames.
// Returns true on success, false if camera initialization failed.
bool initCamera();

#endif // CAMERA_SETUP_H
