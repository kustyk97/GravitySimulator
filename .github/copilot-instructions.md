# Copilot Instructions

## Project Overview

GravitySimulator is a C++17 desktop application that visualizes point masses moving under Newtonian gravity in a Qt 6 Widgets window. The simulation launches paused and starts advancing when Space is pressed, using a leapfrog integrator with a fixed positive time step. Coincident points contribute no force and are not merged or collision-resolved.

Requirements: CMake 3.21+, a C++17 compiler, and Qt 6.2+ Widgets. The project targets macOS and Windows.

## Repository Layout

- `CMakeLists.txt` defines the `gravity_simulation` library, the `GravitySimulator` executable, and CTest model tests.
- `src/` contains the simulation model (`Simulation.cpp/.h`), Qt widget (`SimulationWidget.cpp/.h`), and application entry point (`main.cpp`).
- `tests/SimulationTests.cpp` verifies Newtonian force scaling, motion, coincident-point behavior, and the default scenario.
- `docs/REQUIREMENTS.md` defines the project requirements.
- `docs/tasks/` contains `newTask.md` for the active task and archived completed tasks as `<task_number>_<task_name>.mp`.
- `README.md` contains the user-facing requirements and run instructions.
- `build/` is generated build output and is ignored by Git via `.gitignore`.

## Build and Run

Configure and build with CMake:

```sh
cmake -S . -B build/cmake
cmake --build build/cmake --config Release
```

If CMake cannot find Qt, pass the Qt installation prefix through `CMAKE_PREFIX_PATH`. On macOS with Homebrew:

```sh
brew install cmake qt
cmake -S . -B build/cmake -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build build/cmake --config Release
```

Run `build/cmake/GravitySimulator` on macOS/Linux. For a multi-configuration generator on Windows, use `build/cmake/Release/GravitySimulator.exe`.

## Tests

CTest is enabled by `include(CTest)` and registers `GravitySimulatorModelTests`:

```sh
ctest --test-dir build/cmake --output-on-failure
```

## Conventions

- Preserve C++17 and the existing separation between the simulation model and Qt UI.
- Keep changes traceable to `docs/REQUIREMENTS.md` when behavior or requirements change.
- CMake currently adds `-Wall -Wextra -Wpedantic` or MSVC `/W4 /permissive-` warning flags. No separate lint or formatting configuration and no CI workflow are present; do not claim or invent them.
- If you are unsure about a requirement or implementation decision, ask the user for clarification before proceeding.
- If work needs to proceed in a way that is not defined in this file, stop and ask the user whether to add that way to this file before proceeding.
- If implementation is required, run the subagent defined in `.github/agents/implementation.agent.md`.
- If code review is required, run the subagent defined in `.github/agents/code-review.agent.md`.

## C++ Constants and Palette Values

- Avoid unexplained magic numbers in C++ source and test code. Define named `constexpr` or `const` policy values near the top of the relevant C++ source file.
- Name scenario, physics, rendering, timing, sizing, layout, and style values when they communicate policy or intent. Name these values using `UPPER_SNAKE_CASE` (for example, `SIMULATION_TIME_STEP`).
- Keep default-scenario parameters as local `constexpr` values inside the scenario factory; do not give scenario-specific values static storage duration.
- Keep standard structural literals such as `0` and `1` loop bounds when their meaning is intrinsic; do not name ordinary arithmetic zero or make straightforward code unreadable.
- Define every color used by a C++ source file as a named `const QColor` palette value near the top of that source file, using `UPPER_SNAKE_CASE`. Reuse palette values rather than repeating RGB or RGBA literals.
- If a color is used in a stylesheet, keep its named `QColor` value in the same source-file palette and construct the stylesheet from that palette value; do not duplicate color literals in stylesheet strings.
- For intentionally randomized per-object colors, name the hue/saturation/value policy constants near the top of the source file and generate/store each object's color once; do not randomize colors during painting.

## Task Intake

All future tasks come from `/Users/macbook/Desktop/Projects/GravitySimulator/docs/tasks/newTask.md`. This file contains exactly one task name and one task description.

- Before starting a task, read `docs/tasks/newTask.md` first.
- Add the task name and task description to `docs/REQUIREMENTS.md` before launching any subagents.
- Do not begin code-reading, implementation, or review work until the task has been recorded in `docs/REQUIREMENTS.md`.
- When a task is completed, rename `docs/tasks/newTask.md` to `<task_number>_<task_name>.md` and add a short description of the completed work to the renamed file.
- After archiving the completed task, copy `docs/tasks/exampleTask.md` and rename the copy to `docs/tasks/newTask.md`.

<!-- ## Agent Orchestration

For implementation requests that involve code or repository changes, act as an orchestrator and do not create or edit the code directly. Launch subagents in this sequence:

1. Launch a requirements subagent. It must first read `docs/tasks/newTask.md`, add the task name and task description to `docs/REQUIREMENTS.md`, and then identify what needs to be added or changed.
2. Launch a code-reading subagent to inspect the repository and determine the implementation requirements based on the existing code.
3. Launch an implementation subagent to implement the required changes.
4. Launch a review subagent to review the previous implementation and identify what can be improved.

The review subagent's code-review scope is limited to `.cpp` and `.h` files. It must not review requirements documents. -->
