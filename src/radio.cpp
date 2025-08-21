#include "radio.h"

Radio* Radio::instance = nullptr;

void Radio::ISRHandler(uint8_t channel_n) {
    if (instance && channel_n < instance->channelCount) {
        if (digitalRead(instance->channelPins[channel_n]) == HIGH) {
            instance->channel_timers[channel_n] = micros(); // Set value to 1 on HIGH
        } else {
            instance->channel_values[channel_n] = ((micros() - instance->channel_timers[channel_n] - RADIO_MIN_DUTY_US) / (RADIO_MAX_DUTY_US - RADIO_MIN_DUTY_US)) * 100;
        }
    }
}

void Radio::ch1_ISR(){ISRHandler(0);}
void Radio::ch2_ISR(){ISRHandler(1);}
void Radio::ch3_ISR(){ISRHandler(2);}
void Radio::ch4_ISR(){ISRHandler(3);}
void Radio::ch5_ISR(){ISRHandler(4);}
void Radio::ch6_ISR(){ISRHandler(5);}
void Radio::ch7_ISR(){ISRHandler(6);}
void Radio::ch8_ISR(){ISRHandler(7);}

void Radio::init(uint8_t ch_count, uint8_t pins[8]) {
    instance = this; // Set the static instance pointer to this instance

    channelCount = ch_count;
    if (channelCount > 8) channelCount = 8; // Limit to
    if (channelCount < 1) channelCount = 1; // At least one channel
    for (uint8_t i = 0; i < channelCount; i++) {
        channelPins[i] = pins[i];
        pinMode(channelPins[i], INPUT);
        channel_values[i] = 0;
        attachInterrupt(channelPins[i], channel_isr[i], CHANGE); // Attach interrupt for each channel pin
    }
}

void Radio::readChannel(uint8_t channel_n, uint16_t *value) {
    if (channel_n < channelCount) {
        *value = channel_values[channel_n];
    } else {
        *value = 0; // Return 0 if channel number is out of range
    }
}