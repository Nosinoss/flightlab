#include "quaternion.hpp"
#include "vector3.hpp"
#include <cmath>

Quaternion::Quaternion(double w, double x, double y, double z)
    : w(w), x(x), y(y), z(z) {}

Quaternion::Quaternion(double angle, Vector3 axis) {
  double half_angle = angle * 0.5;
  double s = std::sin(half_angle);

  w = std::cos(half_angle);
  x = axis.x * s;
  y = axis.y * s;
  z = axis.z * s;
}
// Use this to normalize the quaternion if you have accumulated to much floating
// point precision loss.
void Quaternion::normalize() {
  double magnitude = std::sqrt(pow(w, 2) + pow(x, 2) + pow(y, 2) + pow(z, 2));

  w /= magnitude;
  x /= magnitude;
  y /= magnitude;
  z /= magnitude;
}

Quaternion Quaternion::operator*(const Quaternion &other) {
  /* How it should be
  (Q1 * Q2).w = (w1w2 - x1x2 - y1y2 - z1z2)
  (Q1 * Q2).x = (w1x2 + x1w2 + y1z2 - z1y2)
  (Q1 * Q2).y = (w1y2 - x1z2 + y1w2 + z1x2)
  (Q1 * Q2).z = (w1z2 + x1y2 - y1x2 + z1w2
   */

  double new_w = (w * other.w) - (x * other.x) - (y * other.y) - (z * other.z);
  double new_x = (w * other.x) + (x * other.w) + (y * other.z) - (z * other.y);
  double new_y = (w * other.y) - (x * other.z) + (y * other.w) + (z * other.x);
  double new_z = (w * other.z) + (x * other.y) - (y * other.x) + (z * other.w);

  return Quaternion(new_w, new_x, new_y, new_z);
}
