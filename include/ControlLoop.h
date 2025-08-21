#pragma once

#include <stdint.h>
#include "Arduino.h"
#include "PID_v1.h"
#include "dshot/esc.h"
#include "IMU.h"
#include "pins.h"

typedef struct
{
    double throttle;   // Speed of the wheel ESC, -0.5 to 0.5
    double Kp, Ki, Kd; // PID coefficients
    double setpoint;   // Desired angle
} ControlLoopInstance;

class ControlLoop
{
public:
    ControlLoop() : wheelESC(WHEEL_ESC_PIN, pio0, DShot::Type::Normal, DShot::Speed::DS300, 10),
                    reactionWheelESC(REACTION_WHEEL_ESC_PIN, pio1, DShot::Type::Normal, DShot::Speed::DS300, 10),
                    pidWheel((double *)(&angles.angle.pitch), &wheelLoop.throttle, &wheelLoop.setpoint, wheelLoop.Kp, wheelLoop.Ki, wheelLoop.Kd, DIRECT),
                    pidReactionWheel((double *)(&angles.angle.roll), &reactionWheelLoop.throttle, &reactionWheelLoop.setpoint, reactionWheelLoop.Kp, reactionWheelLoop.Ki, reactionWheelLoop.Kd, DIRECT) {}

    void init(void);
    void update(void);
    void setWheelSetpoint(double setpoint) {
        wheelLoop.setpoint = setpoint;
    }
    void setReactionWheelSetpoint(double setpoint);

private:
    IMU imu;
    DShot::ESC wheelESC;
    DShot::ESC reactionWheelESC;
    bool escRdy = false; // Flag to check if ESC is ready
    unsigned long millis_tmp = 0;
    FusionEuler angles;             // Current angles
    PID pidWheel, pidReactionWheel; // PID controllers for wheel and reaction wheel
    ControlLoopInstance wheelLoop = {0.0, 1.0, 0.0, 0.0, 0.0};
    ControlLoopInstance reactionWheelLoop = {0.0, 1.0, 0.0, 0.0, 0.0};
    void initESCs();
    void updateESCs();
    static void convertThrottle(double throttle, double *convertedThrottle);
    static double convertThrottle(double throttle);
};

extern ControlLoop cl; // Declare the ControlLoop instance to be used in main.cpp