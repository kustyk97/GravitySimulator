# Task name
custom simulation
## Description
When user click button "simulation data", then new UI must show on right side of menu. When user click second time on this button, then additional UI disapear. Additional UI have to display information about objects in simulation. Each row is for one object. Row should contain ID number on the left side, next series of inputs text for name, mass, position, velocity. At the end of the row need to be "X" button that delete row. At the top of this list, have to be header with names of each column. Use Grid or QPanel or QPage for this. 
Below list of objest should be two buttons - one for add new element, second to remove all objects. 
Data from this UI will be used in simulation. So since this moment, simulation scenario can be modify. 

## Completed work

Added a dedicated `SimulationDataPanel` toggled from the main menu, with a compact left-padded table, editable Name and Mass cells, vector inputs for Position and Velocity, row addition/removal/clear controls, and stable internal row IDs. Extracted the reusable `VectorInputWidget` with numeric X/Y fields and fixed punctuation. Added Qt signals for row lifecycle and edits without connecting them to simulation state. Updated requirements, CMake registration, and widget tests. The application and test targets built, and CTest passed 2/2 suites.
