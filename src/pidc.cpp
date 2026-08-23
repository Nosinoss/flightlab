#include "pidc.hpp"
#include <algorithm>

Pidc::Pidc(double kp, double ki, double kd, double max_out) {
  this->kp = kp;
  this->ki = ki;
  this->kd = kd;
  this->max_out = max_out;
  this->curr_value = 0;
  this->out_value = 0;
  this->set_point = 0;
  this->cumulative_error = 0;
  this->previous_error = 0;
}

void Pidc::change_setpoint(double set_point) { this->set_point = set_point; }
void Pidc::update_curr_value(double curr_value) {
  this->curr_value = curr_value;
}

void Pidc::update(double dt) {
  double error = set_point - curr_value;

  double proportional = kp * error;
  double integral = ki * cumulative_error;
  double derivative = kd * (error - previous_error) / dt;

  double unclamped_out = out_value = proportional + integral + derivative;

  // Allow integration only under omptimal conditions, form of anti windup
  if ((unclamped_out < max_out || error < 0.0) &&
      (unclamped_out > 0.0 || error > 0.0))
    cumulative_error += error * dt;

  previous_error = error;

  this->out_value = std::clamp(unclamped_out, 0.0, max_out);
}
