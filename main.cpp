#include "include/Gimbal.hpp"
#include <chrono>
#include <iostream>
#include <thread>

// Mock IMU Implementation
class MockIMU : public IMU {
public:
  bool begin() override { return true; }
  IMUData read() override {
    // Return dummy data
    return {0.0, 0.5, 9.8, 0.1, 0.0, 0.0};
  }
};

// Mock Motor Implementation
class MockMotor : public Motor {
public:
  void setPower(double power) override {
    std::cout << "Motor Power: " << power << std::endl;
  }
  void stop() override { std::cout << "Motor Stopped" << std::endl; }
};

int main() {
  MockIMU imu;
  MockMotor motor;
  PID pid(1.0, 0.1, 0.05);
  ComplementaryFilter filter(0.98);

  GimbalController gimbal(imu, motor, pid, filter);
  gimbal.setTargetAngle(0.0);

  std::cout << "Starting Gimbal Simulation..." << std::endl;

  double dt = 0.01; // 10ms loop
  for (int i = 0; i < 100; ++i) {
    gimbal.update(dt);
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }

  motor.stop();
  std::cout << "Simulation Finished." << std::endl;

  return 0;
}
