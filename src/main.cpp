#include <cassert>
#include <cmath>

#include "vector3.hpp"

bool nearly_equal(double a, double b, double epsilon = 1e-9) {
  return std::abs(a - b) < epsilon;
}

int main() {

  // =========================================
  // Test data
  // =========================================

  Vector3 a{1.0, 2.0, 3.0};
  Vector3 b{4.0, 5.0, 6.0};

  // =========================================
  // operator+
  // =========================================

  Vector3 add = a + b;

  assert(add.x == 5.0);
  assert(add.y == 7.0);
  assert(add.z == 9.0);

  // =========================================
  // operator+=
  // =========================================

  Vector3 add_assign = a;

  add_assign += b;

  assert(add_assign.x == 5.0);
  assert(add_assign.y == 7.0);
  assert(add_assign.z == 9.0);

  // =========================================
  // operator-
  // =========================================

  Vector3 sub = a - b;

  assert(sub.x == -3.0);
  assert(sub.y == -3.0);
  assert(sub.z == -3.0);

  // =========================================
  // operator-=
  // =========================================

  Vector3 sub_assign = a;

  sub_assign -= b;

  assert(sub_assign.x == -3.0);
  assert(sub_assign.y == -3.0);
  assert(sub_assign.z == -3.0);

  // =========================================
  // operator*
  // =========================================

  Vector3 multiply = a * 2.0;

  assert(multiply.x == 2.0);
  assert(multiply.y == 4.0);
  assert(multiply.z == 6.0);

  // =========================================
  // operator/
  // =========================================

  Vector3 divide = a / 2.0;

  assert(divide.x == 0.5);
  assert(divide.y == 1.0);
  assert(divide.z == 1.5);

  // =========================================
  // operator==
  // =========================================

  Vector3 same_a{1.0, 2.0, 3.0};

  assert(a == same_a);

  // =========================================
  // operator!=
  // =========================================

  assert(a != b);

  // =========================================
  // mag()
  //
  // sqrt(3^2 + 4^2) = 5
  // =========================================

  Vector3 magnitude_test{3.0, 4.0, 0.0};

  assert(nearly_equal(magnitude_test.mag(), 5.0));

  // =========================================
  // normalize()
  //
  // (3,4,0) -> (0.6,0.8,0)
  // =========================================

  Vector3 normalized = magnitude_test.normalize();

  assert(nearly_equal(normalized.x, 0.6));
  assert(nearly_equal(normalized.y, 0.8));
  assert(nearly_equal(normalized.z, 0.0));

  // A normalized vector should have magnitude 1
  assert(nearly_equal(normalized.mag(), 1.0));

  // =========================================
  // normalize() should not modify original
  // =========================================

  assert(magnitude_test.x == 3.0);
  assert(magnitude_test.y == 4.0);
  assert(magnitude_test.z == 0.0);

  // =========================================
  // dot()
  //
  // (1,2,3) . (4,5,6)
  //
  // = 1*4 + 2*5 + 3*6
  // = 32
  // =========================================

  double dot_product = a.dot(b);

  assert(nearly_equal(dot_product, 32.0));

  // =========================================
  // dot() perpendicular vectors
  // =========================================

  Vector3 x_axis{1.0, 0.0, 0.0};
  Vector3 y_axis{0.0, 1.0, 0.0};
  Vector3 z_axis{0.0, 0.0, 1.0};

  assert(nearly_equal(x_axis.dot(y_axis), 0.0));
  assert(nearly_equal(y_axis.dot(z_axis), 0.0));
  assert(nearly_equal(z_axis.dot(x_axis), 0.0));

  // =========================================
  // dot() with itself
  //
  // a . a = |a|^2
  // =========================================

  assert(nearly_equal(a.dot(a), a.mag() * a.mag()));

  // =========================================
  // cross()
  //
  // (1,2,3) x (4,5,6)
  //
  // = (-3,-6,-3)
  // =========================================

  Vector3 cross_product = a.cross(b);

  assert(cross_product.x == -3.0);
  assert(cross_product.y == 6.0);
  assert(cross_product.z == -3.0);

  // =========================================
  // cross() basis vectors
  //
  // X x Y = Z
  // Y x Z = X
  // Z x X = Y
  // =========================================

  assert(x_axis.cross(y_axis) == z_axis);
  assert(y_axis.cross(z_axis) == x_axis);
  assert(z_axis.cross(x_axis) == y_axis);

  // =========================================
  // Cross product anti-commutativity
  //
  // a x b = -(b x a)
  // =========================================

  Vector3 ab = a.cross(b);
  Vector3 ba = b.cross(a);

  assert(ab.x == -ba.x);
  assert(ab.y == -ba.y);
  assert(ab.z == -ba.z);

  // =========================================
  // Cross product perpendicularity
  //
  // (a x b) . a = 0
  // (a x b) . b = 0
  // =========================================

  assert(nearly_equal(ab.dot(a), 0.0));
  assert(nearly_equal(ab.dot(b), 0.0));

  // =========================================
  // Cross product of a vector with itself
  //
  // a x a = 0
  // =========================================

  Vector3 self_cross = a.cross(a);

  assert(nearly_equal(self_cross.x, 0.0));
  assert(nearly_equal(self_cross.y, 0.0));
  assert(nearly_equal(self_cross.z, 0.0));

  // =========================================
  // Zero vector magnitude
  // =========================================

  Vector3 zero{0.0, 0.0, 0.0};

  assert(nearly_equal(zero.mag(), 0.0));

  // =========================================
  // If we reach here, everything passed
  // =========================================

  return 0;
}
