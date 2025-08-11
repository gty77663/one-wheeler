#include <Arduino.h>

#include "IMU.h"
#include "RPi_Pico_TimerInterrupt.h"

IMU imu;
RPI_PICO_Timer ITimer1(1);

bool TimerISR(struct repeating_timer *t)
{
    imu.update();
    IMURealData sensors = imu.getSensors();
    FusionEuler angles = imu.getEulerAngles();
    char buffer[100];
    sprintf(buffer, "Roll: %.2f, Pitch: %.2f, Yaw: %.2f", angles.angle.roll, angles.angle.pitch, angles.angle.yaw);
    Serial.println(buffer);
    // sprintf(buffer, "Gyro: [%.2f, %.2f, %.2f], Accel: [%.2f, %.2f, %.2f]",
    //    sensors.gyro[0], sensors.gyro[1], sensors.gyro[2],
    //    sensors.accel[0], sensors.accel[1], sensors.accel[2]);
    // Serial.println(buffer);
    return true; // keep repeating
}

void setup() {
    Serial.begin(115200);
    while(!Serial);
    imu.init();
    ITimer1.attachInterruptInterval(IMU_UPDATE_RATE * 1000000, TimerISR);
}

void loop() {
    // Empty. Things are done in the timer interrupt.
}