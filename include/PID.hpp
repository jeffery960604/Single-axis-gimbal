#ifndef PID_HPP
#define PID_HPP

class PID {
public:
    PID(double kp, double ki, double kd)
        : kp(kp), ki(ki), kd(kd), prev_error(0), integral(0) {}

    double calculate(double setpoint, double actual, double dt) {
        double error = setpoint - actual;
        integral += error * dt;
        double derivative = (error - prev_error) / dt;
        
        double output = (kp * error) + (ki * integral) + (kd * derivative);
        prev_error = error;
        
        return output;
    }

    void reset() {
        prev_error = 0;
        integral = 0;
    }

private:
    double kp, ki, kd;
    double prev_error;
    double integral;
};

#endif // PID_HPP