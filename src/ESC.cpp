#include "ESC.h"

void RobotESC::init() {
    wheelESC.init();
    reactionWheelESC.init();
    
    if (millis()< 3000) {
        wheelESC.setCommand(0);
        reactionWheelESC.setCommand(0);
    }  
    else if (millis() < 4000) {
        wheelESC.setCommand(10);
        reactionWheelESC.setCommand(10);
    }  
}

void RobotESC::update() {
    wheelESC.setThrottle(wheelSpeed + 1.0f);
    reactionWheelESC.setThrottle(reactionWheelSpeed + 1.0f);
}