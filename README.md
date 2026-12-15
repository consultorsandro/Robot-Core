# Robot Core

A C++ robotics software project focused on building a modular and testable software foundation for robotic systems.

This project is part of my long-term development roadmap toward becoming a Robotics Software Engineer, with an emphasis on modern C++, software architecture, testing, simulation, and robotics-oriented development practices.

## Project Status

**Version:** 0.1.0  
**Status:** Initial development

The current version establishes the initial CMake-based project structure and implements the `Length`, `Coordinate`, `Position`, `Displacement`, `RobotState`, `ControlObjective`, and `RobotCommand` domain types.

See [architecture baseline v1.3](docs/architecture/robot-core-architecture-baseline-v1.3.md) for the current spatial contracts, [Phase 04.6 continuation](docs/development/phase-04.06-continuation.md) for current implementation status and verification evidence, and [development documentation governance](docs/development/README.md) for the canonical documentation map and phase-record policy.

## Current Features

- C++20 project configuration
- CMake-based build system
- `robot_core` static library
- Validated `Length` domain type
- Validated signed spatial `Coordinate` domain type
- Three-dimensional Cartesian `Position` domain type composed of three Coordinates, with `distance_to()` returning non-negative scalar separation as `Length` and `displacement_to()` returning signed Cartesian differences as `Displacement`
- Independent `Displacement` domain type with three finite signed components in meters, representing a spatial difference within the same fixed World Frame
- `RobotState` domain type preserving the externally determined operational condition and current `Position`
- `ControlObjective` domain type explicitly representing either no active objective or a target `Position`
- Strongly typed `RobotCommand` domain enum representing the abstract control intentions `wait`, `stop`, and `move`
- GoogleTest unit tests registered with CTest
- Microsoft Visual C++ compiler support
- Initial executable application
- Git version control
- Automated build artifact exclusion through `.gitignore`

## Technologies

- C++20
- CMake
- MSVC
- Git
- GitHub

## Build

The project uses CMake as its build system.

Create a build directory:

```text
mkdir build
cd build
```

Configure the project:

```text
cmake ..
```

Build the project:

```text
cmake --build . --config Debug
```

Run the application:

```text
Debug\robot_core_app.exe
```

Run the tests:

```text
ctest -C Debug --output-on-failure
```

See [Testing Robot Core](docs/testing/README.md) for the testing strategy and evidence policy.

## Project Structure

```text
robot-core/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── app/
│   └── main.cpp
├── include/
│   └── robot_core/
│       ├── coordinate.hpp
│       ├── control_objective.hpp
│       ├── displacement.hpp
│       ├── length.hpp
│       ├── position.hpp
│       ├── robot_command.hpp
│       └── robot_state.hpp
├── src/
│   ├── coordinate.cpp
│   ├── control_objective.cpp
│   ├── displacement.cpp
│   ├── length.cpp
│   ├── position.cpp
│   └── robot_state.cpp
├── tests/
│   ├── coordinate_test.cpp
│   ├── control_objective_test.cpp
│   ├── displacement_test.cpp
│   ├── length_test.cpp
│   ├── position_test.cpp
│   ├── robot_command_test.cpp
│   └── robot_state_test.cpp
└── docs/
    ├── architecture/
    │   ├── robot-core-architecture-baseline.md
    │   ├── robot-core-architecture-baseline-v1.1.md
    │   ├── robot-core-architecture-baseline-v1.2.md
    │   └── robot-core-architecture-baseline-v1.3.md
    ├── development/
    │   ├── 04.3-continuation.md
    │   ├── 04.4-continuation.md
    │   └── 04.5-continuation.md
    └── testing/
        ├── README.md
        └── sessions/
            └── 2026-09-14-position-distance-to-red.md
```

The build/ directory is generated locally and is intentionally excluded from version control.

# Roadmap

The project will evolve incrementally toward a more realistic robotics software architecture.

Planned areas include:

Robot state management
Object-oriented design
Sensor abstraction
Actuator abstraction
Battery and power management
Error handling
Unit testing
Simulation
Telemetry
Robotics-oriented software architecture
Integration with robotics frameworks

## Development Philosophy

This project is developed incrementally, with emphasis on understanding the underlying engineering decisions rather than simply producing working code.

The development process follows a cycle of:

Design → Implement → Build → Test → Debug → Refactor → Document

## License

License information will be added in a future release.
