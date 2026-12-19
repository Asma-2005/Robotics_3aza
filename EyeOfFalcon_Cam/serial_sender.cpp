#include "serial_sender.h"
#include "config.h"

static bool s_debugEnabled = DEBUG_DEFAULT_ON;
static unsigned long s_lastDebugMs = 0;

void initSerialLink() {
    Serial.begin(LINK_BAUD);
    delay(200);

#if USE_UART0_FOR_LINK == 0
    Serial1.begin(LINK_BAUD, SERIAL_8N1, LINK_RX_PIN, LINK_TX_PIN);
#endif
}

void sendTargetPacket(const RedTarget &t) {
    char packet[48];
    int len = snprintf(
        packet,
        sizeof(packet),
        "$R,%d,%d,%d,%d\n",
        t.found ? 1 : 0,
        t.cx,
        t.cy,
        t.area
    );

    if (len <= 0 || len >= (int)sizeof(packet)) {
        return;
    }

#if USE_UART0_FOR_LINK == 1
    Serial.write((const uint8_t *)packet, (size_t)len);
#else
    Serial1.write((const uint8_t *)packet, (size_t)len);
#endif
}

void handleDebugTelemetry(const RedTarget &t) {
    while (Serial.available() > 0) {
        char c = (char)Serial.read();
        if (c == 'd' || c == 'D') {
            s_debugEnabled = !s_debugEnabled;
            Serial.printf("#DBG [CAM] Debug output %s\n", s_debugEnabled ? "ON" : "OFF");
        }
    }

    if (!s_debugEnabled) {
        return;
    }

    unsigned long now = millis();
    if (now - s_lastDebugMs < DEBUG_PRINT_INTERVAL_MS) {
        return;
    }
    s_lastDebugMs = now;

    bool centerIsRed = isRedPixel(t.centerR, t.centerG, t.centerB);
    // Prefix with #DBG so Board 2 ignores human-readable calibration lines on UART0.
    Serial.printf(
        "#DBG found=%d cx=%3d cy=%3d errX=%+4d area=%5d | centerRGB=(%3u,%3u,%3u) pass=%d\n",
        t.found ? 1 : 0,
        t.cx,
        t.cy,
        t.errX,
        t.area,
        t.centerR,
        t.centerG,
        t.centerB,
        centerIsRed ? 1 : 0
    );
}
