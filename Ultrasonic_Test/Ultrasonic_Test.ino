// Standalone HC-SR04 Ultrasonic Test for Arduino Uno R3
// Uses the exact same pins as EyeOfFalcon_Body/config.h:
//   ECHO -> D2
//   TRIG -> D3
//   VCC  -> 5V
//   GND  -> GND

const int US_ECHO_PIN = 2;
const int US_TRIG_PIN = 3;

void setup() {
  Serial.begin(9600);
  pinMode(US_TRIG_PIN, OUTPUT);
  pinMode(US_ECHO_PIN, INPUT);
  digitalWrite(US_TRIG_PIN, LOW);

  Serial.println("HC-SR04 Ultrasonic Test Ready! Move your hand in front of sensor...");
}

void loop() {
  digitalWrite(US_TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(US_TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(US_TRIG_PIN, LOW);

  unsigned long durationUs = pulseIn(US_ECHO_PIN, HIGH, 30000UL); // 30 ms timeout (~500 cm)

  if (durationUs == 0) {
    Serial.println("No echo (0 us) -> check TRIG/ECHO, wires, or sensor!");
  } else {
    int cm = (int)(durationUs / 58UL);
    Serial.print("Echo = ");
    Serial.print(durationUs);
    Serial.print(" us  |  Distance = ");
    Serial.print(cm);
    Serial.println(" cm");
  }

  delay(20);
}
