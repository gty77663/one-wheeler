#include "Arduino.h"
#include "pins.h"

#define ON_TIME 1000 // Time in milliseconds to turn the propellers on
#define OFF_TIME 1000 // Time in milliseconds to turn the propellers off

void setup() {
    pinMode(LEFT_PROP_PIN, OUTPUT);
    pinMode(RIGHT_PROP_PIN, OUTPUT);
    
    Serial.begin(115200);
    Serial.println("Starting propeller test, press enter");
    while (!Serial);
}

void loop() {
    Serial.println("LEFT ON");
    digitalWrite(LEFT_PROP_PIN, HIGH);
    delay(ON_TIME);
    Serial.println("LEFT OFF");
    digitalWrite(LEFT_PROP_PIN, LOW);
    delay(OFF_TIME);
    Serial.println("RIGHT ON");
    digitalWrite(RIGHT_PROP_PIN, HIGH);
    delay(ON_TIME);
    Serial.println("RIGHT OFF");
    digitalWrite(RIGHT_PROP_PIN, LOW);
    delay(OFF_TIME);
}