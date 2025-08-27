#include <Arduino.h>
#include "radio.h"
#include "pins.h"

Radio radio;

void setup() {
    Serial.begin(115200);
    while(!Serial);
    radio.init(RADIO_CH_N, (uint8_t[8]){RADIO_CH1_PIN, RADIO_CH2_PIN, 0, 0, 0, 0, 0, 0});
}

void loop() {
    uint8_t ch1_value = 0;
    uint8_t ch2_value = 0;
    char buf[50] = {0};
    radio.readChannel(CH1, &ch1_value);
    radio.readChannel(CH2, &ch2_value);
    sprintf(buf, "CH1: %u, CH2: %u", ch1_value, ch2_value);
    Serial.println(buf);
    delay(100); // Read every 100 ms
}