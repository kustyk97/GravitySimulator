# Task name
Main menu UI
## Description
When app is launched, then main menu is show, simulation is stop, and start simlulation by key is blocked.
UI for main menu:
background is paused default simulation scenario.
On the left side there is a list of buttons:
- "start simulation" - start simulation,
- "simulation data" - will show buttons to customize simulation (not implemented now),
- "load simulation" - will load simulation data from file (not implemented now),
- "save simulation" - will save simulation data to file (not implemented now),
- "close app" - close app,

## Completed work

Added a left-side main menu over the paused default-simulation background. "Start simulation" starts and hides the menu, "Close app" closes the window, and the data, load, and save controls remain visible and inert. Space is blocked while the menu is visible and retains pause/resume behavior after the menu closes. Added focused Qt widget tests.