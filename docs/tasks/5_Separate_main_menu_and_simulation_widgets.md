# Task name
Separate main menu and simulation widgets

## Description
Create a custom MainWindow class that contains the main menu and SimulationWidget, moving menu responsibilities out of SimulationWidget while preserving existing behavior.

## Completed work

Added `MainWindow` to own the main menu and simulation widget. Moved menu construction and start/close actions into the window, kept simulation rendering and timer controls in `SimulationWidget`, and updated CMake and focused widget tests. Build/test validation was not run because permission was denied.
