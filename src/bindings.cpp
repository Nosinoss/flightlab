#include "pybind11/pybind11.h"

#include "../include/drone_sim/rigidbody.hpp"
#include "../include/drone_sim/vector3.hpp"

namespace py = pybind11;

PYBIND11_MODULE(drone_sim, m) {
  m.doc() = "Drone sim C++ lib";

  py::class_<Rigid_body>(m, "RigidBody")
      .def(py::init<Vector3, double>())
      .def_readwrite("pos", &Rigid_body::pos)
      .def("step", &Rigid_body::step);

  py::class_<Vector3>(m, "Vector3")
      .def(py::init<double, double, double>())
      .def_readwrite("x", &Vector3::x)
      .def_readwrite("y", &Vector3::y)
      .def_readwrite("z", &Vector3::z);
}
