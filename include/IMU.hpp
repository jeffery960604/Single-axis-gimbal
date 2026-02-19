#ifndef IMU_HPP
#define IMU_HPP

struct IMUData {
    double accelX, accelY, accelZ;
    double gyroX, gyroY, gyroZ;
};

class IMU {
public:
    virtual ~IMU() = default;
    virtual bool begin() = 0;
    virtual IMUData read() = 0;
};

#endif // IMU_HPP
