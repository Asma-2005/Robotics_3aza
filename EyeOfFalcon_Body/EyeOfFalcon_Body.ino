/*
 * ============================================================================
 * Project 4 · Advanced: Eye of the Falcon — Board 2 (Arduino Uno R3 "The Body")
 * ============================================================================
 * Hardware:
 *   Arduino Uno R3 controlling SG90 pan servo, L298N Dual H-Bridge, HC-SR04
 *   ultrasonic sensor, 1602 LCD (4-bit), 2 status LEDs, and piezo buzzer.
 *
 * Role:
 *   1. Receives Option A packets ($R,<found>,<cx>,<cy>,<area>\n) at 9600 baud
 *      from Board 1 (AI-Thinker ESP32-CAM U0T -> Uno D0 RX).
 *   2. Pans the SG90 servo (D9) to scan (-85..+85 deg) and track the red goal.
 *   3. Drives the two DC motors via L298N (D4-D7, ENA/ENB jumpers ON) to face
 *      and approach the goal, using the HC-SR04 (D2/D3) to stop 10-20 cm away.
 *   4. Displays live status, angle, distance, and red area on the 1602 LCD.
 *
 * File Map (Arduino IDE tabs):
 *   - config.h             : Exact Uno pinout, motor trims, ultrasonic stop cm
 *   - serial_receiver.h/cpp: Non-blocking UART packet parser & link watchdog
 *   - servo_turret.h/cpp   : Smooth non-blocking SG90 pan servo driver (D9)
 *   - motor_driver.h/cpp   : L298N 4-pin complementary PWM driver (D4-D7)
 *   - distance_sensor.h/cpp: HC-SR04 ultrasonic reader with median filter
 *   - status_leds.h/cpp    : Red/Clear LEDs (D10/D11) & Piezo buzzer (D12)
 *   - lcd_display.h/cpp    : 1602 LCD status display (A0-A5)
 *   - robot_controller.h/cpp: SCAN -> ALIGN -> APPROACH -> ARRIVED state machine
 *
 * Credits:
 *   - Arduino built-in `Servo` and `LiquidCrystal` libraries.
 *   - All vision protocol, servo scanning, ultrasonic median filtering,
 *     differential steering, and state-machine logic are original project code.
 *
 * Important Upload Reminder:
 *   Disconnect the wire on Uno D0 (RX) before clicking Upload in Arduino IDE,
 *   then reconnect ESP32-CAM U0T -> Uno D0 (RX) to run!
 * ============================================================================
 */

#include <Arduino.h>
#include "config.h"
#include "serial_receiver.h"
#include "servo_turret.h"
#include "motor_driver.h"
#include "distance_sensor.h"
#include "status_leds.h"
#include "lcd_display.h"
#include "robot_controller.h"

static SerialReceiver  receiver;
static ServoTurret     turret;
static MotorDriver     motors;
static DistanceSensor  distanceSensor;
static StatusLeds      statusLeds;
static LcdDisplay      lcdDisplay;
static RobotController controller(turret, motors, distanceSensor, statusLeds, lcdDisplay);

void setup() {
    Serial.begin(LINK_BAUD);
    delay(200);
    Serial.println(F("\n=== Eye of the Falcon: Board 2 (Arduino Uno R3) ==="));

    receiver.begin();
    turret.begin();
    motors.begin();
    distanceSensor.begin();
    statusLeds.begin();
    lcdDisplay.begin();
    controller.begin();

    Serial.println(F("[BODY] Ready. Waiting for ESP32-CAM packets on D0 (RX)..."));
}

void loop() {
    bool gotNewFrame = receiver.update();
    distanceSensor.update();
    controller.update(receiver, gotNewFrame);
    turret.update();
}
