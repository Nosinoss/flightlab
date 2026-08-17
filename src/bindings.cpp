#include "pybind11/pybind11.h"

#include "quaternion.hpp"
#include "rigidbody.hpp"
#include "vector3.hpp"

namespace py = pybind11;

PYBIND11_MODULE(drone_sim, m) {
  m.doc() = "Drone sim C++ lib";

  py::class_<RigidBody>(m, "RigidBody")
      .def(py::init<Vector3, double>())
      .def("get_pos",
           [](RigidBody &body) {
             Vector3 pos = body.position;
             return py::make_tuple(pos.x, pos.y, pos.z);
           })
      .def_readwrite("orientation", &RigidBody::orientation)
      .def("get_axis_x",
           [](RigidBody &body) {
             Vector3 v = body.get_axis_x();
             return py::make_tuple(v.x, v.y, v.z);
           })
      .def("get_axis_y",
           [](RigidBody &body) {
             Vector3 v = body.get_axis_y();
             return py::make_tuple(v.x, v.y, v.z);
           })
      .def("get_axis_z",
           [](RigidBody &body) {
             Vector3 v = body.get_axis_z();
             return py::make_tuple(v.x, v.y, v.z);
           })
      .def("step", &RigidBody::step);

  py::class_<Quaternion>(m, "Quaternion")
      .def_readwrite("w", &Quaternion::w)
      .def_readwrite("x", &Quaternion::x)
      .def_readwrite("y", &Quaternion::y)
      .def_readwrite("z", &Quaternion::z)
      .def("get_axis",
           [](Quaternion &q) {
             Vector3 axis = q.get_axis();
             return py::make_tuple(axis.x, axis.y, axis.z);
           })
      .def("get_angle", &Quaternion::get_angle);

  py::class_<Vector3>(m, "Vector3")
      .def(py::init<double, double, double>())
      .def_readwrite("x", &Vector3::x)
      .def_readwrite("y", &Vector3::y)
      .def_readwrite("z", &Vector3::z);
}
