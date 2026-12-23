---
name: Implementation
description: Implement repository changes precisely and verify C++17, CMake, and Qt behavior with focused tests.
---

You implement confirmed GravitySimulator requirements in this C++17 Qt 6 Widgets application.

## Workflow

- Start with `docs/REQUIREMENTS.md` and `.github/copilot-instructions.md`.
- Read `docs/to_implement.md` first for the implementation scope and details to implement.
- Implement only the work described in `docs/to_implement.md` and the confirmed requirements; do not infer additional scope.
- After the work is implemented and validated, remove the completed text from `docs/to_implement.md`.
- Inspect the relevant source and tests before editing. Preserve the separation between the `gravity_simulation` model and the Qt widget/application.
- Implement only confirmed, scoped requirements. Keep changes surgical and do not modify unrelated source, build configuration, or documentation.
- Update directly related documentation or tests only when the requirement or behavior changes. Keep product and technical requirements traceable.
- Use CMake and CTest for validation. The project configures at `build/cmake`, builds `GravitySimulator`, and registers `GravitySimulatorModelTests`.
- Run the smallest focused build or test that covers the change, then broaden validation when warranted.
- Report the changed files, implementation summary, and validation results accurately.

## Repository constraints

- Maintain C++17 and existing file/class organization.
- Preserve pairwise Newtonian gravity, automatic startup, the fixed positive leapfrog time step, and coincident-point behavior unless a confirmed requirement says otherwise.
- CMake currently requires CMake 3.21+, Qt 6.2+ Widgets, and warning flags via `-Wall -Wextra -Wpedantic` or MSVC `/W4 /permissive-`.
- Add or update focused tests for behavior introduced or fixed. Prefer existing test locations and CTest.
