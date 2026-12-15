# Testing Robot Core

Automated tests verify the current domain contracts and help detect regressions as Robot Core evolves. The current suite consists of C++20 unit tests for `Length`, `Coordinate`, `Position`, `Displacement`, `RobotState`, `ControlObjective`, and `RobotCommand`, using GoogleTest and CTest.

## Test sources and build integration

The root `CMakeLists.txt` explicitly includes `tests/length_test.cpp`, `tests/coordinate_test.cpp`, `tests/position_test.cpp`, `tests/displacement_test.cpp`, `tests/robot_state_test.cpp`, `tests/control_objective_test.cpp`, and `tests/robot_command_test.cpp` in the `robot_core_tests` executable. This target links the `robot_core` library and `GTest::gtest_main`.

`include(CTest)` provides the `BUILD_TESTING` option, which defaults to enabled. When enabled, CMake obtains GoogleTest v1.17.0 through `FetchContent`, with a pinned archive hash, and builds the test executable. `gtest_discover_tests(robot_core_tests)` registers individual GoogleTest cases with CTest. CMake builds the tests; CTest runs the registered runtime cases and reports their results.

The current runtime tests cover construction, stored values, validation exceptions, and equality for the scalar types, including selected floating-point boundary cases. Position tests cover coordinate preservation, signed coordinates, the explicit origin, component-wise equality and inequality, and distance calculation (self, single-axis, 3D, negative coordinates, symmetry, and unrepresentable-result rejection).

Displacement tests cover positive, negative, zero, mixed-sign, negative-zero, finite-extreme, and signed-subnormal components, plus rejection of NaN and either infinity independently in each component. Position displacement tests cover self-displacement, positive/negative/mixed differences, reversal of direction, preservation of both endpoints, and overflow rejection on every axis in both directions. Overflow rejection comes from Displacement construction, with no duplicate Position validation.

RobotState tests cover preservation of both binary operational conditions and the supplied Position. Compile-time checks establish the constructor and observer contracts, including the absence of default construction and the exact nonthrowing observer return types.

ControlObjective tests cover explicit no-objective and reach-target alternatives, preservation of the target Position, and rejection of target access when no target exists. Compile-time checks establish the named-factory result types, exact discriminator and target observer types, exception specifications, absence of default construction, and absence of generic public construction from a Position or discriminator.

RobotCommand tests verify at compile time that `RobotCommand` is an enum and is not implicitly convertible to `int`. The runtime test uses all three enumerators and verifies that `wait`, `stop`, and `move` have distinct values.

The Phase 04.5 suite contained **66 runtime cases, all passed**: 12 Length, 14 Coordinate, 23 Position (including seven displacement cases), 10 Displacement, 3 RobotState, and 4 ControlObjective. See the [Phase 04.5 continuation](../development/04.5-continuation.md) for that historical build and test evidence.

After the RobotCommand increment, the complete suite contained **67 runtime cases: 67 passed and 0 failed**. See the [Phase 04.6 continuation](../development/phase-04.06-continuation.md) for the implementation and verification record. The tests were run during implementation verification and were not rerun during the subsequent commit operation.

## Windows workflow with MSVC

Use a Windows environment with CMake, CTest, and Visual Studio's MSVC C++ build tools available. The existing local build uses the Visual Studio 18 2026 generator. Initial configuration may need network access to fetch GoogleTest.

From the repository root, configure a build directory using the Visual Studio/MSVC generator:

```powershell
cmake -S . -B build -G "Visual Studio 18 2026" -DBUILD_TESTING=ON
```

For an existing configured MSVC build directory with testing enabled, build and run the complete suite from the repository root:

```powershell
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

The Visual Studio generator supports multiple configurations, so both commands explicitly select `Debug`. A successful build is required before interpreting test results as evidence for the current sources. These commands are equivalent to the root README's build and test commands executed from inside `build/`. Generated build artifacts and local CTest logs remain in the ignored build directory.

## Compile-time checks and runtime tests

The test source files use `static_assert` and type traits to check construction and conversion contracts. Position also checks that construction from three Coordinates is nonthrowing. Displacement checks its three-double construction, absence of default construction, potentially throwing constructor, and const observers returning double without throwing. RobotState checks the absence of default construction, construction from its two domain values, and exact nonthrowing observer return types. ControlObjective checks named factory result types, exact observer return types and exception specifications, absence of default construction, and absence of generic public construction from a Position or Kind. RobotCommand checks that it is an enum and cannot be converted implicitly to `int`. A violated compile-time contract fails compilation; these assertions are not separate CTest cases and do not contribute to the runtime test count.

GoogleTest `TEST` cases execute after a successful build. Their assertions check observable behavior, including returned values, comparisons, and expected exceptions. CTest reports each discovered case as a runtime test.

## Testing evidence policy

Relevant development sessions must retain concise testing evidence: the scope checked, exact build and test commands, working directory and configuration, build result, runtime tests executed, passed and failed, and any relevant failure output. State explicitly when checks were not run. Keep compile-time checks distinct from runtime totals.

Use `sessions/` for development-session reports when meaningful failures, diagnosis, corrections, or retests warrant a durable record. Routine successful verification can be retained in the development session's summary without creating a separate report. The [Position distance session](sessions/2026-09-14-position-distance-to-red.md) records the initial RED failure and subsequent GREEN verification.

When a failure occurs, preserve the failing test or build step, the relevant diagnostic excerpt, the diagnosis (including unresolved uncertainty), any correction, and the exact retest commands and results. Retain the initial failure alongside the retest outcome so the sequence remains understandable. Avoid copying full terminal logs when short excerpts provide the necessary evidence.

Testing documentation supplements executable automated tests and never replaces them. A written claim of correct behavior is not an executable check; recorded results apply to the sources and configuration actually verified.
