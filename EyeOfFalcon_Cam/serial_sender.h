#ifndef SERIAL_SENDER_H
#define SERIAL_SENDER_H

#include <Arduino.h>
#include "red_detector.h"

// Initializes USB Serial (for debug logs) and the UART link to Board 2.
void initSerialLink();

// Sends one ASCII line packet to Board 2:
//   $R,<found>,<cx>,<cy>,<area>\n
void sendTargetPacket(const RedTarget &t);

// Periodically prints human-readable status + center-pixel RGB to USB Serial.
// Typing 'd' in the Serial Monitor toggles debug printing on/off.
void handleDebugTelemetry(const RedTarget &t);

#endif // SERIAL_SENDER_H
