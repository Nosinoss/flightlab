#include "quaternion.hpp"
#include "vector3.hpp"

#ifndef _RIGID_BODY_H
#define _RIGID_BODY_H

class RigidBody {
public:
  double mass;
  Quaternion orientation;

  Vector3 position, acceleration, angular_acceleration, velocity,
      angular_velocity, force, torque, inertia,
      inverse_inertia; // later add rotation with quaternions

  RigidBody(Vector3 start_pos = Vector3(), double body_mass = 1.0);

  void update_orientation(double dt);
  void apply_force_at_point(const Vector3 &acting_force, const Vector3 &point);
  void apply_force_at_body_offset(const Vector3 &acting_force,
                                  const Vector3 &point);
  bool check_ground_collision();
  void resolve_ground_collision();
  void apply_gravity();
  void apply_force(const Vector3 &force);
  void apply_torque(const Vector3 &torque);

  Vector3 local_to_world(const Vector3 &local);
  Vector3 get_axis_x();
  Vector3 get_axis_y();
  Vector3 get_axis_z();
  void step(double dt);
};

#endif // !_RIGID_BODY_H
