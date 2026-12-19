# Project 4 · Advanced: Eye of the Falcon — Delivery Guide

This guide covers the **architecture**, **wiring diagram**, **power rules**, **red detection explanation**, **Arduino IDE setup**, **library credits**, and **exam-room calibration** for:
- **Board 1 ("The Eye"):** Classic **AI-Thinker ESP32-CAM** (with **ESP32-CAM-MB** micro-USB adapter)
- **Board 2 ("The Body"):** **Arduino Uno R3** (with SG90 pan servo, L298N, HC-SR04 ultrasonic, 1602 LCD, status LEDs, and piezo buzzer)

---

## 1. Modular Project Structure

Both boards use standard Arduino IDE multi-file sketches. Open the `.ino` file in Arduino IDE and every `.h`/`.cpp` file opens automatically as a tab.

### Board 1: `EyeOfFalcon_Cam` (AI-Thinker ESP32-CAM — "The Eye")
| File | Responsibility |
| :--- | :--- |
| [EyeOfFalcon_Cam.ino](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Cam/EyeOfFalcon_Cam.ino) | Main loop: grabs frame, runs red detector, returns buffer, sends serial packet, updates onboard red LED (`GPIO 33`) |
| [config.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Cam/config.h) | AI-Thinker OV2640 camera pins, `9600` baud `U0T` UART settings, and exam-room red thresholds |
| [camera_setup.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Cam/camera_setup.h) / [camera_setup.cpp](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Cam/camera_setup.cpp) | Initializes OV2640 in `QQVGA` (160×120) `RGB565` mode and runs 5 warmup frames |
| [red_detector.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Cam/red_detector.h) / [red_detector.cpp](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Cam/red_detector.cpp) | Unpacks big-endian `RGB565`, filters red pixels, computes centroid `(cx, cy)`, `errX`, and `area` |
| [serial_sender.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Cam/serial_sender.h) / [serial_sender.cpp](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Cam/serial_sender.cpp) | Sends Option A packet `$R,<found>,<cx>,<cy>,<area>\n` at `9600` baud + `#DBG` calibration lines |

### Board 2: `EyeOfFalcon_Body` (Arduino Uno R3 — "The Body")
| File | Responsibility |
| :--- | :--- |
| [EyeOfFalcon_Body.ino](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/EyeOfFalcon_Body.ino) | Main non-blocking loop coordinating serial input, ultrasonic readings, state machine, and pan servo |
| [config.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/config.h) | Exact Uno pinout (`D0–D12`, `A0–A5`), motor trims, servo limits, and ultrasonic stopping thresholds (`15 cm`) |
| [serial_receiver.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/serial_receiver.h) / [serial_receiver.cpp](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/serial_receiver.cpp) | Non-blocking `D0 (RX)` packet parser (`$R,...`), ignores `#DBG` lines, enforces link timeout |
| [servo_turret.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/servo_turret.h) / [servo_turret.cpp](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/servo_turret.cpp) | Smooth non-blocking SG90 pan servo driver (`D9`, `5°–175°`, center `90°`) |
| [motor_driver.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/motor_driver.h) / [motor_driver.cpp](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/motor_driver.cpp) | L298N 4-pin complementary PWM driver (`D4–D7`, `ENA`/`ENB` jumpers installed) |
| [distance_sensor.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/distance_sensor.h) / [distance_sensor.cpp](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/distance_sensor.cpp) | HC-SR04 ultrasonic reader (`D2`/`D3`) with 3-sample median spike filter |
| [status_leds.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/status_leds.h) / [status_leds.cpp](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/status_leds.cpp) | Red LED (`D10`), Clear LED (`D11`), and non-blocking Piezo Buzzer (`D12`) |
| [lcd_display.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/lcd_display.h) / [lcd_display.cpp](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/lcd_display.cpp) | 1602 LCD (`A0–A5`) showing live state, pan angle, distance (`cm`), and red pixel area |
| [robot_controller.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/robot_controller.h) / [robot_controller.cpp](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/robot_controller.cpp) | State machine (`SCAN` → `ALIGN` → `APPROACH` → `ARRIVED`) + target-lost recovery |

---

## 2. Power Rules & Complete Wiring Diagram

> [!CAUTION]
> **Critical Wiring & Power Rules (Check Before Powering On!)**
> 1. **Set the LM2596S buck converter to `5.00 V` with a multimeter BEFORE connecting any board.**
> 2. **Power Arduino Uno via its `5V` pin (NOT `VIN`):** The regulated `5.00 V` rail from the LM2596S goes directly to the Uno **`5V`** pin (`VIN` requires 7–12 V and will brown out at 5 V).
> 3. **One-Way Serial Link Only (`U0T → D0`):** Connect **ESP32-CAM `U0T` → Uno `D0 (RX)`** and **`GND` → `GND`**. **Do NOT connect Uno `D1 (TX)` (5 V) directly to ESP32-CAM `U0R` (3.3 V)** — it can damage the ESP32-CAM and isn't needed for Option A.
> 4. **Disconnect `D0` / `U0T` When Uploading Code:** Unplug the jumper wire between `U0T` and `D0` whenever flashing either board, then plug it back in to run.
> 5. **Keep `ENA` and `ENB` Jumpers INSTALLED on the L298N:** Motor speed uses 4-pin PWM on `D4–D7`.
> 6. **Common Ground:** Battery `-`, LM2596S `OUT-`, L298N `GND`, ESP32-CAM `GND`, Uno `GND`, SG90 `-`, HC-SR04 `GND`, and LCD `VSS/K` must all share one common `GND` rail.

### System Power & Signal Overview

```text
  [ 3x 18650 Pack: 11.1V-12.6V ] -- [ Switch ]
       | (+)                              | (-)
       +----------------+                 +------------------------+
       |                |                                          |
       v                v                                          v
  [L298N 12V]    [LM2596S Buck] <-- SET TO 5.00V FIRST! --> [COMMON GND RAIL]
  (ENA/ENB ON!)  | OUT+ (5.00V)                                ^   ^   ^   ^
                 +-----------+-----------+-----------+         |   |   |   |
                 |           |           |           |         |   |   |   |
                 v           v           v           v         |   |   |   |
           [ESP32-CAM]  [Uno 5V pin]  [SG90 +5V]  [HC-SR04/LCD]+---+---+---+
            5V & GND     5V & GND      & GND       VCC/VDD & GND
                 |           ^
                 | U0T (TX)  | D0 (RX)
                 +-----------+  (9600 baud — UNPLUG THIS WIRE TO UPLOAD!)
```

### Complete Arduino Uno R3 Pinout Table
| Arduino Uno Pin | Connected Component | Pin / Notes |
| :--- | :--- | :--- |
| **`D0` (RX)** | ESP32-CAM `U0T` (TX) | `9600` baud Option A telemetry (**unplug while uploading!** Leave Uno `D1` disconnected) |
| **`D2`** | HC-SR04 `ECHO` | `5 V` native on Arduino Uno |
| **`D3`** | HC-SR04 `TRIG` | Ultrasonic trigger output |
| **`D4`** | L298N `IN1` | Left motor digital direction |
| **`D5` (PWM)** | L298N `IN2` | Left motor Timer0 PWM speed *(keep `ENA` jumper ON)* |
| **`D6` (PWM)** | L298N `IN3` | Right motor Timer0 PWM speed *(keep `ENB` jumper ON)* |
| **`D7`** | L298N `IN4` | Right motor digital direction |
| **`D9`** | SG90 Servo Signal | Orange wire (`Servo.h` Timer1; powered from LM2596S `5.0 V`, not Uno `5V` trace) |
| **`D10`** | 5 mm Red LED (+) | Through **`220 Ω` resistor** to LED(+) → LED(-) to `GND` (ON when locked/arrived) |
| **`D11`** | 5 mm Clear LED (+) | Through **`220 Ω` resistor** to LED(+) → LED(-) to `GND` (ON when scanning/arrived) |
| **`D12`** | Piezo Buzzer (+) | Buzzer `-` to `GND` (`tone()` Timer2 audio cues on lock & arrival) |
| **`A0`** | 1602 LCD `RS` | Register Select |
| **`A1`** | 1602 LCD `E` | Enable |
| **`A2`** | 1602 LCD `D4` | 4-bit Data 4 |
| **`A3`** | 1602 LCD `D5` | 4-bit Data 5 |
| **`A4`** | 1602 LCD `D6` | 4-bit Data 6 |
| **`A5`** | 1602 LCD `D7` | 4-bit Data 7 |
| **`5V`** | LM2596S `OUT+` (`5.00 V`) | Regulated 5 V power input to Uno *(do not use `VIN` for 5 V)* |
| **`GND`** | Common `GND` | Shared ground across all modules |

### 1602 LCD Remaining Pins
| LCD Pin | Connection |
| :--- | :--- |
| `VSS` (1), `RW` (5), `K` (16) | Common `GND` |
| `VDD` (2) | LM2596S `5.0 V` |
| `V0` (3) | Middle wiper of **`10 kΩ` potentiometer** (outer legs to `5.0 V` and `GND` for contrast) |
| `A` (15) | Through **`220 Ω` resistor** to `5.0 V` (backlight) |

*(Note: Notice that in the reference diagram image, the two LEDs/buzzer were left unassigned on `D10–D12` or wired near `5V`/`VIN` — the pin table above resolves that cleanly by putting Red LED on `D10`, Clear LED on `D11`, and Buzzer on `D12`, routing `5.0 V` to Uno `5V`, and keeping Uno `D1 (TX)` unconnected.)*

---

## 3. Short Explanation of Red Detection (For Submission & Oral Defense)

1. **Low-Latency Uncompressed Frames (`QQVGA RGB565`):**
   The AI-Thinker ESP32-CAM configures the OV2640 sensor in `160 × 120` (`QQVGA`) `RGB565` format instead of JPEG. Each pixel is 2 bytes (5 bits Red, 6 bits Green, 5 bits Blue) in big-endian byte order, decoded directly into `(R, G, B)` values from `0` to `255`.

2. **Why `R > threshold` Alone Fails ("Fake Friends" & Glare):**
   White walls, floor reflections, and yellow objects all have high Red (`R`) values. To ignore blue, green, white, gray, black, and yellow objects while staying reliable under exam-room lighting, every pixel must pass **four checks** in `isRedPixel()`:
   - **Minimum Brightness:** `R >= RED_MIN_R` (rejects dark/black shadows).
   - **Red Dominance Over Green:** `R - G >= RED_MIN_DIFF_G` (rejects white, gray, green, and yellow).
   - **Red Dominance Over Blue:** `R - B >= RED_MIN_DIFF_B` (rejects white, gray, blue, and purple).
   - **Purity Ratio:** `R * 100 >= max(G, B) * RED_RATIO_PCT` (ensures Red is at least ~1.45× stronger than both Green and Blue).

3. **Noise Filtering, Centroid, and Ultrasonic Stopping:**
   - **2-Pixel Neighbor Filter:** Counts a red pixel only if its immediate left neighbor is also red, suppressing single-pixel noise.
   - **Centroid `(cx, cy)` & `errX`:** Computes the average `(cx, cy)` of all valid red pixels and sends `$R,<found>,<cx>,<cy>,<area>\n` to the Arduino Uno at `9600` baud.
   - **HC-SR04 Ultrasonic Stopping:** Once the robot faces and approaches the red goal, the Arduino Uno reads the HC-SR04 (`D2`/`D3`) with a 3-sample median filter, slows down inside `35 cm`, and stops cleanly at **`15 cm`** (within the `10–20 cm` pass window).

---

## 4. Arduino IDE Setup & Library Credits

### Arduino IDE Board Settings
1. **Board 1 (`EyeOfFalcon_Cam`):**
   - **Board:** `AI Thinker ESP32-CAM` *(or `ESP32 Wrover Module` with `Upload Speed: 115200`, `Flash Mode: DIO` if upload fails)*
   - Connect `IO0` → `GND` jumper on ESP32-CAM while uploading via micro-USB MB board, then **remove `IO0–GND` and press `RST`** when done.
2. **Board 2 (`EyeOfFalcon_Body`):**
   - **Board:** `Arduino Uno`
   - **Disconnect the wire on Uno `D0 (RX)`** before clicking Upload, then reconnect `ESP32-CAM U0T → Uno D0`.

### Third-Party Credits
- **Espressif Systems `arduino-esp32` & `esp_camera` (`esp32-camera`)** — OV2640 driver and framebuffer capture on ESP32-CAM.
- **Arduino built-in `Servo` and `LiquidCrystal`** libraries — SG90 pan servo control and 1602 LCD display output.
- All red filtering, Option A serial protocol, non-blocking servo smoothing, complementary 4-pin PWM motor control, ultrasonic median filtering, and state-machine logic are original project code.

---

## 5. Exam-Room Calibration Checklist (5 Minutes Before Demo)

1. **Test Power First:** Disconnect boards, measure LM2596S output with a multimeter → confirm `5.00 V`. Reconnect to Uno `5V` (not `VIN`) and ESP32-CAM `5V`, and verify shared `GND`.
2. **Verify Red Thresholds & Orientation:**
   - Plug ESP32-CAM into PC (`9600` baud Serial Monitor, `U0T` unplugged) and point the center at the exam red goal → confirm `#DBG ... centerRGB=(R,G,B) pass=1`.
   - Move the red goal to the **right**: `errX` must be **positive (`+`)**. If negative, flip `CAM_HMIRROR` in [EyeOfFalcon_Cam/config.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Cam/config.h).
   - Confirm blue/green "Fake Friends" report `found=0`.
3. **Verify Servo & Wheel Polarity:**
   - On startup, SG90 moves to `90°` (straight ahead). If pan tracking turns away from red instead of centering it, set `SERVO_INVERT true` in [EyeOfFalcon_Body/config.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/config.h).
   - If either yellow TT motor spins backward during `APPROACH`, flip `LEFT_MOTOR_INVERT` or `RIGHT_MOTOR_INVERT`.
4. **Verify Ultrasonic Stop Distance (`10–20 cm`):**
   - Hold the goal `15 cm` in front of the HC-SR04 and read `D: 15cm` on the 1602 LCD. Adjust `STOP_DIST_CM` in [EyeOfFalcon_Body/config.h](file:///C:/Users/asmaa/projects/robo/EyeOfFalcon_Body/config.h) if needed (e.g. `16` or `18` if momentum carries the chassis slightly forward).
5. **Backup & Batteries:** Keep a backup copy of both sketch folders on a USB drive, keep the `10 kΩ` LCD contrast pot adjusted so text is crisp, and bring spare charged 18650 cells!
