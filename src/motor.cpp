#include "motor.hpp"
#include "pidc.hpp"
#include "vector3.hpp"
#include <cmath>
Motor::Motor(Vector3 position, Vector3 rotation_direction,
             double force_coefficent, double rpm_coefficent, double max_rpm)
    : position(position), thrust_direction(0, 1, 0),
      rotation_direction(rotation_direction),
      force_coefficent(force_coefficent), rpm_coefficent(rpm_coefficent),
      controller(40.0, 0.05, 20.0, max_rpm) {}
Vector3 Motor::get_force() {
  double force = force_coefficent * std::pow(controller.curr_value, 2.0);
  return thrust_direction * force;
}

Vector3 Motor::get_torque() {}
void Motor::update(double dt) {}
void Motor::set_rpm(double rpm) {}
