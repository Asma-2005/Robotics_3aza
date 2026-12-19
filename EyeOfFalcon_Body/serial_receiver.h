#ifndef SERIAL_RECEIVER_H
#define SERIAL_RECEIVER_H

#include <Arduino.h>

// Parsed packet received from Board 1 (AI-Thinker ESP32-CAM).
struct CamPacket {
    bool          valid;   // True after at least one valid packet has been parsed
    bool          found;   // True if red goal detected in frame
    int           cx;      // Horizontal centroid [0 .. CAM_WIDTH-1]
    int           cy;      // Vertical centroid [0 .. CAM_HEIGHT-1]
    int           area;    // Red pixel area
    int           errX;    // Normalized error [-100 .. +100] (- = left, + = right)
    unsigned long rxMs;    // millis() timestamp when this packet arrived
};

class SerialReceiver {
public:
    void begin();

    // Reads available UART bytes without blocking; returns true if a complete
    // new valid packet arrived during this call.
    bool update();

    const CamPacket &getLatest() const { return _latest; }

    // True if a packet was received within LINK_TIMEOUT_MS.
    bool isLinkAlive(unsigned long nowMs) const;

private:
    static const size_t BUF_SIZE = 48;
    char      _buf[BUF_SIZE];
    size_t    _idx = 0;
    CamPacket _latest = { false, false, 0, 0, 0, 0, 0 };

    bool parseLine(const char *line);
};

#endif // SERIAL_RECEIVER_H
