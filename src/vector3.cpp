#include "vector3.hpp"
#include <cmath>

Vector3::Vector3(double x, double y, double z) : x(x), y(y), z(z) {};

Vector3 Vector3::operator+(const Vector3 &other) const {
  return Vector3(x + other.x, y + other.y, z + other.z);
}

void Vector3::operator+=(const Vector3 &other) {
  x += other.x;
  y += other.y;
  z += other.z;
}

Vector3 Vector3::operator-(const Vector3 &other) const {
  return Vector3(x - other.x, y - other.y, z - other.z);
}

void Vector3::operator-=(const Vector3 &other) {
  x -= other.x;
  y -= other.y;
  z -= other.z;
}
Vector3 Vector3::operator*(const Vector3 &other) const {
  return Vector3(x * other.x, y * other.y, z * other.z);
}

Vector3 Vector3::operator*(double scalar) const {
  return Vector3(x * scalar, y * scalar, z * scalar);
}

Vector3 Vector3::operator/(const Vector3 &other) const {
  return Vector3(x / other.x, y / other.y, z / other.z);
}
Vector3 Vector3::operator/(double scalar) const {
  return Vector3(x / scalar, y / scalar, z / scalar);
}

bool Vector3::operator==(const Vector3 &other) const {
  if (this->x == other.x && this->y == other.y && this->z == other.z)
    return true;
  else
    return false;
}

bool Vector3::operator!=(const Vector3 &other) const {
  if (this->x == other.x && this->y == other.y && this->z == other.z)
    return false;
  else
    return true;
}
double Vector3::mag() const { return std::sqrt(x * x + y * y + z * z); }

Vector3 Vector3::normalize() const {
  double mag = this->mag();

  // as to not get division by zero
  if (mag == 0.0)
    return Vector3();

  return *this / mag;
}
double Vector3::dot(const Vector3 &other) const {
  return this->x * other.x + this->y * other.y + this->z * other.z;
}
Vector3 Vector3::cross(const Vector3 &other) const {
  return Vector3(y * other.z - z * other.y, z * other.x - x * other.z,
                 x * other.y - y * other.x);
};
