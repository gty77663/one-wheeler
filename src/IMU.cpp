#include "IMU.h"

void IMU::setConfig(IMUConfig config) {
    config = config;
    BMI160.setGyroRate(config.gyroRate);
    BMI160.setAccelRate(config.accelRate);
    BMI160.setFullScaleGyroRange(config.gyroRange);
    BMI160.setFullScaleAccelRange(config.accelRange);
    Wire.setSCL(config.SCLPin);
    Wire.setSDA(config.SDAPin);
}

void IMU::init(void) {
    BMI160.begin(BMI160GenClass::I2C_MODE); // Initialize IMU with I2C mode and default address
    setConfig({
        DEFAULT_GYRO_RATE,
        DEFAULT_ACCEL_RATE,
        DEFAULT_GYRO_RANGE,
        DEFAULT_ACCEL_RANGE,
        IMU_SCL_PIN,
        IMU_SDA_PIN
    });
}

void IMU::poll() {
    BMI160.readGyro(rawData.gyro[0], rawData.gyro[1], rawData.gyro[2]);
    BMI160.readAccelerometer(rawData.accel[0], rawData.accel[1], rawData.accel[2]);
}

EulerAngles IMU::getAnglesAccel(void) {
    EulerAngles angles;
    angles.roll = -atan2(-rawData.accel[0], rawData.accel[1]); // Convert to degrees
    angles.pitch = -atan2(-rawData.accel[2], sgn(rawData.accel[1] * sqrt(rawData.accel[0]^2 + rawData.accel[1]^2))); // Convert to degrees
    return angles;
}