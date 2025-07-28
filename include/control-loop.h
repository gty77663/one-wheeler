#pragma once

#include "Arduino.h"
#include "hardware/pio.h"
#include <vector>
#include <BMI160Gen.h>
#include <dshot/esc.h>
#include <Wire.h>
#include "ESC.h"
#include "IMU.h"
#include "pins.h"


 


class ControlLoop {
public:
    ControlLoop() : escs(ESCConfig{WHEEL_ESC_PIN, REACTION_WHEEL_ESC_PIN, ESC_FORWARD, ESC_FORWARD}) {}
    EulerAngles angles; // Current angles

    void init(void);
    void update(void);
    void initESC(ESCConfig config);

private:
    BMI160GenClass* imu; // IMU instance
    RobotESC escs; // ESCs instance
    IMU imu;

    void updateAngles();
};