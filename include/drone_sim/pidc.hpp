#ifndef _PIDC_H
#define _PIDC_H

class Pidc {
public:
  double kp, ki, kd, max_out, curr_value, out_value, set_point,
      cumulative_error, previous_error;
  Pidc(double kp, double ki, double kd, double max_out);
  void change_setpoint(double set_point);
  void update_curr_value(double curr_value);
  void update(double dt);
};

#endif // !_PIDC_H
