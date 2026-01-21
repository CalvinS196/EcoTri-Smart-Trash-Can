#include <Arduino.h>
#include <ESP32Servo.h> 
#include <Stepper.h>
#include "Hardware.h"
#include "Config.h"

// --- Objects ---
Servo sorterServo;
// Stepper sequence: 1-3-2-4 is standard for 28BYJ-48
Stepper myStepper(STEPS_PER_REV, PIN_STEP_1, PIN_STEP_3, PIN_STEP_2, PIN_STEP_4);

// --- Position Constants (Steps) ---
const int POS_PAPER   = 682;       // Position 0
const int POS_PLASTIC = 1365;     // Position 1 (~120 deg)
const int POS_METAL   = 0;    // Position 2 (~240 deg)

// --- Servo Angles (Based on your test code) ---
const int SERVO_HOME = 90;       // Holding position
const int SERVO_DUMP = 50;       // Dumping position

// --- State Variables ---
int currentStepperPos = POS_PAPER; // Assuming we start at 0 (Paper)

void initHardware() {
    // 1. Pin Modes
    pinMode(PIN_IR_SENSOR, INPUT_PULLUP);
    pinMode(PIN_BUZZER, OUTPUT);
    pinMode(PIN_LED_STATUS, OUTPUT);
    digitalWrite(PIN_BUZZER, LOW); // Ensure buzzer is off
    digitalWrite(PIN_LED_STATUS, LOW); // Ensure LED is off
    
    // Ultrasonics
    pinMode(PIN_PLA_TRIG, OUTPUT); pinMode(PIN_PLA_ECHO, INPUT);
    pinMode(PIN_MET_TRIG, OUTPUT); pinMode(PIN_MET_ECHO, INPUT);
    pinMode(PIN_PAP_TRIG, OUTPUT); pinMode(PIN_PAP_ECHO, INPUT);

    // 2. Initialize Servo (UPDATED SETTINGS)
    // ESP32 requires specific frequency settings to avoid jitter
    sorterServo.setPeriodHertz(50);      // Standard 50Hz servo
    sorterServo.attach(PIN_SERVO, 500, 2500); // 500us-2500us pulse width
    
    sorterServo.write(SERVO_HOME); // Go to Home (90) immediately
    
    // 3. Initialize Stepper
    myStepper.setSpeed(12); // 12 RPM (Matches your test code)
}

float getDistance(int trig, int echo) {
    digitalWrite(trig, LOW); delayMicroseconds(2);
    digitalWrite(trig, HIGH); delayMicroseconds(10);
    digitalWrite(trig, LOW);
    
    // 30ms timeout prevents system freeze
    long duration = pulseIn(echo, HIGH, 30000); 
    
    if (duration == 0) return 999.0; 
    return (duration * 0.034) / 2.0;
}

void activateSorter(int trashType) {
    int target = POS_METAL; // Default
    
    // Map Command to Position (1=Plastic, 2=Metal, 3=Paper)
    if (trashType == 1) target = POS_METAL;
    else if (trashType == 2) target = POS_PAPER;
    else if (trashType == 3) target = POS_PLASTIC;

    // 1. Move Stepper
    int delta = target - currentStepperPos;
    if (delta != 0) {
        Serial.print("Moving Stepper steps: ");
        Serial.println(delta);
        myStepper.step(delta);
        currentStepperPos = target; 
    }

    // 2. Swing Servo (UPDATED LOGIC)
    Serial.println("Dumping Trash...");
    delay(500);             // Stabilize before dumping
    
    sorterServo.write(SERVO_DUMP); // Move to 50 degrees
    delay(2000);            // Wait 2 seconds (Matches your test code)
    
    sorterServo.write(SERVO_HOME); // Return to 90 degrees
    delay(1000);            // Wait for return
}

void indicateTrashDetected() {
    digitalWrite(PIN_LED_STATUS, HIGH); // LED ON
    digitalWrite(PIN_BUZZER, HIGH);
    delay(100);
    digitalWrite(PIN_BUZZER, LOW);
}

void indicateSortingComplete() {
    digitalWrite(PIN_LED_STATUS, LOW); // LED OFF
    
    // Double beep
    digitalWrite(PIN_BUZZER, HIGH);
    delay(100);
    digitalWrite(PIN_BUZZER, LOW);
    delay(100);
    digitalWrite(PIN_BUZZER, HIGH);
    delay(100);
    digitalWrite(PIN_BUZZER, LOW);
}