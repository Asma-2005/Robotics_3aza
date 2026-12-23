#ifndef CAM_CONFIG_H
#define CAM_CONFIG_H

// ============================================================================
// Eye of the Falcon — Board 1 (AI-Thinker ESP32-CAM + MB Micro-USB) Config
// ============================================================================
// Put all tunable thresholds, camera orientation flags, and pins here so
// anyone on the team can adjust them quickly during exam-room testing.

// ----------------------------------------------------------------------------
// 1. OV2640 Camera Pinout for Classic AI-Thinker ESP32-CAM
// ----------------------------------------------------------------------------
#define CAM_PIN_PWDN   32
#define CAM_PIN_RESET  -1
#define CAM_PIN_XCLK    0
#define CAM_PIN_SIOD   26   // SCCB / I2C SDA
#define CAM_PIN_SIOC   27   // SCCB / I2C SCL

#define CAM_PIN_D7     35   // Y9
#define CAM_PIN_D6     34   // Y8
#define CAM_PIN_D5     39   // Y7
#define CAM_PIN_D4     36   // Y6
#define CAM_PIN_D3     21   // Y5
#define CAM_PIN_D2     19   // Y4
#define CAM_PIN_D1     18   // Y3
#define CAM_PIN_D0      5   // Y2

#define CAM_PIN_VSYNC  25
#define CAM_PIN_HREF   23
#define CAM_PIN_PCLK   22

// ----------------------------------------------------------------------------
// 2. Frame Size & Orientation
// ----------------------------------------------------------------------------
// QQVGA = 160 x 120 pixels. Fast to scan, low RAM, plenty of detail for goal.
#define CAM_FRAME_WIDTH    160
#define CAM_FRAME_HEIGHT   120

// Flip these if your camera module is mounted upside down or mirrored:
// If moving the red goal to the RIGHT makes errX negative, toggle CAM_HMIRROR.
#define CAM_HMIRROR        false
#define CAM_VFLIP          false

// Saturation (-2 to +2). Slightly positive (+1) helps red stand out under
// washed-out fluorescent exam room lights without distorting colors.
#define CAM_SATURATION     1

// ----------------------------------------------------------------------------
// 3. Exam-Room Red Detection Thresholds (EASY TO TUNE)
// ----------------------------------------------------------------------------
// A pixel (R, G, B in 0..255) is classified as RED only if ALL 4 rules pass:
//   1) R >= RED_MIN_R                      -> rejects dark/black shadows
//   2) R - G >= RED_MIN_DIFF_G             -> rejects white, gray, green, yellow
//   3) R - B >= RED_MIN_DIFF_B             -> rejects white, gray, blue, purple
//   4) R * 100 >= max(G, B) * RED_RATIO_PCT -> lighting-invariant red purity
//
// Tuning tip: Point the camera directly at the red goal and open Serial Monitor
// (115200 baud) via the micro-USB MB board to read live centerRGB=(R,G,B)!
#define RED_MIN_R          120
#define RED_MIN_DIFF_G     60
#define RED_MIN_DIFF_B     60
#define RED_RATIO_PCT     155   // 155 means R must be at least 1.55x max(G, B)

// Minimum number of qualifying red pixels needed to count as a real target.
// Filters out tiny reflections or noise specs.
#define MIN_RED_AREA       45

// Horizontal 2-pixel neighbor filter: only count a pixel as red if its
// immediate left neighbor was also red. Kills single-pixel salt-and-pepper noise.
#define USE_NEIGHBOR_FILTER true

// ----------------------------------------------------------------------------
// 4. Serial Link to Board 2 (Arduino Uno R3)
// ----------------------------------------------------------------------------
// 57600 baud is 6x faster than 9600 so Arduino Uno receives fresh frames with
// minimal lag on Hardware Serial D0 (RX).
#define LINK_BAUD          57600

// Cap packet rate (~22 FPS) so Uno RX buffer never fills with stale frames.
#define MIN_SEND_INTERVAL_MS 45UL

// 1 = Use UART0 (board's labeled U0T / GPIO 1 pin) to send packets to Uno D0 (RX).
//     IMPORTANT: Disconnect the U0T wire while uploading code via micro-USB!
// 0 = Alternative: Use Serial1 on LINK_TX_PIN (GPIO 14) so U0T stays free.
#define USE_UART0_FOR_LINK 1

#define LINK_TX_PIN        14   // Only used when USE_UART0_FOR_LINK == 0
#define LINK_RX_PIN        15   // Only used when USE_UART0_FOR_LINK == 0

// ----------------------------------------------------------------------------
// 5. Debug & Onboard LEDs (AI-Thinker ESP32-CAM)
// ----------------------------------------------------------------------------
// Keep debug lines OFF by default so they don't add traffic on U0T -> Uno D0.
// Type 'd' in Serial Monitor (at 57600 baud) anytime to turn debug back ON!
#define DEBUG_DEFAULT_ON        false
#define DEBUG_PRINT_INTERVAL_MS 350

// GPIO 4 is the bright white flash LED; kept OFF to save battery & avoid glare.
#define FLASH_LED_PIN           4

// GPIO 33 is the small onboard red LED on the back of AI-Thinker ESP32-CAM
// (active LOW: writing LOW turns the LED ON). Set to -1 to disable.
#define STATUS_LED_PIN         33
#define STATUS_LED_ACTIVE_LOW  true

#endif // CAM_CONFIG_H
