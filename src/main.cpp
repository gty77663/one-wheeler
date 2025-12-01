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
  uint8_t ch1_value = 0;
  uint8_t ch2_value = 0;
  radio.readChannel(CH1, &ch1_value);
  radio.readChannel(CH2, &ch2_value);
  // controlLoop.setWheelSetpoint(static_cast<double>(ch1_value) - 50.0); // Middle point is 50%, so offset it by -50 and turn into double.
  // TODO: Use ch2_value to activate props
}