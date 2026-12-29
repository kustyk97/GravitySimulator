# GravitySimulator Requirements

## Current Task

**Connect simulation data UI to model:** Connect the row-added, row-edited, row-removed, and clear-all API exposed by `SimulationDataPanel` to the simulation model API in `Simulation.h`. `SimulationDataPanel` shall hold a direct `Simulation` reference and connect its UI events to that model; it shall not depend on `SimulationWidget`. `SimulationWidget` shall observe model changes and maintain rendering state. `MainWindow.cpp` may inject the model reference during panel construction, but shall not own table-to-model connections or row mapping. Table changes shall update corresponding active simulation objects, mapping stable UI IDs to model objects and converting name, mass, position, and velocity fields appropriately. Add focused tests for synchronization.

## Purpose and Scope

GravitySimulator is a windowed desktop application that visualizes mass points moving in a two-dimensional view under gravitational interaction. The application launches with a main menu and a paused default simulation in the background. The menu starts the simulation through the "Start simulation" control.

## Functional Requirements

### Simulation View and Model

- **FR-001 — Windowed application:** The application shall present the gravity simulation in a graphical desktop window.
- **FR-002 — Two-dimensional view:** The application shall display the simulation as a two-dimensional view containing the simulated mass points.
- **FR-003 — Mass-point representation:** Each simulated point shall represent a point mass.
- **FR-004 — Newtonian gravity:** The simulation shall calculate gravitational interaction between each pair of distinct mass points using Newtonian inverse-square gravity. The force shall act along the line between the points, be proportional to the product of their masses, and be inversely proportional to the square of their separation.
- **FR-005 — Motion:** The application shall update and display mass-point positions over time according to the gravitational interactions in the simulation.
- **FR-006 — No collisions:** Mass points shall not collide with one another.

### Scenarios and Controls

- **FR-007 — Predefined scenario:** The application shall allow a predefined scenario of mass points to be loaded for simulation.
- **FR-011 — Start paused:** The application shall launch with the main menu visible and the simulation paused. It shall not advance until the user activates "Start simulation".
- **FR-012 — Close with Escape:** The application shall close when the user presses the Escape key.
- **FR-013 — Toggle simulation with Space:** After the main menu is hidden, the application shall toggle between paused and running states when the user presses the Space key.
- **FR-014 — Main menu on launch:** The application shall show a main menu when launched, with the default simulation paused as its background.
- **FR-015 — Menu start control:** The main menu shall provide a "Start simulation" control that starts and closes or hides the menu.
- **FR-016 — Menu controls:** The main menu shall provide "Simulation data", "Load simulation", and "Save simulation" controls, which may be present without implementing their actions.
- **FR-017 — Menu close control:** The main menu shall provide a "Close app" control that closes the application.
- **FR-018 — Block menu keyboard start:** When the main menu is visible, the Space key shall not start or toggle the simulation.
- **FR-019 — Mass-point appearance:** Each simulated point shall have a randomly assigned color that remains stable while displayed, and its circle size shall depend on its mass.
- **FR-020 — Custom simulation data panel:** The "Simulation data" menu control shall toggle a right-side panel containing Name, Mass, Position (x,y), Velocity (x,y), and unnamed delete-action columns, plus "add new" and "clear all" controls. Name and Mass shall use editable `QLineEdit` cells, with Mass initialized to a reasonable value such as "1". Each row shall have a stable internal ID that is not displayed as a table column. Position and Velocity shall each use a vector-input widget containing numeric X and Y `QLineEdit` components, displayed with fixed punctuation as `(<x>, <y>)` and formatted to that string through the widget API. Component fields shall have no arbitrary coordinate bounds or decimal precision limit and shall allow normal numeric editing, including intermediate values. The table shall be compact, fixed-width, left-aligned with visible left padding, and vertically scrollable for many rows. Row additions, valid edits, individual removals, and clearing shall update the corresponding panel-managed points in the `Simulation` model. Invalid or incomplete field contents shall leave the model's previous point unchanged. The `SimulationDataPanel` shall own UI-to-model synchronization and hold a `Simulation` reference; `SimulationWidget` shall observe model changes and maintain rendering state without the panel depending on `SimulationWidget`. Clearing panel rows shall preserve points not managed by the panel.

## Non-Functional Requirements

- **NFR-001 — Desktop operating systems:** The application shall support macOS and Windows.
- **NFR-002 — Qt string types:** Object names used by the application and UI shall use `QString` rather than `std::string`.

## Open Questions

- What UI elements or user controls, if any, should be provided beyond the simulation view?
- What predefined scenario or scenarios should be included, and how should users select or load them?
- What masses and initial positions and velocities should the predefined scenario use?
- What numerical integration method and simulation time-step behavior are required?
- When mass points occupy the same position or approach arbitrarily closely, what behavior is expected? The no-collisions requirement does not specify how to handle the resulting singularity in the inverse-square model.