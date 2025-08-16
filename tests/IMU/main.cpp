#include <Arduino.h>

#include "IMU.h"

IMU imu;


void ISR() {
    imu.calibrate();
    Serial.println("IMU calibrated");
}

void setup() {
    Serial.begin(115200);
    while(!Serial);
    imu.init();
    imu.start();

    pinMode(CAL_BUTTON_PIN, INPUT_PULLUP); // Set calibration button pin as input with pull-up resistor
    attachInterrupt(digitalPinToInterrupt(CAL_BUTTON_PIN), ISR, FALLING);
}

void loop() {
    static char buffer[100];
    static long millis_start = millis();
    if (millis() - millis_start > 500) {
        millis_start = millis();
        
        FusionEuler angles = imu.getEulerAngles();
        sprintf(buffer, "Roll: %.2f, Pitch: %.2f, Yaw: %.2f", angles.angle.roll, angles.angle.pitch, angles.angle.yaw);
        Serial.println(buffer);
    }
}