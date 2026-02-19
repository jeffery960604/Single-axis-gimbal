#ifndef GIMBAL_HPP
#define GIMBAL_HPP

#include "Filters.hpp"
#include "IMU.hpp"
#include "Motor.hpp"
#include "PID.hpp"

class GimbalController {
public:
  GimbalController(IMU &imu, Motor &motor, PID &pid,
                   ComplementaryFilter &filter)
      : imu(imu), motor(motor), pid(pid), filter(filter), targetAngle(0) {}

  void setTargetAngle(double angle) { targetAngle = angle; }

  void update(double dt) {
    // 1. Read sensor data
    IMUData data = imu.read();

    // 2. Calculate current angle from accelerometer (simplification)
    // For single axis, assume we care about pitch or roll
    double accelAngle =
        atan2(data.accelY, data.accelZ) * 57.2957795; // rad to deg

    // 3. Filter data
    double currentAngle = filter.update(accelAngle, data.gyroX, dt);

    // 4. PID control
    double controlOutput = pid.calculate(targetAngle, currentAngle, dt);

    // 5. Apply to motor
    motor.setPower(controlOutput);
  }

private:
  IMU &imu;
  Motor &motor;
  PID &pid;
  ComplementaryFilter &filter;
  double targetAngle;
};

#endif // GIMBAL_HPP
