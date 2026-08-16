cmake_minimum_required(VERSION 4.0)
project(drone_sim)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(PYBIND11_FINDPYTHON ON)

find_package(pybind11 CONFIG REQUIRED)

pybind11_add_module(drone_sim
  src/bindings.cpp
  src/vector3.cpp
  src/rigidbody.cpp
  src/quaternion.cpp
)

target_include_directories(drone_sim
  PRIVATE
      ${PROJECT_SOURCE_DIR}/include/drone_sim
)
