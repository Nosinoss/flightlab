#ifndef _VECTOR3_H
#define _VECTOR3_H

class Vector3 {
public:
  double x, y, z;

  Vector3(double x = 0, double y = 0, double z = 0);

  Vector3 operator+(const Vector3 &other) const;
  void operator+=(const Vector3 &other);

  Vector3 operator-(const Vector3 &other) const;
  void operator-=(const Vector3 &other);
  Vector3 operator*(const Vector3 &other) const;
  Vector3 operator*(double scalar) const;
  Vector3 operator/(const Vector3 &other) const;
  Vector3 operator/(double scalar) const;

  bool operator==(const Vector3 &other) const;
  bool operator!=(const Vector3 &other) const;

  double mag() const;
  Vector3 normalize() const;

  double dot(const Vector3 &other) const;
  Vector3 cross(const Vector3 &other) const;
};
#endif
