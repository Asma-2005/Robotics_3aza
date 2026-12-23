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
// 0 = Alternative: SoftwareSerial on CAM_SW_RX_PIN (leaves D0/D1 free for USB). --we don't need this but yea

#define USE_HARDWARE_SERIAL 1
#define LINK_BAUD 57600
#define CAM_SW_RX_PIN 8   // Only used if USE_HARDWARE_SERIAL == 0
#define CAM_SW_TX_PIN 13  // Unused (only if USE_HARDWARE_SERIAL == 0)

// ----------------------------------------------------------------------------
// Ultrasonic
// ----------------------------------------------------------------------------
#define US_ECHO_PIN 2  // D2 <- ECHO (5V safe on Uno)
#define US_TRIG_PIN 3  // D3 -> TRIG

// ----------------------------------------------------------------------------
// Drive Wheels (L298N Dual H-Bridge — 4-Pin Complementary PWM Mode)
// ----------------------------------------------------------------------------
// D5 and D6 are Timer0 PWM pins, so we get smooth forward & reverse speed
// control without conflicting with Servo (Timer1) or tone() buzzer (Timer2). //3adlna dool 3ashan el right motor fe in1/in2
#define MOTOR_L_IN1 7  // D7 -> L298N IN4 (swapped L/R: physical Left digital)
#define MOTOR_L_IN2 6  // D6 -> L298N IN3 (swapped L/R: physical Left Timer0 PWM)
#define MOTOR_R_IN3 5  // D5 -> L298N IN2 (swapped L/R: physical Right Timer0 PWM)
#define MOTOR_R_IN4 4  // D4 -> L298N IN1 (swapped L/R: physical Right digital)

// Flip if any wheel spins backward 
#define LEFT_MOTOR_INVERT true
#define RIGHT_MOTOR_INVERT false

// Trim factors (0.50 .. 1.00) (if one yellow TT motor is faster)
#define LEFT_MOTOR_TRIM 1.00f
#define RIGHT_MOTOR_TRIM 1.00f

// Drive speeds (0 .. 255) — tuned for 3S (11.1-12.6V) pack so turns are controlled
#define BASE_DRIVE_SPEED     75     // Smooth forward speed on 3S battery
#define SLOW_DRIVE_SPEED     65     // Gentle final approach within 35 cm
#define PIVOT_MIN_SPEED      70     // Slow, controllable pivot so servo keeps up
#define PIVOT_MAX_SPEED      85     // Controlled max pivot speed on 3S battery
#define MAX_WHEEL_PWM       100     // Safe ceiling for 6V TT motors on 3S pack
#define MIN_EFFECTIVE_PWM    55     // Floor so wheels roll smoothly without stalling

// ----------------------------------------------------------------------------
//  Servo Turret (Camera Pan)
// ----------------------------------------------------------------------------
#define SERVO_PIN 9          // D9 -> SG90 signal (uses Timer1 via Servo.h)
#define SERVO_CENTER_DEG 90  // Straight ahead forward mark
#define SERVO_MIN_DEG 5      // Left mechanical limit (-85 deg from center)
#define SERVO_MAX_DEG 175    // Right mechanical limit (+85 deg from center)

// Flip to true if increasing servo angle turns the camera LEFT instead of RIGHT.
#define SERVO_INVERT true

// Smooth glide timing (ms per 1-degree step) — fast tracking without brownouts.
#define SERVO_SCAN_INTERVAL_MS 16UL
#define SERVO_TRACK_INTERVAL_MS 8UL

// ----------------------------------------------------------------------------
// 5. Status LEDs, Piezo Buzzer & 1602 LCD Display
// ----------------------------------------------------------------------------
#define USE_STATUS_LEDS true
#define LED_RED_PIN 10    // D10 -> 220 Ohm -> Red LED -> GND
#define LED_CLEAR_PIN 11  // D11 -> 220 Ohm -> Clear LED -> GND

#define USE_BUZZER true
#define BUZZER_PIN 12  // D12 -> Piezo (+) ; (-) -> GND

#define USE_LCD true
#define LCD_RS_PIN A0
#define LCD_E_PIN A1
#define LCD_D4_PIN A2
#define LCD_D5_PIN A3
#define LCD_D6_PIN A4
#define LCD_D7_PIN A5
#define LCD_REFRESH_MS 200UL

// Idle message shown scrolling right on Row 1 when no red goal is seen.
// (Standard 1602 LCDs only have ASCII font ROM, so Franco-Arabic renders cleanly.)
#define LCD_IDLE_MESSAGE "Tool ma enta salek men gowak, rabena yostorha ma3ak!     "
#define LCD_SCROLL_INTERVAL_MS 200UL

// ----------------------------------------------------------------------------
// 6. Camera Geometry & Ultrasonic Distance Thresholds
// ----------------------------------------------------------------------------
#define CAM_WIDTH 160
#define CAM_HEIGHT 120
#define CAM_HFOV_DEG 56.0f

#define MIN_TRACK_AREA 35  // Must match or exceed camera MIN_RED_AREA

// Primary stopping logic: HC-SR04 Ultrasonic Sensor (Pass condition: 10-20 cm)
#define SLOW_DIST_CM 35        // Slow down when closer than 35 cm
#define STOP_DIST_CM 18        // Stop at 18 cm (leaves clearance for grabber, inside 10-20 cm)
#define RESUME_DIST_CM 26      // Hysteresis: resume chasing if goal moves >= 26 cm
#define MIN_VALID_DIST_CM 3    // Ignore glitches below 3 cm
#define MAX_VALID_DIST_CM 250  // Ignore readings beyond 250 cm

// Optional red-area backup (disabled by default since HC-SR04 measures distance).
#define USE_AREA_STOP_BACKUP false
#define STOP_RED_AREA 3200

// ----------------------------------------------------------------------------
// 7. Tracking, Alignment & State-Machine Tuning
// ----------------------------------------------------------------------------
#define CAM_ERR_DEADBAND 12   // Ignore tiny pixel jitter inside +/-12% of center
#define CAM_TRACK_GAIN 0.45f  // Fraction of pixel offset converted to servo degrees

// Body alignment angles (degrees between camera pan servo and chassis centerline).
#define BODY_ALIGN_EXIT_DEG 18  // Stop pivoting once camera is within +/-18 deg
#define BODY_REALIGN_DEG 32     // Re-enter pivot align if goal moves > 32 deg off-axis

// Center-and-Pulse-Align timing (prevents fast 3S chassis from overshooting target).
#define ALIGN_EXIT_ERRX     35      // Enter APPROACH once centered camera sees goal within +/-35%
#define ALIGN_PULSE_MS      85UL    // Short turn burst (ms) while searching for goal
#define ALIGN_FINE_PULSE_MS 50UL    // Tiny nudge (ms) once goal is already visible in frame
#define ALIGN_PAUSE_MS     140UL    // Stop & settle (ms) for sharp, blur-free frames
#define ALIGN_TIMEOUT_MS  3500UL    // Return to SCAN if not aligned within 3.5 s

// Steering gains during STATE_APPROACH (differential drive).
#define STEER_KP_ANGLE 1.4f   // Steering response to servo angle (deg)
#define STEER_KP_PIXEL 0.30f  // Steering response to camera errX (-100..+100)

// Debounce and timeout parameters.
#define CONFIRM_FRAMES 2       // Consecutive red frames required to lock on
#define STOP_CONFIRM_FRAMES 2  // Consecutive close readings required to stop
#define LOST_TIMEOUT_MS 450UL  // Wait 0.45 s before abandoning target & re-scanning
#define LINK_TIMEOUT_MS 800UL  // Consider camera link stale after 0.8 s silence

#define TELEMETRY_INTERVAL_MS 350UL

#endif  // BODY_CONFIG_H
