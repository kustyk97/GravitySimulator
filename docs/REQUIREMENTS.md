# GravitySimulator Requirements

## Purpose and Scope

GravitySimulator is a windowed desktop application that visualizes mass points moving in a two-dimensional view under gravitational interaction. The simulation starts automatically when the application launches. No other UI elements or controls are currently defined.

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
- **FR-011 — Automatic start:** The application shall begin advancing the simulation automatically when it starts.

## Non-Functional Requirements

- **NFR-001 — Desktop operating systems:** The application shall support macOS and Windows.

## Open Questions

- What UI elements or user controls, if any, should be provided beyond the simulation view?
- What predefined scenario or scenarios should be included, and how should users select or load them?
- What masses and initial positions and velocities should the predefined scenario use?
- What numerical integration method and simulation time-step behavior are required?
- When mass points occupy the same position or approach arbitrarily closely, what behavior is expected? The no-collisions requirement does not specify how to handle the resulting singularity in the inverse-square model.