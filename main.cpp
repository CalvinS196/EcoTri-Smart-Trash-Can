#include <Arduino.h>
#include "Config.h"
#include "Hardware.h"
#include "Comms.h"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

BlynkTimer timer;

// Flag to prevent double-triggering while the motor is moving
bool isProcessing = false;

// --- Task: Read Sensors & Update App ---
// This runs every 2 seconds (defined in setup)
void sendSensorData() {
    // 1. Get Distances from Hardware.cpp
    float paperDist = getDistance(PIN_PAP_TRIG, PIN_PAP_ECHO);
    float metalDist = getDistance(PIN_MET_TRIG, PIN_MET_ECHO);
    float plasticDist = getDistance(PIN_PLA_TRIG, PIN_PLA_ECHO);
    
    // 2. Send to Blynk (Comms.cpp)
    updateBinLevels(paperDist, metalDist, plasticDist);
}

void setup() {
    // 1. Initialize Hardware (Pins, Servos, Serial)
    initHardware();
    
    // 2. Initialize Comms (WiFi & Blynk)
    initComms();
    
    // 3. Setup Timer
    // Send sensor data every 2000ms (2 seconds)
    timer.setInterval(2000L, sendSensorData);
    
    Serial.println("System Ready. Waiting for Trash...");
}

void loop() {
    // 1. Keep Background Tasks Alive
    runComms(); // Keeps Blynk connected
    timer.run(); // Checks if it's time to run sendSensorData

    // 2. Check for Incoming Sorting Commands (From Pi via V5)
    int cmd = getSortingCommand(); // Returns 0, 1, 2, or 3
    
    if (cmd != 0 && !isProcessing) {
        Serial.print("Executing Sort Command: ");
        Serial.println(cmd);
        
        isProcessing = true;
        activateSorter(cmd); // Blocks until servo move is done
        indicateSortingComplete(); // Beep & Turn off LED
        isProcessing = false;
        
        Serial.println("Sort Complete. Ready.");
    }

    // 3. Check IR Sensor (The Trigger)
    // Only check if we aren't already busy sorting
    if (digitalRead(PIN_IR_SENSOR) == LOW && !isProcessing) {
        Serial.println("Trash Detected! Signaling Pi...");
        indicateTrashDetected(); // Beep & Turn on LED
        
        // A. Tell Pi to Scan (Write 1 to V4)
        sendIRStatus(true); 
        
        // B. Wait/Debounce to prevent spamming while Pi thinks
        // We block here briefly to let the trash settle and Pi snap the photo
        delay(3000); 
        
        // C. Reset Trigger (Write 0 to V4)
        sendIRStatus(false);
    }
}