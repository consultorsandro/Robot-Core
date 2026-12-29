# Phase 04.05 — Closure and handoff to Phase 04.06

**Project:** Robot Core
**Phase status:** Closed (historical snapshot)
**Snapshot date:** 2026-10-11
**Document status:** Canonical historical technical record accepted by the project owner on 2026-12-28

**Successor:** [Phase 04.06 implementation record](phase-04.06-continuation.md) documents the later RobotCommand decision.
**Source:** Supplied `Robot_Core_Phase_04.5_Closure_and_04.6_Continuation.docx`
**Implementation record:** [`04.5-continuation.md`](04.5-continuation.md)
**Related next-phase plan:** [`phase-04.06-plan.md`](phase-04.06-plan.md)

> This document preserves the technical closure and restart instructions in Markdown. It does not claim that the attached DOCX was already part of Git, nor that repository conditions remain unchanged since the snapshot.

## 1. Scope and starting point

Phase 04.05 followed the spatial domain increment in commit `328ce55` (`feat: add spatial displacement modeling`). The implemented spatial domain comprised `Length`, `Coordinate`, `Position`, and `Displacement`; `Position` supported scalar `distance_to()` and signed Cartesian `displacement_to()`. Movement, planning, control, pose, transforms, and hardware behavior remained outside that increment.

## 2. Implemented increment: `RobotState`

`RobotState` describes the software's current knowledge of the robot, not how that knowledge is discovered. Its initial state is an externally determined `bool` operational condition and a current `Position`.

- No direct inspection of sensors, batteries, drivers, actuators, or hardware health.
- No default constructor, setters, control objective, target, or reached-target flag.
- A richer operational-status type remains deferred until there is a concrete requirement.

```text
RobotState
  operational : bool
  position    : Position
```

**Reviewed commit:** `9566c59` — `feat: add initial RobotState domain type`
**Reported verification at that increment:** 62/62 runtime tests passed.

## 3. Implemented increment: `ControlObjective`

`ControlObjective` expresses exactly one of two valid alternatives:

- `NoObjective`, containing no target; or
- `ReachTargetPosition`, containing exactly one `Position` target.

An explicit no-objective value keeps the absence of a goal distinct from a missing object or null pointer. A sentinel position would give an otherwise valid location a second meaning.

The public API uses named factories, `kind() noexcept`, and `target_position()`. An encapsulated `std::variant` prevents publicly constructible invalid combinations. Calling `target_position()` when no target exists throws `std::logic_error` as API misuse. The type does not decide `WAIT`, `STOP`, or `MOVE`, nor does it determine whether a target has been reached.

```text
ControlObjective::none()
ControlObjective::reach_target(Position)
kind() noexcept
target_position()
```

**Reviewed commit:** `05c3f5b` — `feat: add ControlObjective domain type`
**Reported verification at that increment:** 66/66 runtime tests passed.

## 4. Domain materialized at closure

`Length`, `Coordinate`, `Position`, `Displacement`, `RobotState`, and `ControlObjective` were implemented. `RobotCommand`, `Controller`, `Actuator`, and `RobotCore` had not yet been materialized at this closure.

## 5. Authoritative references

- [`../architecture/robot-core-architecture-baseline-v1.2.md`](../architecture/robot-core-architecture-baseline-v1.2.md): primary initial architecture and component responsibilities.
- [`../architecture/robot-core-architecture-baseline-v1.3.md`](../architecture/robot-core-architecture-baseline-v1.3.md): spatial supplement; read together with v1.2.
- [`04.5-continuation.md`](04.5-continuation.md): Phase 04.05 increment and verification record.
- [`../../README.md`](../../README.md): project overview.
- [`../testing/README.md`](../testing/README.md): testing instructions and policy.

## 6. Git status captured at closure

| Item | Recorded value |
| --- | --- |
| Local HEAD | `05c3f5b` |
| Phase 04.05 commits | `9566c59`, `05c3f5b` |
| Push during the closed chat | Not performed |
| Known pre-existing untracked document at the last status in that chat | `docs/development/Robot_Core_Phase_04.4_Closure_and_Continuation.md` |

The closure's Git statements are dated observations and **must not be used as the current status without rechecking**.

### Later documentation audit on 2026-10-11

A subsequent read-only Codex audit reported `main` at `05c3f5b`, no tracked modifications or staged changes, and three untracked files:

```text
?? docs/development/Robot_Core_Phase_04.4_Closure_and_Continuation.docx
?? docs/development/Robot_Core_Phase_04.4_Closure_and_Continuation.md
?? docs/development/Robot_Core_Phase_04.5_Closure_and_04.6_Continuation.docx
```

The local upstream tracking reference was `origin/main` at `ed0f174` with `ahead 3`, `behind 0`. No network fetch was performed, so the real-time remote state remained **unverified**. These later observations do not retroactively change the original closure snapshot.

The Phase 04.04 untracked artifacts must not be silently staged in unrelated commits.

## 7. Why the continuation is Phase 04.06

The initial architecture already included `RobotCommand`, `Controller`, `Actuator`, and `RobotCore` alongside `RobotState` and `ControlObjective`. The next chat is therefore Phase 04.06 for manageable scope, not a claimed transition to a new top-level Phase 05.0.

## 8. Next architectural subject: `RobotCommand`

The next step is a **design review**, not immediate coding. The initial command vocabulary is `WAIT`, `STOP`, and `MOVE`. The command represents robot-domain desired action; `MOVE` remains abstract, with no PWM, motor channel, velocity, trajectory, planning, or hardware-specific parameter.

**Open design question:** Should these commands be represented directly by `enum class`, or by a domain class wrapping a semantic `Kind`? Since the three initial alternatives carry no additional data, a direct enum may be sufficient; this is only a hypothesis.

Do not add `Controller` behavior until the `RobotCommand` contract is reviewed. Do not introduce actuator details, pose, orientation, kinematics, dynamics, path planning, or speculative wrapper abstractions.

## 9. Restart checklist

1. Recheck live `git status`, HEAD, recent commits, branch tracking, and publication status.
2. Inspect `CMakeLists.txt`, the project README, test documentation, the Phase 04.05 continuation file, and baselines v1.2/v1.3.
3. Confirm that current implementation and regression evidence still match the recorded baseline.
4. Keep all pre-existing untracked documents separate from implementation commits.
5. Review the `RobotCommand` public contract before implementation.
6. Continue: Understand → Design → Implement → Build → Test → Debug → Refactor → Document → Commit → Push; record only steps that occurred.

## 10. Restoration summary

As of the Phase 04.05 closure snapshot, spatial modeling was implemented through `Displacement`; `RobotState` and `ControlObjective` were implemented and committed; the reported regression suite passed 66/66; no push occurred in that chat; and the next design target was `RobotCommand` in Phase 04.06. Verify all current-state claims anew when resuming work.
