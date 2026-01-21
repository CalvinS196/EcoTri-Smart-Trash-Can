// 1. Define Blynk Print before includes for debug output
#define BLYNK_PRINT Serial

#define NO_GLOBAL_BLYNK // Use the existing instance from main.cpp
#include <BlynkSimpleEsp32.h>
#include "Comms.h"

// --- Global Variables ---
// Store command received from Pi (via V5)
volatile int incomingCommand = 0;

// --- Blynk Callback: Receiving Data ---
// This triggers AUTOMATICALLY when the Raspberry Pi updates V5
BLYNK_WRITE(V_CLASSIFIER_RESULT) {
    int pinValue = param.asInt(); // 1=Plastic, 2=Metal, 3=Paper
    
    if (pinValue > 0) {
        incomingCommand = pinValue;
        Serial.print("CMD Received from Pi: ");
        Serial.println(incomingCommand);
        
        // Optional: Acknowledge in Terminal
        Blynk.virtualWrite(V_NOTIF_MSG, "Sorting..."); 
    }
}

// --- Public Functions ---

void initComms() {
    Serial.begin(115200);
    Serial.println("Starting Comms...");

    // This handles WiFi AND Blynk connection in one line
    // It blocks execution until connected
    Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS);
    
    Serial.println("Blynk Connected!");
    Blynk.virtualWrite(V_NOTIF_MSG, "System Online");
}

void runComms() {
    // This maintains the connection to the Cloud
    Blynk.run();
}

void updateBinLevels(float paperLevel, float metalLevel, float plasticLevel) {
    // Send data to the App gauges
    Blynk.virtualWrite(V_LEVEL_PAPER, paperLevel);
    Blynk.virtualWrite(V_LEVEL_METAL, metalLevel);
    Blynk.virtualWrite(V_LEVEL_PLASTIC, plasticLevel);
}

void sendIRStatus(bool detected) {
    // Send 1 (Trash Detected) or 0 (Clear) to V4
    // The Raspberry Pi watches this pin to start its camera logic
    Blynk.virtualWrite(V_IR_STATUS, detected ? 1 : 0);
    
    if(detected) {
        Serial.println("IR Triggered -> Sent to Blynk V4");
    }
}

void sendNotification(String message) {
    // Send text to V3 (Label/Terminal Widget on App)
    Blynk.virtualWrite(V_NOTIF_MSG, message);
}

int getSortingCommand() {
    // Return the stored command to Main.cpp
    int cmd = incomingCommand;
    
    // Reset immediately so we don't sort the same item twice
    incomingCommand = 0; 
    
    return cmd;
}