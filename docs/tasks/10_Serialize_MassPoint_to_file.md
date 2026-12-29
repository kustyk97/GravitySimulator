# Task name
Serialize MassPoint to file
## Description
Add JSON file serialization for mass points, including name, mass, position, and velocity, using a separate serializer class rather than implementation inside `src/Simulation.cpp`.
## Completed Work
Added `SimulationSerializer` with JSON round trips for individual points and point collections, atomic JSON file saves, JSON file loading, validation of malformed data and invalid mass-point values, focused serializer tests, and CMake test integration. Serialization is kept outside `Simulation.cpp`.
