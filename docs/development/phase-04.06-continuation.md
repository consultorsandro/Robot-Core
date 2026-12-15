# Phase 04.06 — RobotCommand implementation continuation

**Project:** Robot Core
**Status:** Current RobotCommand increment record; Phase 04.06 remains active
**Owner phase:** 04.06
**As of:** 2026-12-14
**Historical plan:** [`phase-04.06-plan.md`](phase-04.06-plan.md)
**Previous phase:** [`phase-04.05-closure.md`](phase-04.05-closure.md)
**Architectural references:** [baseline v1.2](../architecture/robot-core-architecture-baseline-v1.2.md), [spatial supplement v1.3](../architecture/robot-core-architecture-baseline-v1.3.md)

## Increment scope

This increment introduced the approved `RobotCommand` domain contract. It represents abstract control intentions without implementing the component that selects a command or any component that executes one.

The approved public contract is:

```cpp
enum class RobotCommand
{
    wait,
    stop,
    move
};
```

The enumerators use the project's lower_snake_case convention. The contract intentionally defines no payload, observer, conversion, wrapper, serializer, or movement parameter.

## Command semantics

- `wait` expresses the abstract intention to remain waiting without initiating movement.
- `stop` expresses the abstract intention to cease movement.
- `move` expresses the abstract intention to request movement.

These meanings distinguish the domain intentions only. They do not specify timing, safety guarantees, motor behavior, velocity, trajectory, or actuator commands. A future Controller may select among these intentions, but no Controller behavior is implemented by this increment.

## Representation rationale

A direct scoped enum was selected because the three approved alternatives carry no data and require no state-dependent invariants. `enum class` keeps the domain vocabulary explicit and strongly typed, prevents implicit conversion to `int`, and avoids the unsupported complexity of a wrapper class. This decision applies to the approved RobotCommand contract only; it does not decide the design of a future Controller or actuator boundary.

## Implementation

Created:

- `include/robot_core/robot_command.hpp`
- `tests/robot_command_test.cpp`

Modified:

- `CMakeLists.txt`, adding the dedicated test source to the existing `robot_core_tests` executable.

No `robot_command.cpp` was created because the approved enum has no out-of-line behavior.

## Verification evidence

Verification used the installed Visual Studio 18 2026 environment with MSVC 19.52.37029.0 and a Debug configuration.

- The Debug build completed successfully.
- The complete CTest runtime suite reported 67 passed and 0 failed.
- CTest reported a total duration of 7.42 seconds.
- Compile-time checks verified that `RobotCommand` is an enum and is not implicitly convertible to `int`.
- The runtime RobotCommand test used all three enumerators and verified that their values are distinct.
- The implementation diff passed the whitespace check.

The existing CMake cache referred to removed MSVC toolset version 14.51.36231, so its compiler path was no longer valid. Verification succeeded through a temporary `build-phase-04-6` directory using the installed MSVC toolset. That temporary directory was removed after verification. The tests were not rerun during the later commit operation because the reviewed implementation had not changed since the successful Debug build and full-suite execution.

## Implementation commit

The reviewed implementation was committed as:

- `b67e8c30533a4fe1f9f549b8dd281e0766f7db5c` — `feat: add RobotCommand domain enum`

The commit contains only `CMakeLists.txt`, `include/robot_core/robot_command.hpp`, and `tests/robot_command_test.cpp`.

## Deferred capabilities and outstanding work

The RobotCommand increment deliberately deferred:

- Controller decision logic that maps state and objectives to a command.
- Actuator interfaces and command execution.
- Motor control, PWM, velocity, trajectory, and path-planning parameters.
- Timing, real-time behavior, hardware integration, and production safety guarantees.
- Serialization and external protocol representations.

The current outstanding Phase 04.06 work is the architectural modeling of future Controller decisions: its inputs, output contract, responsibilities, invariants, and boundaries must be reviewed before implementation. Those topics are future architectural proposals, not verified capabilities of the current repository. The verified implementation at this checkpoint is limited to the RobotCommand enum, its test coverage, its CMake integration, and the recorded build and test results.
