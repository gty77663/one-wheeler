#pragma once

#include <math.h>
#include <Wire.h>
#include "RPi_Pico_TimerInterrupt.h"
#include "BMI160Gen.h"
#include "Fusion/Fusion.h"
#include "pins.h"

#define DEFAULT_GYRO_RATE BMI160_GYRO_RATE_1600HZ
#define DEFAULT_ACCEL_RATE BMI160_ACCEL_RATE_1600HZ
#define DEFAULT_GYRO_RANGE BMI160_GYRO_RANGE_125
#define DEFAULT_ACCEL_RANGE BMI160_ACCEL_RANGE_2G

#define IMU_UPDATE_RATE 0.01f // 10ms update rate
#define IMU_TIMER_N 1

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
    int gyro[3]; 
    int accel[3];
} IMURawData; 

typedef struct {
    float gyro[3];      // Gyroscope data in degrees/second
    float accel[3];     // Accelerometer data in g
} IMURealData; 

typedef struct {
    BMI160GyroRate gyroRate; // Gyroscope output data rate
    BMI160AccelRate accelRate; // Accelerometer output data rate
    BMI160GyroRange gyroRange; // Gyroscope full-scale range
    BMI160AccelRange accelRange; // Accelerometer full-scale range
} IMUConfig;

typedef struct {
    float roll_offset;   // Roll angle in degrees
    float pitch_offset;  // Pitch angle in degrees
    float yaw_offset;    // Yaw angle in degrees
} IMUEulerCalibration;

class IMU{
public:
    IMU() : imu_timer(IMU_TIMER_N), cal({0.0, 0.0, 0.0}) {}

    void setConfig(IMUConfig config);
    void setPins(uint8_t SCLPin, uint8_t SDAPin);
    void init();
    void start();
    void stop();
    FusionEuler getEulerAngles();
    IMURealData getSensors();
    void calibrate();

private:
    void processRawData();
    void update();

    static bool  timerISR(struct repeating_timer *t);
    static IMU* instance; // Pointer to the current IMU instance
    RPI_PICO_Timer imu_timer;
    IMUConfig config;
    IMURawData rawData; // Raw data from the IMU
    IMURealData realData; // Real-world data converted from raw data
    FusionEuler eulerAngles; // Euler angles calculated from the IMU data
    FusionAhrs ahrs;
    IMUEulerCalibration cal;
}; 