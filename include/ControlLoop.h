#pragma once

#include <stdint.h>
#include "Arduino.h"
#include "PID_v1.h"
#include "dshot/esc.h"
#include "IMU.h"
#include "pins.h"

#define WHEEL_KP 0
#define WHEEL_KI 0.0
#define WHEEL_KD 0.0
#define WHEEL_EXT_CONTROL_COEFF 0.1 // Coeficient by which external control(0-100) input is multiplied, normaly close to 0

#define REACTION_WHEEL_KP 0.01
#define REACTION_WHEEL_KI 0.001
#define REACTION_WHEEL_KD 0.0
#define REACTION_WHEEL_EXT_CONTROL_COEFF 0.1 // Coeficient by which external control(0-100) input is multiplied, normaly close to 0

typedef struct
{
    double throttle;   // Speed of the wheel ESC, 0.0 to 1.0
    int8_t direction;  // Direction of the wheel ESC, 0 or 1, changes based angle sign
    double Kp, Ki, Kd; // PID coefficients
    double setpoint;   // Desired angle
    double extControlCoeff; // Coeficient by which external control(0-100) input is multiplied, normaly close to 0
} ControlLoopInstance;

class ControlLoop
{
public:
    ControlLoop() : wheelESC(WHEEL_ESC_PIN, pio0, DShot::Type::Bidir, DShot::Speed::DS300, 10),
                    reactionWheelESC(REACTION_WHEEL_ESC_PIN, pio1, DShot::Type::Bidir, DShot::Speed::DS300, 10),
                    // pidWheel((double *)(&angles.angle.pitch), &wheelLoop.throttle, &wheelLoop.setpoint, wheelLoop.Kp, wheelLoop.Ki, wheelLoop.Kd, DIRECT),
                    pidWheel(&whInput, &whOutput, &whSetpoint, WHEEL_KP, WHEEL_KI, WHEEL_KD, DIRECT),
                    pidReactionWheel(&rwInput, &rwOutput, &rwSetpoint, REACTION_WHEEL_KP, REACTION_WHEEL_KI, REACTION_WHEEL_KD, DIRECT) {}
                    //pidReactionWheel((double *)(&angles.angle.roll), &reactionWheelLoop.throttle, &reactionWheelLoop.setpoint, reactionWheelLoop.Kp, reactionWheelLoop.Ki, reactionWheelLoop.Kd, DIRECT) {}

    void init(void);
    void update(void);
    void setWheelSetpoint(double setpoint);

private:
    IMU imu;
    DShot::ESC wheelESC;
    DShot::ESC reactionWheelESC;
    bool escRdy = false; // Flag to check if ESC is ready
    unsigned long millis_tmp = 0;
    FusionEuler angles;             // Current angles
    PID pidWheel, pidReactionWheel; // PID controllers for wheel and reaction wheel
    double whSetpoint, whInput, whOutput, whExtControlCoeff;
    double rwSetpoint, rwInput, rwOutput, rwExtControlCoeff;
    int8_t whDir, rwDir;
    // ControlLoopInstance wheelLoop = {0.0, 0, WHEEL_KP, WHEEL_KI, WHEEL_KD, 0.0, WHEEL_EXT_CONTROL_COEFF};
    // ControlLoopInstance reactionWheelLoop = {0.0, 0, REACTION_WHEEL_KP, REACTION_WHEEL_KI, REACTION_WHEEL_KD, 0.0, REACTION_WHEEL_EXT_CONTROL_COEFF};
    void initESCs();
    void updateESCs();
    static void convertThrottle(double throttle, double *convertedThrottle, int8_t direction);
    static double convertThrottle(double throttle, int8_t direction);
};

extern ControlLoop cl; // Declare the ControlLoop instance to be used in main.cpp