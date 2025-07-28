#pragma once

#include <math.h>
#include <Wire.h>
#include "BMI160Gen.h"
#include "pins.h"

#define DEFAULT_GYRO_RATE BMI160GyroRate::BMI160_GYRO_RATE_1600HZ
#define DEFAULT_ACCEL_RATE BMI160AccelRate::BMI160_ACCEL_RATE_1600HZ
#define DEFAULT_GYRO_RANGE BMI160GyroRange::BMI160_GYRO_RANGE_125
#define DEFAULT_ACCEL_RANGE BMI160AccelRange::BMI160_ACCEL_RANGE_2G

template <typename T> int sgn(T val) {
    return (T(0) < val) - (val < T(0));
}

typedef enum {
    RANGE_2G = 16384,  // 2g range
    RANGE_4G = 8192,   // 4g range
    RANGE_8G = 4096,   // 8g range
    RANGE_16G = 2048   // 16g range
} ACCEL_RANGE_LSB;

typedef struct {
    std::vector<int> gyro;      // Gyroscope data in degrees/second
    std::vector<int> accel;     // Accelerometer data in g
} IMURawData; 

typedef struct {
    int16_t roll;       // Roll angle in degrees
    int16_t pitch;      // Pitch angle in degrees
} EulerAngles;

typedef struct {
    BMI160GyroRate gyroRate; // Gyroscope output data rate
    BMI160AccelRate accelRate; // Accelerometer output data rate
    BMI160GyroRange gyroRange; // Gyroscope full-scale range
    BMI160AccelRange accelRange; // Accelerometer full-scale range
    uint8_t SCLPin;
    uint8_t SDAPin;
} IMUConfig;

class IMU{
public:
    void setConfig(IMUConfig config);
    void init();
    void poll();
    EulerAngles getAnglesAccel();

private:
    IMUConfig config;
    IMURawData rawData; // Raw data from the IMU
    
}; 