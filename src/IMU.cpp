#include "IMU.h"


IMU* IMU::instance = nullptr;

void IMU::setConfig(IMUConfig config) {
    memcpy(&this->config, &config, sizeof(IMUConfig));
    BMI160.setGyroRate(config.gyroRate);
    BMI160.setAccelRate(config.accelRate);
    BMI160.setFullScaleGyroRange(config.gyroRange);
    BMI160.setFullScaleAccelRange(config.accelRange);
}

void IMU::setPins(uint8_t SCLPin, uint8_t SDAPin) {
    Wire.setSCL(SCLPin);
    Wire.setSDA(SDAPin);
}

void IMU::init(void) {
    instance = this; // Set the static instance pointer to this instance

    setPins(IMU_SCL_PIN, IMU_SDA_PIN);
    BMI160.begin(BMI160GenClass::I2C_MODE); // Initialize IMU with I2C mode and default address
    setConfig({
        DEFAULT_GYRO_RATE,
        DEFAULT_ACCEL_RATE,
        DEFAULT_GYRO_RANGE,
        DEFAULT_ACCEL_RANGE
    });

    FusionAhrsInitialise(&ahrs);
}

void IMU::update() {
    BMI160.readGyro(rawData.gyro[0], rawData.gyro[1], rawData.gyro[2]);
    BMI160.readAccelerometer(rawData.accel[0], rawData.accel[1], rawData.accel[2]);
    processRawData();

    FusionAhrsUpdateNoMagnetometer(&ahrs,
        {realData.gyro[0], realData.gyro[1], realData.gyro[2]},
        {realData.accel[0], realData.accel[1], realData.accel[2]},
        IMU_UPDATE_RATE
    );

    eulerAngles = FusionQuaternionToEuler(FusionAhrsGetQuaternion(&ahrs));
    eulerAngles.angle.pitch -= cal.pitch_offset; // Adjust pitch with calibration offset
    eulerAngles.angle.roll -= cal.roll_offset; // Adjust roll with calibration offset
    eulerAngles.angle.yaw -= cal.yaw_offset; // Adjust yaw with calibration offset 
}

FusionEuler IMU::getEulerAngles() {
    return eulerAngles;
}

IMURealData IMU::getSensors()
{
    return realData;
}

void IMU::processRawData(void) {
    for (int i = 0; i < 3; i++) {
        // Convert raw gyroscope data to degrees/second
        // Full range if from -32758 to 32758, so we scale accordingly
        switch (config.gyroRange) {
            case BMI160_GYRO_RANGE_125:
                realData.gyro[i] = (rawData.gyro[i] * 125.0) / 32768.0; // 125 dps range
                break;
            case BMI160_GYRO_RANGE_250:
                realData.gyro[i] = (rawData.gyro[i] * 250.0) / 32768.0; // 250 dps range
                break;
            case BMI160_GYRO_RANGE_500:
                realData.gyro[i] = (rawData.gyro[i] * 500.0) / 32768.0; // 500 dps range
                break;
            case BMI160_GYRO_RANGE_1000:
                realData.gyro[i] = (rawData.gyro[i] * 1000.0) / 32768.0; // 1000 dps range
                break;
            case BMI160_GYRO_RANGE_2000:
                realData.gyro[i] = (rawData.gyro[i] * 2000.0) / 32768.0; // 2000 dps range
                break;
        }

        // Convert raw accelerometer data to g
        switch (config.accelRange) {
            case BMI160_ACCEL_RANGE_2G:
                realData.accel[i] = rawData.accel[i] / (float)(RANGE_2G); // 2g range
                break;
            case BMI160_ACCEL_RANGE_4G:
                realData.accel[i] = rawData.accel[i] / (float)(RANGE_4G); // 4g range
                break;
            case BMI160_ACCEL_RANGE_8G:
                realData.accel[i] = rawData.accel[i] / (float)(RANGE_8G); // 8g range
                break;
            case BMI160_ACCEL_RANGE_16G:
                realData.accel[i] = rawData.accel[i] / (float)(RANGE_16G); // 16g range
                break;
        }
    }
}

bool IMU::timerISR(struct repeating_timer *t) {
    instance->update(); // Call the update method of the current IMU instance

    return true;
}


void IMU::start() {
    imu_timer.attachInterruptInterval(IMU_UPDATE_RATE * 1000000,  timerISR);
}

void IMU::stop() {
    imu_timer.detachInterrupt();
}

void IMU::calibrate() {
    // Calibrate using absolute angles, to avoid previous calibration influence
    FusionEuler temp = getEulerAngles();
    temp.angle.roll += cal.roll_offset;
    temp.angle.pitch += cal.pitch_offset;
    temp.angle.yaw += cal.yaw_offset;

    cal.roll_offset = temp.angle.roll;
    cal.pitch_offset = temp.angle.pitch;
    cal.yaw_offset = temp.angle.yaw;
}