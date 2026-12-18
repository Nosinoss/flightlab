A small drone physics simulator written in C++ with Python bindings.

This is a learning project and **not finished**. I started it to learn how
drone physics simulation works, how to call C++ code from Python, and
eventually how to plug a machine-learning controller into the drone.

## What works so far

- basic drone and physics dynamics in C++
- stepping the simulation from Python

## What's planned

- finished motor model
- trying an ML-based stability controller
- trying a ML-based stability controller in simulated weather such as winds etc.

## Build and run

```bash
cmake --build build
python python/main.py

```

## Notes

Things are rough. I'm using this to learn, so some parts are simplified or probably wrong.
