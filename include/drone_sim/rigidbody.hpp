#include "vector3.hpp"

#ifndef _RIGID_BODY_H
#define _RIGID_BODY_H

class Rigid_body {
public:
  double mass;
  Vector3 pos, acc, speed, force, torque; // later add rotation with quaternions

  Rigid_body(Vector3 start_pos = Vector3(), double body_mass = 1.0);

  void apply_force(const Vector3 &force);
  void apply_torque(const Vector3 &torque);

  void step(double dt);
};

#endif // !_RIGID_BODY_H
