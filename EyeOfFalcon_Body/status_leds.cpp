#include "status_leds.h"
#include "config.h"

void StatusLeds::begin() {
#if USE_STATUS_LEDS
    pinMode(LED_RED_PIN, OUTPUT);
    pinMode(LED_CLEAR_PIN, OUTPUT);
    show(false, false);
#endif

#if USE_BUZZER
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);
#endif
}

void StatusLeds::show(bool redOn, bool clearOn) {
#if USE_STATUS_LEDS
    digitalWrite(LED_RED_PIN,   redOn   ? HIGH : LOW);
    digitalWrite(LED_CLEAR_PIN, clearOn ? HIGH : LOW);
#else
    (void)redOn;
    (void)clearOn;
#endif
}

void StatusLeds::beepLock() {
#if USE_BUZZER
    tone(BUZZER_PIN, 1200, 70);
#endif
}

void StatusLeds::beepArrived() {
#if USE_BUZZER
    tone(BUZZER_PIN, 1800, 160);
#endif
}
