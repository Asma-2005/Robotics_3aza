// Standalone SG90 Servo Test for AI-Thinker ESP32-CAM (IO14)
// Uses pure 50 Hz microsecond pulsing — zero extra libraries, works on both
// ESP32 Arduino Core 2.x and 3.x without ledc version issues.
//
// Wiring:
//   SG90 Signal (orange/yellow) -> ESP32-CAM IO14
//   SG90 VCC    (red)           -> 5V (never 3.3V; external 5V + common GND recommended)
//   SG90 GND    (brown/black)   -> GND

const int SERVO_PIN    = 14;   // Safe, non-strapping GPIO on AI-Thinker ESP32-CAM
const int SERVO_CENTER = 90;   // Straight ahead
const int SERVO_MIN    = 5;    // Left limit
const int SERVO_MAX    = 175;  // Right limit

int currentDeg = SERVO_CENTER;

// Sends exact 50 Hz servo pulses (1 cycle = 20 ms)
void sendServoPulse(int deg, int cycles) {
  deg = constrain(deg, 0, 180);
  unsigned long pulseUs = (unsigned long)map(deg, 0, 180, 544, 2400);
  unsigned long lowUs   = 20000UL - pulseUs;

  for (int i = 0; i < cycles; i++) {
    digitalWrite(SERVO_PIN, HIGH);
    delayMicroseconds(pulseUs);
    digitalWrite(SERVO_PIN, LOW);
    delay(lowUs / 1000UL);
    delayMicroseconds(lowUs % 1000UL);
  }
}

// Smooth 1-degree glide (20 ms per degree) to avoid 5V current spikes
void smoothMove(int targetDeg) {
  targetDeg = constrain(targetDeg, SERVO_MIN, SERVO_MAX);
  while (currentDeg != targetDeg) {
    if (targetDeg > currentDeg) {
      currentDeg++;
    } else {
      currentDeg--;
    }
    sendServoPulse(currentDeg, 1);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(SERVO_PIN, OUTPUT);
  digitalWrite(SERVO_PIN, LOW);

  currentDeg = SERVO_CENTER;
  sendServoPulse(SERVO_CENTER, 40); // ~0.8 s to settle at center
  Serial.println("ESP32-CAM Servo Test Ready! Centered at 90 deg (IO14).");
}

void loop() {
  Serial.println("Center (90 deg)");
  smoothMove(SERVO_CENTER);
  sendServoPulse(currentDeg, 50); // hold ~1 s

  Serial.println("Sweep LEFT (5 deg)");
  smoothMove(SERVO_MIN);
  sendServoPulse(currentDeg, 50); // hold ~1 s

  Serial.println("Sweep RIGHT (175 deg)");
  smoothMove(SERVO_MAX);
  sendServoPulse(currentDeg, 50); // hold ~1 s
}
