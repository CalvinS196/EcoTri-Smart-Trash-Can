#ifndef HARDWARE_H
#define HARDWARE_H

#include <Arduino.h>
#include <ESP32Servo.h>
#include <Stepper.h>
#include "Config.h"

void initHardware();
float getDistance(int trig, int echo);
void activateSorter(int trashType);
void indicateTrashDetected();
void indicateSortingComplete();

#endif