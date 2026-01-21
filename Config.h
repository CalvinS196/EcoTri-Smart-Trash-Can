#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ==========================================
// 1. WIFI & BLYNK CREDENTIALS
// ==========================================
#define BLYNK_TEMPLATE_ID   "TMPL6DIvNVI3r"
#define BLYNK_TEMPLATE_NAME "EcoTri"
#define BLYNK_AUTH_TOKEN    "KkZz-CkjwcGMmAy-8dxnIlM3_xiGK0rG"

#define WIFI_SSID           "redmics"
#define WIFI_PASS           "satuduatiga"

// ==========================================
// 2. PIN DEFINITIONS (Hardware)
// ==========================================

// --- Sensors & Actuators ---
#define PIN_IR_SENSOR       13   // IR Sensor (Detects trash presence)
#define PIN_SERVO           18   // Sorting Servo
#define PIN_BUZZER           2    // Buzzer for notifications
#define PIN_LED_STATUS       4    // Status LED


// --- Stepper Motor (ULN2003) ---
#define PIN_STEP_1          19
#define PIN_STEP_2          21
#define PIN_STEP_3          22
#define PIN_STEP_4          23

// --- Ultrasonic Sensors (Level Detection) ---
// Paper Bin
#define PIN_PAP_TRIG        33
#define PIN_PAP_ECHO        32
// Metal Bin
#define PIN_MET_TRIG        25
#define PIN_MET_ECHO        35
// Plastic Bin
#define PIN_PLA_TRIG        26
#define PIN_PLA_ECHO        34


// OUTPUTS: ESP32 sends Data -> To Blynk/Pi
#define V_LEVEL_PAPER       V0   // Paper Bin Height
#define V_LEVEL_METAL       V1   // Metal Bin Height
#define V_LEVEL_PLASTIC     V2   // Plastic Bin Height
#define V_NOTIF_MSG         V3   // Notifications (e.g., "Bin Full!")
#define V_IR_STATUS         V4   // "1" when IR detects trash (Trigger for Pi)

// INPUT: Pi sends Data -> To ESP32
#define V_CLASSIFIER_RESULT V5   // Pi writes: 1=Plastic, 2=Metal, 3=Paper

// ==========================================
// 4. CONSTANTS
// ==========================================
#define STEPS_PER_REV       2048
#define FULL_DISTANCE_CM    20.0  // Distance to consider bin "Full"

#endif // CONFIG_H