#ifndef FILTERS_HPP
#define FILTERS_HPP

#include <cmath>

class ComplementaryFilter {
public:
  ComplementaryFilter(double alpha = 0.98) : alpha(alpha), angle(0) {}

  double update(double accelAngle, double gyroRate, double dt) {
    // angle = alpha * (angle + gyroRate * dt) + (1 - alpha) * accelAngle
    angle = alpha * (angle + gyroRate * dt) + (1.0 - alpha) * accelAngle;
    return angle;
  }

  double getAngle() const { return angle; }

private:
  double alpha;
  double angle;
};

#endif // FILTERS_HPP
