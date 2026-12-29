# Task name
Connect load and save buttons to serializer
## Description
Connect the Load simulation and Save simulation buttons to `SimulationSerializer`. Let the user choose the serialization path with the operating system's standard file dialog.

## Completed Work
Connected the Load and Save menu controls to Qt system file dialogs and `SimulationSerializer`, with cancellation as a no-op and Qt warnings plus logging for failures. Successful loads replace the active `Simulation` points through the existing observer path and synchronize the simulation data panel. Added focused widget save/load integration coverage and updated the README and requirements.
