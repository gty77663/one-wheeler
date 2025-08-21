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



















































/**
 * @file example-main.cpp
 * @author Joseph Duchesne <josephgeek@gmail.com
 * @brief 
 * @version 0.9
 * @date 2023-12-04
 * 
 * @copyright Copyright (c) Joseph Duchesne 2023
 * 
 */
/*
#include <math.h>
#include <stdio.h>
#include <Arduino.h>
#include "dshot/esc.h"


#define LIMIT_PRECISION(n, i) floor(pow(10,i)*n)/pow(10,i)

// todo: move pole pair to 2nd argument
DShot::ESC dshot(2, pio0, DShot::Type::Bidir, DShot::Speed::DS300, 10);

void setup() {
  Serial.begin(115200);
  dshot.init();
}

// the loop routine runs over and over again forever:
// todo: remove telemetry from here, include in dshot class
DShot::Telemetry telemetry = {0};
void loop() {
  
  //if (init_result) Serial.println("Dshot init success");
  //else Serial.println("DShot init failed");
  delay(2);
  //Serial.print("dshot: ");
  //print_bin(dshot.setCommand(1046));

  if (millis()< 3000) dshot.setCommand(0);  // 1046 is the example command
  else if (millis() < 4000) dshot.setCommand(13);  // extended telemetry enable
  else if (millis() < 5000) dshot.setCommand(10);  // 3d mode on
  else if (millis() < 6000) dshot.setThrottle(0.52); // https://github.com/betaflight/betaflight/issues/2879
  else {
    double throttle_up = (sin(millis()/1500.0f) / 4.0f) + 0.5f; // 0..1
    double throttle_down = (sin(millis()/1500.0f + M_PI)) / 4.0f;
    double current_throttle = throttle_up;
    if (throttle_up <= 0.5) current_throttle = throttle_down;
    current_throttle = LIMIT_PRECISION(current_throttle, 2);
    Serial.print("Throttle: ");
    Serial.println(current_throttle);
    dshot.setThrottle(current_throttle);
  }
  delay(2);  // wait for dshot PIO to be done
  uint64_t raw_telemetry;
  if (dshot.getRawTelemetry(raw_telemetry)) {
    //Serial.print("Tel: ");
    //print_bin(raw_telemetry);
    dshot.decodeTelemetry(raw_telemetry, telemetry);
    // Serial.print(telemetry.rpm);
    // Serial.print(", ");
    // Serial.print(telemetry.temperature_C);
    // Serial.print(", ");
    // Serial.print(telemetry.volts_cV/100); Serial.print("."); Serial.print(telemetry.volts_cV%100);
    // Serial.print(", ");
    // Serial.print(telemetry.amps_A);
    // Serial.print(", ");
    // Serial.print((float)telemetry.errors*100.0f/telemetry.reads, 3); Serial.println("");
    if (telemetry.reads % 1000 == 0) {
      telemetry.errors = 0;
      telemetry.reads = 0;
    }
  } else {
    Serial.println("No telemetry :(");
  }

}
*/