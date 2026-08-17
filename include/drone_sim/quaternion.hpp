#ifndef _QUATERNION_H
#define _QUATERNION_H

#include "vector3.hpp"
class Quaternion {
public:
  double w, x, y, z;

  Quaternion(double w, Vector3 axis);
  Quaternion(double w = 0, double x = 1.0, double y = 0, double z = 0);
  Quaternion conjugate();
  Quaternion operator*(const Quaternion &other);
  void normalize();
  Vector3 get_axis();
  double get_angle();
};

#endif // !_QUATERNION_H
