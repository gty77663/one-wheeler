#include "ControlLoop.h"

void ControlLoop::init(void) {
    imu.init();
    imu.start();
    wheelESC.init();
    reactionWheelESC.init();
    pidWheel.SetMode(AUTOMATIC);
    pidReactionWheel.SetMode(AUTOMATIC);
    millis_tmp = millis();
}

void ControlLoop::update(void) {
    if (!escRdy) {
        initESCs();
    }

    angles = imu.getEulerAngles();
    
    if ((double)(angles.angle.pitch) > 0.0) {
        whDir = -1;
    }
    else {
        whDir = 1;
    }
    if ((double)(angles.angle.roll) > 0.0) {
        rwDir = -1;
    }
    else {
        rwDir = 1;
    }
    whInput = (double)(angles.angle.pitch) * (double)(whDir); // Angle should always be negative, so the PID goes only up, it is then accounted with direction var
    whSetpoint = 0.0;
    rwInput = (double)(angles.angle.roll) * (double)(rwDir); // Angle should always be negative, so the PID goes only up, it is then accounted with direction var
    rwSetpoint = 0.0;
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
        reactionWheelESC.setCommand(13);
    }    
    else if (millis() - millis_tmp < 5000) {
        wheelESC.setCommand(10);
        reactionWheelESC.setCommand(10);
    }  
    else if (millis() - millis_tmp < 6000) {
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
    wheelESC.setThrottle(convertThrottle(whOutput, whDir));
    reactionWheelESC.setThrottle(convertThrottle(rwOutput, rwDir));

    delay(2);

    uint64_t raw_telemetry_1, raw_telemetry_2;
    DShot::Telemetry telemetry = {0};
    if (wheelESC.getRawTelemetry(raw_telemetry_1)) {
        wheelESC.decodeTelemetry(raw_telemetry_1, telemetry);
    }
    if (reactionWheelESC.getRawTelemetry(raw_telemetry_2)) {
        reactionWheelESC.decodeTelemetry(raw_telemetry_2, telemetry);
    }

    Serial.print("wheel th: ");
    Serial.print(convertThrottle(whOutput, whDir));
    Serial.print(", wheel dir: ");
    Serial.print(whDir);
    Serial.print(", reaction wheel th: ");
    Serial.print(convertThrottle(rwOutput, rwDir));
    Serial.print(", reaction wheel dir: ");
    Serial.print(rwDir);
    Serial.print(", pitch: ");
    Serial.print(angles.angle.pitch);
    Serial.print(", roll: ");
    Serial.println(angles.angle.roll);
}

void ControlLoop::convertThrottle(double throttle, double* convertedThrottle, int8_t direction) {
    if (throttle > 0.0) {
        *convertedThrottle = throttle; // Forward
    } else if (throttle < 0.0) {
        *convertedThrottle = -throttle + 0.5; // Backward
    } else {
        *convertedThrottle = 0.0; // Stop
    }
}

double ControlLoop::convertThrottle(double throttle, int8_t direction) {
    if (direction < 0) {
        //if (throttle >= 0.1) {
            return throttle; // Limit min forward throttle to 0.6
        //}
        return 0.0; // Forward
    } else if (direction > 0) {
        //if (throttle + 0.5 >= 0.6) {
            return throttle + 0.5; // Limit max backward throttle to 0.6
        //}
        return 0.5; // Backward
    }
    return 0.0; // Stop
}

void ControlLoop::setWheelSetpoint(double setpoint){
    whSetpoint = setpoint * whExtControlCoeff;
}

ControlLoop cl;