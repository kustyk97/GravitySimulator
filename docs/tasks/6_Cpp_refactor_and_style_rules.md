# Task name
C++ refactor and style rules

## Description
Review and refactor the C++ code. Replace magic numbers with named constants, define colors as const values at the top of their files, and add these rules in a new section of .github/copilot-instructions.md.

## Completed work

Added the C++ constants and palette guidance, including `UPPER_SNAKE_CASE` naming and a rule to keep scenario parameters as local `constexpr` values without static storage duration. Refactored UI layout, timing, rendering, and style values into named constants, defined colors in source-file palettes, and built the menu stylesheet from those colors. Added a positive minimum rendering radius for valid masses. Build and tests were not run because permission was denied.
