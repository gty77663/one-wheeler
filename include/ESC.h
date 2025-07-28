#pragma once

#include <stdint.h>
#include "dshot/esc.h"

enum EscDirection {
    ESC_FORWARD,
    ESC_BACKWARD
};

typedef struct {
    uint8_t wheelEscPin; // Pin for the wheel ESC
    uint8_t reactionWheelEscPin; // Pin for the reaction wheel ESC
    EscDirection wheelDirection; // Direction of the wheel ESC
    EscDirection reactionWheelDirection; // Direction of the reaction wheel ESC
} ESCConfig;

class RobotESC {
public:
    RobotESC(ESCConfig config) : config(config), 
                                 wheelESC(config.wheelEscPin, pio0, DShot::Type::Normal, DShot::Speed::DS300, 10),
                                 reactionWheelESC(config.reactionWheelEscPin, pio1, DShot::Type::Normal, DShot::Speed::DS300, 10) {}
    void init();
    void update();
private:
    ESCConfig config;
    DShot::ESC wheelESC; // ESC for the wheel
    DShot::ESC reactionWheelESC; // ESC for the reaction wheel
    float wheelSpeed = 0.0f; // Current speed of the wheel ESC, -0.5 to 0.5
    float reactionWheelSpeed = 0.0f; // Current speed of the reaction wheel, -0.5 to 0.5
};