#ifndef COMMS_H
#define COMMS_H

#include <Arduino.h>
#include "Config.h"

// Note: BLYNK libraries will be included in comms.cpp to prevent duplicate definitions

// ==========================================
// 1. SETUP & LOOP
// ==========================================

// Connects to WiFi and connects to Blynk Cloud
void initComms();

// Must be called in void loop() to keep connection alive (Blynk.run)
void runComms();

// Sends telemetry data to Blynk
// Sends ultrasonic distances to V0 (Paper), V1 (Metal), V2 (Plastic)
void updateBinLevels(float paperLevel, float metalLevel, float plasticLevel);

// Sends "1" to V4 when IR sensor detects trash (triggers Pi)
// Sends "0" when IR is clear
void sendIRStatus(bool detected);

// Sends text alerts to V3 (e.g., "Bin Full!")
void sendNotification(String message);

//Receives latest sorting command from V5
// Checks if V5 has sent a new classification result.
// Returns: 0 (No new command), 1 (Plastic), 2 (Metal), 3 (Paper)
// Reset: Once read, it clears the command back to 0.
int getSortingCommand();

#endif