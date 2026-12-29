# Robot Core

Robot Core is an early-stage C++20 library for representing robot state, spatial relationships and control intent independently of hardware. Version 0.1.0 provides domain types and automated tests. The sample application prints an initialization message. It does not run a control cycle.

## Implemented foundations

| Domain | Current behavior |
| --- | --- |
| Spatial values | `Length` represents finite non-negative meters. `Coordinate` represents a finite signed location on a fixed World Frame axis. |
| Spatial relationships | A three-coordinate `Position` exposes scalar separation through `distance_to()` and signed Cartesian differences through `displacement_to()`, which returns a `Displacement`. |
| State and objective | `RobotState` stores externally determined operational status and position. `ControlObjective` represents either no active objective or a target position. |
| Command | `RobotCommand` expresses `wait`, `stop` or `move`. It carries no execution parameters. |

## Build and test on Windows

The project declares CMake 3.20 as its minimum. The [Visual Studio 18 2026 generator](https://cmake.org/cmake/help/latest/generator/Visual%20Studio%2018%202026.html) requires CMake 4.2 or newer, MSVC C++ tools and a Windows SDK. Local verification used CMake 4.3.1-msvc1. Other CMake releases remain unverified. Run these commands from the repository root. Initial configuration may require network access for the pinned GoogleTest 1.17.0 archive.

```powershell
cmake -S . -B build -G "Visual Studio 18 2026" -A x64 -DBUILD_TESTING=ON
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure --no-tests=error

cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure --no-tests=error
```

Run each CTest command only after its matching build succeeds. These are recommended primary build commands. Release was verified in a fresh external directory. Launch the sample with `.\build\Debug\robot_core_app.exe`.

**MSVC x64 verification** — The [clean build on 2026-12-29](docs/testing/sessions/2026-12-29-phase-04.06-clean-debug-release.md) passed all 74 runtime tests in both Debug and Release. Earlier on 2026-12-28, the [primary build restoration](docs/testing/sessions/2026-12-28-phase-04.06-build-environment-restoration.md) at `dea137c` passed all 67 runtime tests with zero failures on MSVC Debug x64. See the [testing guide](docs/testing/README.md) for coverage and evidence requirements.

## Repository guide

| Path | Contents |
| --- | --- |
| [CMakeLists.txt](CMakeLists.txt) | Static library, application and test targets |
| [app/](app/) | Sample executable |
| [include/robot_core/](include/robot_core/) | Public C++ headers, including the header-only command enum |
| [src/](src/) | Library implementations |
| [tests/](tests/) | GoogleTest sources discovered by CTest |
| [docs/architecture/](docs/architecture/) | Architecture baselines and spatial supplement |
| [docs/development/](docs/development/README.md) | Governance, phase records and templates |
| [docs/testing/](docs/testing/README.md) | Test strategy and session evidence |

[Baseline v1.2](docs/architecture/robot-core-architecture-baseline-v1.2.md) defines the initial components, responsibilities and ownership. [Supplement v1.3](docs/architecture/robot-core-architecture-baseline-v1.3.md) extends the spatial model. Their implementation status sections describe their original checkpoints. See the [active Phase 04.06 continuation](docs/development/phase-04.06-continuation.md) for subsequent work.

## Roadmap

- **Completed foundations** — Seven domain types, a CMake build and automated contract tests.
- **Current work** — [Independent recovery checks](docs/development/phase-04.06-continuation.md#independent-preservation-and-recovery) passed for the recorded checkpoint. The [approved decisions](docs/development/phase-04.06-continuation.md#decisions-approved-on-2026-12-28) cover identity privacy, documentation portability, licensing and historical cleanup, now complete. D-17 added Git and editor conventions and extended domain coverage. Publication requires separate authorization.
- **Next architectural increment** — Review Controller decisions and their test requirements after regularization and final developer approval. The Controller, Actuator abstraction and RobotCore coordination remain unimplemented.
- **Longer-term objectives** — Explore sensors, state estimation, power management, actuation, motion control, simulation, diagnostics, telemetry, error handling and safety-oriented software design. Integration tests and robotics framework integration will depend on concrete requirements.

## License

Project-owned code is licensed under the [MIT License](LICENSE). Third-party dependencies retain their own licenses, including GoogleTest v1.17.0 under the BSD 3-Clause License.
