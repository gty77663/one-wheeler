#pragma once

#include <Arduino.h>

#define RADIO_MIN_DUTY_US 1000 // 50Hz for PWM
#define RADIO_MAX_DUTY_US 2000 // 50Hz for PWM

enum RadioChannels {
    CH1 = 0,
    CH2,
    CH3,
    CH4,
    CH5,
    CH6,
    CH7,
    CH8
};

class Radio {
public:
    void init(uint8_t ch_count, uint8_t pins[8]);
    void readChannel(RadioChannels channel_n, uint8_t *value);

private:
    static Radio* instance;
    uint8_t channelCount; // Number of channels
    uint8_t channelPins[8]; // Array of channel pins
    uint8_t channel_values[8]; // In percentage from 0 to 100
    unsigned long channel_timers[8];
    static void ISRHandler(RadioChannels channel_n);
    static void ch1_ISR();
    static void ch2_ISR();
    static void ch3_ISR();
    static void ch4_ISR();
    static void ch5_ISR();
    static void ch6_ISR();
    static void ch7_ISR();
    static void ch8_ISR();
    void (*channel_isr[8])() = {
        ch1_ISR, ch2_ISR, ch3_ISR, ch4_ISR,
        ch5_ISR, ch6_ISR, ch7_ISR, ch8_ISR
    };
};