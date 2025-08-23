#include <Arduino.h>
#include "ControlLoop.h"
#include "radio.h"


ControlLoop controlLoop;
Radio radio;

void setup() {
  controlLoop.init();
  radio.init(RADIO_CH_N, (uint8_t[8]){RADIO_CH1_PIN, RADIO_CH2_PIN, 0, 0, 0, 0, 0, 0});
}

void loop() {
  controlLoop.update();
}