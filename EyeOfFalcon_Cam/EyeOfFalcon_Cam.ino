/*
 * ============================================================================
 * Project 4 · Advanced: Eye of the Falcon — Board 1 (AI-Thinker ESP32-CAM)
 * ============================================================================
 * Hardware:
 *   Classic AI-Thinker ESP32-CAM (OV2640) programmed via ESP32-CAM-MB
 *   micro-USB adapter board.
 *
 * Role:
 *   Captures 160x120 RGB565 frames from the OV2640 sensor, filters for red
 *   pixels, computes centroid (cx, cy) and pixel area, and streams packets to
 *   Board 2 (Arduino Uno R3) over UART at 9600 baud (U0T -> Uno D0 RX):
 *       $R,<found>,<cx>,<cy>,<area>\n
 *
 * File Map (Arduino IDE tabs):
 *   - config.h          : AI-Thinker camera pins, UART settings, red thresholds
 *   - camera_setup.h/cpp: OV2640 initialization and sensor settings
 *   - red_detector.h/cpp: RGB565 decoding, red filter, centroid & area math
 *   - serial_sender.h/cpp: Packet transmission & USB calibration telemetry
 *
 * Credits:
 *   - Espressif Systems `arduino-esp32` core & `esp_camera` (`esp32-camera`)
 *     driver library.
 * ============================================================================
 */

#include <Arduino.h>
#include "config.h"
#include "camera_setup.h"
#include "red_detector.h"
#include "serial_sender.h"

static bool s_cameraReady = false;

static void setStatusLed(bool on) {
    if (STATUS_LED_PIN < 0) {
        return;
    }
    bool level = STATUS_LED_ACTIVE_LOW ? !on : on;
    digitalWrite(STATUS_LED_PIN, level ? HIGH : LOW);
}

void setup() {
    initSerialLink();

    // Keep the bright white flash LED off so it doesn't wash out red colors.
    if (FLASH_LED_PIN >= 0) {
        pinMode(FLASH_LED_PIN, OUTPUT);
        digitalWrite(FLASH_LED_PIN, LOW);
    }

    if (STATUS_LED_PIN >= 0) {
        pinMode(STATUS_LED_PIN, OUTPUT);
        setStatusLed(false);
    }

    Serial.println("\n#DBG === Eye of the Falcon: Board 1 (AI-Thinker ESP32-CAM) ===");
    s_cameraReady = initCamera();

    if (!s_cameraReady) {
        Serial.println("#DBG [CAM] ERROR: Camera init failed. Check ribbon cable & AI-Thinker board selection.");
    } else {
        Serial.println("#DBG [CAM] Camera ready. Streaming red target packets...");
        Serial.println("#DBG [CAM] Tip: Type 'd' in Serial Monitor to toggle debug telemetry.");
    }
}

void loop() {
    if (!s_cameraReady) {
        // Send safe "not found" heartbeat so Board 2 stays aware link is alive.
        RedTarget empty = { false, 0, 0, 0, 0, 0, 0, 0 };
        sendTargetPacket(empty);
        delay(200);
        return;
    }

    camera_fb_t *fb = esp_camera_fb_get();
    if (fb == nullptr) {
        delay(10);
        return;
    }

    RedTarget target = detectRedTarget(fb);

    // Return the frame buffer immediately so the next DMA capture is not blocked.
    esp_camera_fb_return(fb);

    static unsigned long s_lastSendMs = 0;
    unsigned long nowMs = millis();
    if (nowMs - s_lastSendMs >= MIN_SEND_INTERVAL_MS) {
        s_lastSendMs = nowMs;
        sendTargetPacket(target);
    }

    setStatusLed(target.found);
    handleDebugTelemetry(target);
}
