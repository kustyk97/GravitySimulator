# GravitySimulator

A C++ desktop application that visualizes point masses moving under Newtonian
gravity. The simulation starts paused when the window opens; press Space to
start or pause it. Press Escape to close the application. It uses
Qt 6 Widgets for graphics and CMake for the build.

The main menu provides a **Simulation data** control that opens an editable
panel to the right of the menu. The panel lists each mass point with its ID,
name, mass, position, and velocity. Its row delete control, **Add object**
button, and **Remove all objects** button update the active simulation
scenario immediately. Click **Simulation data** again to close the panel.
The main menu's **Load simulation** and **Save simulation** controls open the
system file dialog for JSON files. Loading replaces the active point set after
successful deserialization; saving writes the active point set.

## Requirements

- CMake 3.21 or newer
- A C++17 compiler
- Qt 6.2 or newer, including the Widgets module

On macOS with Homebrew:

```sh
brew install cmake qt
cmake -S . -B build/cmake -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build build/cmake --config Release
```

The build copies the project `scenarios` directory, including all scenario JSON
files, to `build/cmake/scenarios`.

Run the app with `build/cmake/GravitySimulator` (or
`build/cmake/Release/GravitySimulator.exe` on a multi-configuration Windows
generator). On Windows, install Qt 6 and pass its installation prefix as
`CMAKE_PREFIX_PATH` when configuring.

## Tests

```sh
ctest --test-dir build/cmake --output-on-failure
```

The simulation uses Newtonian pairwise gravity with a leapfrog integrator and a
fixed simulation step. At exact overlap, where the force direction is
undefined, that pair contributes no force; points are never merged or
collision-resolved.
