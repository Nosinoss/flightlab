#include "pidc.hpp"
#include "vector3.hpp"
class Motor {
public:
  Vector3 position, thrust_direction, rotation_direction;
  double force_coefficent, rpm_coefficent;
  Pidc controller;

  Motor(Vector3 position, Vector3 rotation_direction, double force_coefficent,
        double rpm_coefficent, double max_rpm);
  Vector3 get_force();
  Vector3 get_torque();
  void update(double dt);
  void set_rpm(double rpm);
};
