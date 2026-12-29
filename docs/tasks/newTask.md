# Task name
Connect simulation data UI to model
## Description
Connect the row-added, row-edited, row-removed, and clear-all API exposed by `SimulationDataPanel` to the simulation model API in `Simulation.h`. `SimulationDataPanel` shall hold a direct `Simulation` reference and connect its UI events to that model; it shall not depend on `SimulationWidget`. `SimulationWidget` shall observe model changes and maintain rendering state. `MainWindow.cpp` may inject the model reference during panel construction, but shall not own table-to-model connections or row mapping. Table changes shall update corresponding active simulation objects, mapping stable UI IDs to model objects and converting name, mass, position, and velocity fields appropriately. Add focused tests for synchronization.
