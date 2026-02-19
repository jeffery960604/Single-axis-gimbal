#ifndef MOTOR_HPP
#define MOTOR_HPP

class Motor {
public:
  virtual ~Motor() = default;
  virtual void
  setPower(double power) = 0; // -1.0 to 1.0 or specific angle/speed
  virtual void stop() = 0;
};

#endif // MOTOR_HPP
