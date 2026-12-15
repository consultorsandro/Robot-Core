# Phase 04.06 — RobotCommand and control output modeling plan

**Project:** Robot Core
**Status:** Historical plan; the RobotCommand contract was subsequently approved and implemented
**Prepared:** 2026-10-11
**Previous phase:** [`phase-04.05-closure.md`](phase-04.05-closure.md)
**Architectural references:** [baseline v1.2](../architecture/robot-core-architecture-baseline-v1.2.md), [spatial supplement v1.3](../architecture/robot-core-architecture-baseline-v1.3.md)
**Implementation record:** [`phase-04.06-continuation.md`](phase-04.06-continuation.md)

## Purpose

Define the smallest reviewable `RobotCommand` contract consistent with the existing domain. Do not use this plan as authorization to implement a `Controller`, actuator interface, or hardware control mechanism.

## Original known model (from the preceding handoff)

- Domain vocabulary: `WAIT`, `STOP`, `MOVE`.
- Commands express desired robot-domain actions, not motor-level instructions.
- No initial command parameters are identified.
- `MOVE` stays abstract: no PWM, velocity, trajectories, path planning, or hardware-specific settings.

## Original questions requiring architectural review

1. Is a direct C++ `enum class` sufficient, or is there a concrete need for a domain wrapper/class?
2. What are the semantic differences between `WAIT` and `STOP`? Document only justified behavior; avoid assigning unapproved safety guarantees.
3. Which future component produces a `RobotCommand`, and which consumes it? Distinguish proposed architecture from implemented components.
4. What are the public API, invariants, error model (if any), and minimal tests?
5. Do any accepted baseline statements require clarification before implementation?

**Working hypothesis at the time of planning:** A direct `enum class` was potentially sufficient because the initial alternatives carried no payload. This statement recorded a hypothesis, not a design decision.

## Subsequent implementation outcome

After this plan was prepared, the RobotCommand contract was approved and the direct `enum class` representation was selected. The public enumerators are `wait`, `stop`, and `move`, following the project's existing lower_snake_case enumerator convention. The RobotCommand implementation and its focused tests are complete.

This file remains the historical record of the intended work. The [Phase 04.6 continuation](phase-04.06-continuation.md) records the verified implementation, test evidence, and implementation commit. Controller decision modeling and actuator implementation were not part of the completed RobotCommand increment and remain outside its scope.

## Original entry verification checklist

At the time this plan was prepared, these checks had not yet been completed for Phase 04.06:

- Recheck Git HEAD, status, branch tracking, and the three historical untracked documentation artifacts.
- Read the full baselines v1.2/v1.3, Phase 04.05 record, `CMakeLists.txt`, README, and testing documentation.
- Reconstruct the implemented domain and confirm the test baseline with a fresh local run before citing new test counts.

## Original proposed sequence

1. Understand the existing command requirements and boundaries.
2. Write and review the contract, including command semantics and chosen representation.
3. Implement only the approved representation and minimal operations.
4. Build using the existing CMake/MSVC toolchain.
5. Add focused tests and run the complete regression suite.
6. Inspect diffs; refactor only when justified.
7. Update Markdown implementation and test records.
8. Commit the reviewed increment; push only when explicitly approved and verified.

## Original acceptance criteria for the first coherent increment

- The representation makes only the required command states expressible.
- No accidental mixing of objective, state, control decision, actuator, and hardware responsibilities.
- The code and tests remain understandable and do not introduce speculative abstractions.
- Build, tests, docs, and Git evidence are recorded with observed values.

## Out of scope

Controller decisions; sensing; actuation; motor control; path planning; trajectories; velocity; pose; transforms; kinematics; dynamics; real-time control; and production safety claims.
