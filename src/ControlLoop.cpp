#include "ControlLoop.h"

void ControlLoop::init(void) {
    imu.init();
    imu.start();
    pidWheel.SetMode(AUTOMATIC);
    pidReactionWheel.SetMode(AUTOMATIC);
    millis_tmp = millis();
}

void ControlLoop::update(void) {
    if (!escRdy) {
        initESCs();
    }

    angles = imu.getEulerAngles();
    
    pidWheel.Compute();
    pidReactionWheel.Compute();
    updateESCs();
}

void ControlLoop::initESCs() {
    if (millis() - millis_tmp < 3000) {
        wheelESC.setCommand(0);
        reactionWheelESC.setCommand(0);
    }  
    else if (millis() - millis_tmp < 4000) {
        wheelESC.setCommand(10);
        reactionWheelESC.setCommand(10);
    }  
    else if (millis() - millis_tmp < 5000) {
        wheelESC.setThrottle(0.52);
        reactionWheelESC.setThrottle(0.52);
        reactionWheelESC.setCommand(10);
    }
    else {
        escRdy = true; // Set the flag to true when ESCs are ready
    }
}

// forward: 0.0 - 0.5, backward: 0.5 - 1.0 
void ControlLoop::updateESCs() {
    wheelESC.setThrottle(convertThrottle(wheelLoop.throttle));
    reactionWheelESC.setThrottle(convertThrottle(reactionWheelLoop.throttle));
}

void ControlLoop::convertThrottle(double throttle, double* convertedThrottle) {
    if (throttle > 0.0) {
        *convertedThrottle = throttle; // Forward
    } else if (throttle < 0.0) {
        *convertedThrottle = -throttle + 0.5; // Backward
    } else {
        *convertedThrottle = 0.0; // Stop
    }
}

double ControlLoop::convertThrottle(double throttle) {
    if (throttle > 0.0) {
        return throttle; // Forward
    } else if (throttle < 0.0) {
        return -throttle + 0.5; // Backward
    }
    return 0.0; // Stop
}

void ControlLoop::setWheelSetpoint(uint8_t setpoint){
    wheelLoop.setpoint = setpoint * wheelLoop.extControlCoeff;
}

void ControlLoop::setReactionWheelSetpoint(uint8_t setpoint) {
    reactionWheelLoop.setpoint = setpoint * reactionWheelLoop.extControlCoeff;
}

ControlLoop cl;