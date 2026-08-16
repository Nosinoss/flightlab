#include "pybind11/pybind11.h"

#include "quaternion.hpp"
#include "rigidbody.hpp"
#include "vector3.hpp"

namespace py = pybind11;

PYBIND11_MODULE(drone_sim, m) {
  m.doc() = "Drone sim C++ lib";

  py::class_<RigidBody>(m, "RigidBody")
      .def(py::init<Vector3, double>())
      .def_readwrite("position", &RigidBody::position)
      .def_readwrite("orientation", &RigidBody::orientation)
      .def("step", &RigidBody::step);

  py::class_<Quaternion>(m, "Quaternion")
      .def_readwrite("w", &Quaternion::w)
      .def_readwrite("x", &Quaternion::x)
      .def_readwrite("y", &Quaternion::y)
      .def_readwrite("z", &Quaternion::z);

  py::class_<Vector3>(m, "Vector3")
      .def(py::init<double, double, double>())
      .def_readwrite("x", &Vector3::x)
      .def_readwrite("y", &Vector3::y)
      .def_readwrite("z", &Vector3::z);
}
