#include "radio.h"

Radio* Radio::instance = nullptr;

void Radio::ISRHandler(RadioChannels channel_n) {
    uint8_t ch_num_local = static_cast<uint8_t>(channel_n);
    if (instance && ch_num_local < instance->channelCount) {
        if (digitalRead(instance->channelPins[ch_num_local]) == HIGH) {
            instance->channel_timers[ch_num_local] = micros(); // Set value to 1 on HIGH
        } else {
            unsigned long raw_pulse_width = micros() - instance->channel_timers[ch_num_local];
            raw_pulse_width = constrain(raw_pulse_width, RADIO_MIN_DUTY_US, RADIO_MAX_DUTY_US);
            uint16_t pulse_width = ceil((double)raw_pulse_width / 100) * 100;
            instance->channel_values[ch_num_local] = static_cast<float>(pulse_width - RADIO_MIN_DUTY_US) / static_cast<float>(RADIO_MAX_DUTY_US - RADIO_MIN_DUTY_US) * 100.0f;
        }
    }
}

void Radio::ch1_ISR(){ISRHandler(CH1);}
void Radio::ch2_ISR(){ISRHandler(CH2);}
void Radio::ch3_ISR(){ISRHandler(CH3);}
void Radio::ch4_ISR(){ISRHandler(CH4);}
void Radio::ch5_ISR(){ISRHandler(CH5);}
void Radio::ch6_ISR(){ISRHandler(CH6);}
void Radio::ch7_ISR(){ISRHandler(CH7);}
void Radio::ch8_ISR(){ISRHandler(CH8);}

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

void Radio::readChannel(RadioChannels channel_n, uint8_t *value) {
    uint8_t ch_num_local = static_cast<uint8_t>(channel_n);
    if (ch_num_local < channelCount) {
        *value = channel_values[ch_num_local];
    } else {
        *value = 0; // Return 0 if channel number is out of range
    }
}