# Task name
Copy scenarios to build directory
## Description
Add the project `scenarios` folder, including its scenario files, to the build directory during the build process.

## Completed Work
Added CMake copy targets that copy the complete `scenarios` source directory into the binary directory on every build, with the application target depending on the copy target. Updated the README build instructions and verified a clean application build plus a subsequent rebuild; `build/cmake/scenarios/defaultScenario.json` matches the source. All CTest suites pass.
