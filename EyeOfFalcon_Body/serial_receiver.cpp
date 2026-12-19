#include "serial_receiver.h"
#include "config.h"
#include <stdio.h>
#include <string.h>

#if USE_HARDWARE_SERIAL == 0
#include <SoftwareSerial.h>
static SoftwareSerial s_camSerial(CAM_SW_RX_PIN, CAM_SW_TX_PIN);
#endif

void SerialReceiver::begin() {
    _idx = 0;
#if USE_HARDWARE_SERIAL == 0
    s_camSerial.begin(LINK_BAUD);
#endif
}

bool SerialReceiver::update() {
    bool gotNewPacket = false;

#if USE_HARDWARE_SERIAL == 1
    Stream &in = Serial;
#else
    Stream &in = s_camSerial;
#endif

    while (in.available() > 0) {
        char c = (char)in.read();

        if (c == '\r') {
            continue;
        }
        if (c == '\n') {
            _buf[_idx] = '\0';
            if (_idx > 0 && parseLine(_buf)) {
                gotNewPacket = true;
            }
            _idx = 0;
        } else {
            if (_idx < BUF_SIZE - 1) {
                _buf[_idx++] = c;
            } else {
                // Line overflow: reset buffer and wait for next packet start.
                _idx = 0;
            }
        }
    }

    return gotNewPacket;
}

bool SerialReceiver::parseLine(const char *line) {
    // Ignore #DBG lines or boot logs sent by ESP32-CAM over UART0.
    if (strncmp(line, "$R,", 3) != 0) {
        return false;
    }

    int foundInt = 0;
    int cx = 0;
    int cy = 0;
    int area = 0;

    // Expected format: $R,<found>,<cx>,<cy>,<area>
    int matched = sscanf(line, "$R,%d,%d,%d,%d", &foundInt, &cx, &cy, &area);
    if (matched != 4) {
        return false;
    }

    if ((foundInt != 0 && foundInt != 1) ||
        cx < 0 || cx >= CAM_WIDTH ||
        cy < 0 || cy >= CAM_HEIGHT ||
        area < 0 || area > (CAM_WIDTH * CAM_HEIGHT)) {
        return false;
    }

    _latest.valid = true;
    _latest.found = (foundInt == 1);
    _latest.cx    = cx;
    _latest.cy    = cy;
    _latest.area  = area;
    _latest.rxMs  = millis();

    if (_latest.found) {
        const int midX = CAM_WIDTH / 2;
        int err = ((cx - midX) * 100) / midX;
        if (err < -100) err = -100;
        if (err >  100) err =  100;
        _latest.errX = err;
    } else {
        _latest.errX = 0;
    }

    return true;
}

bool SerialReceiver::isLinkAlive(unsigned long nowMs) const {
    if (!_latest.valid) {
        return false;
    }
    return (nowMs - _latest.rxMs) <= LINK_TIMEOUT_MS;
}
