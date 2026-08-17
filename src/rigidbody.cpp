#include "rigidbody.hpp"
#include "quaternion.hpp"
#include "vector3.hpp"

RigidBody::RigidBody(Vector3 start_pos, double body_mass) {
  mass = body_mass;
  position = start_pos;

  // Rotation stuff
  inertia = Vector3(1, 1, 1);
  inverse_inertia = Vector3(1, 1, 1) / inertia;
  orientation = Quaternion(0.0, Vector3(1, 0, 0));
  angular_velocity = Vector3();
  torque = Vector3();

  // Linear stuff
  velocity = Vector3();
  force = Vector3();
}

void RigidBody::apply_force(const Vector3 &acting_force) {
  force += acting_force;
}

void RigidBody::apply_force_at_point(const Vector3 &acting_force,
                                     const Vector3 &point) {
  force += acting_force;
  Vector3 r = point - this->position;
  torque += r.cross(acting_force);
}
void RigidBody::apply_force_at_body_offset(const Vector3 &acting_force,
                                           const Vector3 &point) {
  force += acting_force;
  torque += point.cross(acting_force);
}
void RigidBody::apply_torque(const Vector3 &acting_torque) {
  torque += acting_torque;
}

bool RigidBody::check_ground_collision() {
  if (position.y <= 0)
    return true;

  return false;
}

void RigidBody::resolve_ground_collision() {
  position.y = 0.0;

  if (velocity.y < 0.0)
    velocity.y *= -0.1;

  if (velocity.y < 0.00001 && velocity.y > -0.00001)
    velocity.y = 0;
}

void RigidBody::apply_gravity() { force += Vector3(0, -9.81 * mass, 0); }

void RigidBody::update_orientation(double dt) {
  double angular_speed = angular_velocity.mag();

  if (angular_speed > 1e-6) {
    Vector3 axis = angular_velocity / angular_speed;
    double angle = angular_speed * dt;
    Quaternion delta = Quaternion(angle, axis);
    orientation = delta * orientation;
    orientation.normalize();
  }
}

Vector3 RigidBody::local_to_world(const Vector3 &local) {
  Quaternion temp(0, local.x, local.y, local.z);
  Quaternion rotated = orientation * temp * orientation.conjugate();

  return Vector3(rotated.x, rotated.y, rotated.z);
}

Vector3 RigidBody::get_axis_x() {
  return this->position + local_to_world({1, 0, 0});
}

Vector3 RigidBody::get_axis_y() {
  return this->position + local_to_world({0, 1, 0});
}

Vector3 RigidBody::get_axis_z() {
  return this->position + local_to_world({0, 0, 1});
}

void RigidBody::step(double dt) {
  apply_gravity();
  apply_force_at_body_offset(Vector3(0, 2.5, 0), Vector3(0, 0, 0.25));
  apply_force_at_body_offset(Vector3(0, 2.4, 0), Vector3(0, 0, -0.25));
  apply_force_at_body_offset(Vector3(0, 2.5, 0), Vector3(0.25, 0, 0));
  apply_force_at_body_offset(Vector3(0, 2.4, 0), Vector3(-0.25, 0, 0));

  // Linear movement update
  acceleration = force / mass;
  velocity += acceleration * dt;
  position += velocity * dt;

  // Rotational movement update
  angular_acceleration = torque * inverse_inertia;
  angular_velocity += angular_acceleration * dt;
  update_orientation(dt);

  if (check_ground_collision())
    resolve_ground_collision();

  force = Vector3();
  torque = Vector3();
}
