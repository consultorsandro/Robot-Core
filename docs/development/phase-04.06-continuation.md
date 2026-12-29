# Phase 04.06 — RobotCommand implementation continuation

**Project:** Robot Core
**Status:** Current RobotCommand increment record; Phase 04.06 remains active
**Owner phase:** 04.06
**Implementation checkpoint:** 2026-12-14

**Reconciled:** 2026-12-28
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

## Original verification evidence — 2026-12-14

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

## Reconciliation — 2026-12-28

The archived Markdown and DOCX handoffs dated 2026-12-27 summarized the earlier session. They supplied historical context for this review. Their local file counts, tracking information and temporary build workaround describe earlier observations.

- On 2026-10-11, `2c57288` introduced the governance proposal and `b4710b8` consolidated Phase 04.04. The developer adopted [governance v1.0](README.md) on 2026-12-28.
- On 2026-12-14, `b67e8c3` introduced RobotCommand and `dea137c` recorded it. Neither commit operation reran the suite.
- On 2026-12-28, the [primary build restoration](../testing/sessions/2026-12-28-phase-04.06-build-environment-restoration.md) independently verified 67 passes and zero failures in 2.65 seconds at `dea137c`. Documentation reconciliation did not rerun the tests.

## Independent preservation and recovery

**Historical checkpoint — 2026-12-28.** The reviewed backup exercises (Prompts 04.2.1 and 04.2.2) used independent local storage. The source was `main` at `dea137c46d6db48c81a7113184b146437f309128`, seven commits ahead of the verified GitHub branch at `ed0f174`.

| Material | Recovery evidence |
| --- | --- |
| Historical archive | Recovered all ten files into a separate directory. All SHA-256 hashes matched the source archive, including the manifest covering seven originals. |
| Bare Git repository | Preserved all 19 reachable commits, including the seven unpublished commits. An isolated clone reproduced the parent graph and all 41 tracked entries at HEAD without object alternates. Both repositories passed `git fsck --full`. The 17 dangling trees reported in each are outside the committed history and may be collected. |
| Documentation snapshot | Reconstructed the eight tracked edits and one untracked maintenance record from Prompt 04.2 in the isolated clone. All nine SHA-256 hashes and the tracked diff matched. |

The older working checkout at `b4710b8` was audited and preserved. Its two additional checkpoint references pointed to objects also present in the source. No unique commit was identified.

At that checkpoint the snapshot predated this entry. The recovery exercise called for a fresh verified snapshot before cleanup or commit operations. A bare backup protects committed history only.

### Preservation update — 2026-12-29

Subsequent DEV snapshots preserved the evolving working tree separately from the original recovery exercise. The latest snapshot entering the final audit (Prompt 04.4.1) passed verification of all 21 payload hashes, its manifest and the complete patch. These checks did not repeat the original isolated recovery. Preserve and verify each later working state before committing.

D-16 removed seven archived working copies. D-18 preserved the historical Length test log in both archives before retirement. Both secondary build trees are now retired under D-18 and D-19. Both manifests verify eight originals each. The active and DEV Git heads agree, but GitHub remains seven commits behind. Final maintenance commits and three-repository synchronization are pending.

The [project roadmap](../../README.md) tracks broader objectives. Regularization and synchronization remain pending. Publication requires separate developer authorization. Chat closure and handoff remain blocked. Phase 04.06 remains active.

## Decisions approved on 2026-12-28

| Decision | Approved scope | Implementation status |
| --- | --- | --- |
| D-13 Git identity privacy | Keep the professional author name and existing history. Use the verified GitHub noreply address locally for future commits. | Verified the repository-local noreply address for both author and committer. Existing commits retain their original metadata. |
| D-14 Documentation portability | Use repository-relative instructions in published documentation. | Replaced three local paths in the working tree. Earlier commits retain their original text. |
| D-15 MIT licensing | Apply MIT to project-owned code and preserve third-party notices. | The developer confirmed ownership details and licensing authority. Added the [MIT License](../../LICENSE) and retained third-party notices. |
| D-16 Historical working-copy cleanup | Remove only the five archived handoff documents and two archived Length snapshots from the working tree. | Removed exactly seven working copies after matching their SHA-256 hashes against both archives. Verified both manifests and confirmed all seven copies were absent afterward. |
| D-17 Engineering standards | Improve engineering standards in a subsequent increment. | Implemented in the working tree. See the [testing record](../testing/README.md#engineering-standards-verification). |

Git attributes now specify LF for project text files. EditorConfig requests UTF-8, final newlines and four-space indentation for C++ and CMake while preserving Markdown hard breaks. The index already used LF for every nonempty file. No bulk conversion was performed.

The historical v1.0 baseline received a closing fence correction only. The ControlObjective header documents the lifetime of the borrowed target. Seven new runtime cases and two factory exception checks passed in the primary Debug x64 build. On 2026-12-29 the [clean Debug and Release run](../testing/sessions/2026-12-29-phase-04.06-clean-debug-release.md) passed the same 74 tests in each configuration. The primary multi-configuration build remains in use.

## Secondary build retirement — 2026-12-29

| Decision | Developer approval | Execution evidence |
| --- | --- | --- |
| D-18 | Preserve the historical Length log in both archives before retiring the hash-verification build. | Verified the original and both copies, then removed 518 files and 202 directories. |
| D-19 | Retire the stale Ninja Debug tree after safety checks. | Removed 374 files and 74 directories. Both parent directories remain. |

The [retirement record](../testing/sessions/2026-12-29-phase-04.06-clean-debug-release.md#retirement-follow-up) documents archive integrity and retained backups. The earlier recovery exercise above describes the archive before the log was added.

## Existing requirements and open questions

[Baseline v1.2](../architecture/robot-core-architecture-baseline-v1.2.md), sections 4.7 and 12, already identifies four conceptual cases. The names below use the implemented enum spelling.

| Robot condition | Objective and target condition | Intent |
| --- | --- | --- |
| Non-operational | Any | `stop` |
| Operational | No objective | `wait` |
| Operational | Target not reached | `move` |
| Operational | Target reached | `stop` |

The Controller C++ interface, objective configuration, decision ordering in code, state requirements, numerical error handling and test cases remain open. The target-reached criterion is unresolved. Position equality and distance operations establish no control policy. Discussion of repeated stop requests or transitions to waiting did not approve any transition rule.

Controller work remains blocked until regularization is complete and the developer gives final approval.

## Deferred capabilities and outstanding work

The RobotCommand increment deliberately deferred:

- Controller decision logic that maps state and objectives to a command.
- Actuator interfaces and command execution.
- Motor control, PWM, velocity, trajectory, and path-planning parameters.
- Timing, real-time behavior, hardware integration, and production safety guarantees.
- Serialization and external protocol representations.

The current outstanding Phase 04.06 work is the architectural modeling of future Controller decisions: its inputs, output contract, responsibilities, invariants, and boundaries must be reviewed before implementation. Those topics are future architectural proposals, not verified capabilities of the current repository. The verified implementation at this checkpoint is limited to the RobotCommand enum, its test coverage, its CMake integration, and the recorded build and test results.
