#ifndef BODY_CONFIG_H
#define BODY_CONFIG_H

// ============================================================================
// Eye of the Falcon — Board 2 (Arduino Uno R3 "The Body") Configuration
// ============================================================================
// Sign Convention Used Everywhere in This Project:
//   NEGATIVE (-) = LEFT    |    POSITIVE (+) = RIGHT
//   - Camera errX: -100 (left edge) .. 0 (center) .. +100 (right edge)
//   - Servo relative angle: -85 deg (left) .. 0 (center/90) .. +85 deg (right)

// ----------------------------------------------------------------------------
// 1. Serial Link from Board 1 (AI-Thinker ESP32-CAM)
// ----------------------------------------------------------------------------
// 1 = Hardware Serial on D0 (RX) at 57600 baud (matches EyeOfFalcon_Cam).
//     IMPORTANT: Unplug the wire on D0 (RX) while uploading to Arduino Uno!
//     Do NOT connect Uno D1 (TX, 5V) to ESP32-CAM U0R (3.3V) without a divider.
// 0 = Alternative: SoftwareSerial on CAM_SW_RX_PIN (leaves D0/D1 free for USB).
#define USE_HARDWARE_SERIAL 1
#define LINK_BAUD           57600
#define CAM_SW_RX_PIN       8       // Only used if USE_HARDWARE_SERIAL == 0
#define CAM_SW_TX_PIN       13      // Unused (only if USE_HARDWARE_SERIAL == 0)

// ----------------------------------------------------------------------------
// 2. HC-SR04 Ultrasonic Distance Sensor (Primary Stopping Sensor)
// ----------------------------------------------------------------------------
#define US_ECHO_PIN         2       // D2 <- HC-SR04 ECHO (5V safe on Uno)
#define US_TRIG_PIN         3       // D3 -> HC-SR04 TRIG

// ----------------------------------------------------------------------------
// 3. Drive Wheels (L298N Dual H-Bridge — 4-Pin Complementary PWM Mode)
// ----------------------------------------------------------------------------
// IMPORTANT: Keep ENA and ENB jumpers INSTALLED on the L298N!
// D5 and D6 are Timer0 PWM pins, so we get smooth forward & reverse speed
// control without conflicting with Servo (Timer1) or tone() buzzer (Timer2).
#define MOTOR_L_IN1         4       // D4 -> L298N IN1 (Left digital)
#define MOTOR_L_IN2         5       // D5 -> L298N IN2 (Left Timer0 PWM)
#define MOTOR_R_IN3         6       // D6 -> L298N IN3 (Right Timer0 PWM)
#define MOTOR_R_IN4         7       // D7 -> L298N IN4 (Right digital)

// Flip if a wheel spins backward when commanded forward.
#define LEFT_MOTOR_INVERT   true
#define RIGHT_MOTOR_INVERT  true

// Trim factors (0.50 .. 1.00) to compensate if one yellow TT motor is faster.
#define LEFT_MOTOR_TRIM     1.00f
#define RIGHT_MOTOR_TRIM    0.80f

// Drive speeds (0 .. 255). Enough torque for both wheels on the floor without racing.
#define BASE_DRIVE_SPEED    115     // Approach speed with floor torque
#define SLOW_DRIVE_SPEED    95      // Final slow approach speed near goal
#define PIVOT_MIN_SPEED     105     // Minimum PWM to overcome static friction
#define PIVOT_MAX_SPEED     135     // Maximum PWM while pivoting body to face goal
#define MAX_WHEEL_PWM       150     // Hard safety ceiling so steering stays controlled
#define MIN_EFFECTIVE_PWM   75      // Floor so stiff left wheel never stalls on floor

// ----------------------------------------------------------------------------
// 4. SG90 Micro Servo Turret (Camera Pan)
// ----------------------------------------------------------------------------
#define SERVO_PIN               9   // D9 -> SG90 signal (uses Timer1 via Servo.h)
#define SERVO_CENTER_DEG       90   // Straight ahead forward mark
#define SERVO_MIN_DEG           5   // Left mechanical limit (-85 deg from center)
#define SERVO_MAX_DEG         175   // Right mechanical limit (+85 deg from center)

// Flip to true if increasing servo angle turns the camera LEFT instead of RIGHT.
#define SERVO_INVERT        false

// Smooth glide timing (ms per 1-degree step) — fast tracking without brownouts.
#define SERVO_SCAN_INTERVAL_MS   16UL
#define SERVO_TRACK_INTERVAL_MS   8UL

// ----------------------------------------------------------------------------
// 5. Status LEDs, Piezo Buzzer & 1602 LCD Display
// ----------------------------------------------------------------------------
#define USE_STATUS_LEDS     true
#define LED_RED_PIN         10      // D10 -> 220 Ohm -> Red LED -> GND
#define LED_CLEAR_PIN       11      // D11 -> 220 Ohm -> Clear LED -> GND

#define USE_BUZZER          true
#define BUZZER_PIN          12      // D12 -> Piezo (+) ; (-) -> GND

#define USE_LCD             true
#define LCD_RS_PIN          A0
#define LCD_E_PIN           A1
#define LCD_D4_PIN          A2
#define LCD_D5_PIN          A3
#define LCD_D6_PIN          A4
#define LCD_D7_PIN          A5
#define LCD_REFRESH_MS      200UL

// Idle message shown scrolling right on Row 1 when no red goal is seen.
// (Standard 1602 LCDs only have ASCII font ROM, so Franco-Arabic renders cleanly.)
#define LCD_IDLE_MESSAGE       "Tool ma enta salek men gowak, rabena yostorha ma3ak!     "
#define LCD_SCROLL_INTERVAL_MS 220UL

// ----------------------------------------------------------------------------
// 6. Camera Geometry & Ultrasonic Distance Thresholds
// ----------------------------------------------------------------------------
#define CAM_WIDTH           160
#define CAM_HEIGHT          120
#define CAM_HFOV_DEG        56.0f

#define MIN_TRACK_AREA      35      // Must match or exceed camera MIN_RED_AREA

// Primary stopping logic: HC-SR04 Ultrasonic Sensor (Pass condition: 10-20 cm)
#define SLOW_DIST_CM        35      // Slow down when closer than 35 cm
#define STOP_DIST_CM        15      // Stop at 15 cm (middle of 10-20 cm window)
#define RESUME_DIST_CM      23      // Hysteresis: resume chasing if goal moves >= 23 cm
#define MIN_VALID_DIST_CM    3      // Ignore glitches below 3 cm
#define MAX_VALID_DIST_CM  250      // Ignore readings beyond 250 cm

// Optional red-area backup (disabled by default since HC-SR04 measures distance).
#define USE_AREA_STOP_BACKUP false
#define STOP_RED_AREA       3200

// ----------------------------------------------------------------------------
// 7. Tracking, Alignment & State-Machine Tuning
// ----------------------------------------------------------------------------
#define CAM_ERR_DEADBAND    12      // Ignore tiny pixel jitter inside +/-12% of center
#define CAM_TRACK_GAIN      0.45f   // Fraction of pixel offset converted to servo degrees

// Body alignment angles (degrees between camera pan servo and chassis centerline).
#define BODY_ALIGN_EXIT_DEG 12      // Stop pivoting once camera is within +/-12 deg
#define BODY_REALIGN_DEG    32      // Re-enter pivot align if goal moves > 32 deg off-axis

// Steering gains during STATE_APPROACH (differential drive).
#define STEER_KP_ANGLE      1.4f    // Steering response to servo angle (deg)
#define STEER_KP_PIXEL      0.30f   // Steering response to camera errX (-100..+100)

// Debounce and timeout parameters.
#define CONFIRM_FRAMES      2       // Consecutive red frames required to lock on
#define STOP_CONFIRM_FRAMES 2       // Consecutive close readings required to stop
#define LOST_TIMEOUT_MS     450UL   // Wait 0.45 s before abandoning target & re-scanning
#define LINK_TIMEOUT_MS     800UL   // Consider camera link stale after 0.8 s silence

#define TELEMETRY_INTERVAL_MS 350UL

#endif // BODY_CONFIG_H
