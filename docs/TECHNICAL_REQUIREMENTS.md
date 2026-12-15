# GravitySimulator Technical Requirements

## Platform and Application

- **TR-001 — Supported platforms:** The application shall be buildable and runnable on macOS and Windows. Verification shall confirm that it launches on both platforms and opens its simulation window.  
  **Traceability:** NFR-001, FR-001
- **TR-002 — Implementation language:** The application shall be implemented in C++.  
  **Source:** Project constraint stated in `README.md`.

## Simulation and Rendering

- **TR-003 — Two-dimensional point state:** The simulation shall represent each mass point with a mass value and a position in the two-dimensional simulation space.  
  **Traceability:** FR-002, FR-003
- **TR-004 — Gravitational interaction:** For each pair of distinct mass points at nonzero separation, the simulation shall calculate an attractive force along the line joining them. With other values held constant, the force magnitude shall scale with the product of the masses and inversely with the square of the separation.  
  **Acceptance criteria:** Doubling one point's mass while holding other inputs constant doubles the pair's force magnitude; doubling their separation reduces the magnitude to one quarter.  
  **Traceability:** FR-004
- **TR-005 — Motion update:** As simulation time advances, the simulation shall update point positions based on their gravitational interactions and the simulated motion state. The rendered positions shall reflect those updated positions.  
  **Traceability:** FR-005
- **TR-006 — No collision response:** The simulation shall not apply collision detection or collision response between mass points.  
  **Traceability:** FR-006
- **TR-007 — Windowed simulation display:** The application shall display the two-dimensional mass-point positions in a graphical desktop window.  
  **Traceability:** FR-001, FR-002, FR-003

## Scenario Initialization

- **TR-008 — Startup scenario and execution:** On application startup, the simulation shall initialize from a predefined scenario and begin advancing simulation time automatically.  
  **Traceability:** FR-007, FR-011

## Open Questions

- Which predefined scenario or scenarios are required, and how should users select or load them?
- What masses, initial positions, and initial velocities should each scenario contain?
- Which numerical integration method and simulation time-step behavior are required?
- What behavior is expected when points occupy the same position or approach arbitrarily closely, where the inverse-square model is singular or becomes unbounded?
- Which additional UI elements or controls, if any, are required beyond the simulation view?
- Which UI framework and rendering technology, if any, should be used?
- Which build system and packaging approach should be used to support macOS and Windows?
- Which versions of macOS and Windows must be supported?
