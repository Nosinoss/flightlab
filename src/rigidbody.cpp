#include "rigidbody.hpp"
#include "vector3.hpp"

Rigid_body::Rigid_body(Vector3 start_pos, double body_mass) {
  mass = body_mass;
  pos = start_pos;
  acc = Vector3();
  speed = Vector3();
  force = Vector3();
  torque = Vector3();
}

void Rigid_body::apply_force(const Vector3 &acting_force) {
  this->force += acting_force;
}

void Rigid_body::apply_torque(const Vector3 &acting_torque) {
  this->torque += acting_torque;
}

void Rigid_body::step(double dt) {
  this->acc += this->force * this->mass - Vector3(0, 9.81, 0);
  this->speed += this->acc * dt;

  if (this->pos.y <= 0) {
    this->speed =
  }

  this->pos += this->speed * dt;
}
