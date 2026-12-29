# Task name
Remove default scenario from Simulation.h
## Description
Remove the default-scenario API from `src/Simulation.h` so it is no longer exposed as part of the `Simulation` model interface.
## Completed Work
Removed `Simulation::defaultScenario()` and its implementation, initialized the widget with an empty simulation, removed obsolete scenario tests and documentation, and verified both model and widget test suites.
