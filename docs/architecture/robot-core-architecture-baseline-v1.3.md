# Robot Core Architecture Baseline v1.3

Date: 2026-09-21. Phase 04.4 spatial-model supplement.

## Relationship to previous baselines

This minor version extends [baseline v1.2](robot-core-architecture-baseline-v1.2.md). Read v1.2 together with this supplement: its architectural responsibilities, ownership, dependency rules, and signed-coordinate decision remain applicable. This document adds Displacement and records the implemented Position relationships. Earlier baseline files remain unchanged historical records; their implementation schedules and status sections describe their original dates.

## Spatial domain distinctions

| Type | Meaning | Representation and invariant |
| --- | --- | --- |
| Length | Non-negative physical magnitude | Finite, non-negative meters |
| Coordinate | Signed location along a World Frame axis relative to its origin | Finite signed meters |
| Position | Three-dimensional point in the fixed World Frame | Three Coordinates |
| Displacement | Signed Cartesian spatial difference from one Position to another in the same fixed World Frame | Three finite signed double components in meters: dx, dy, dz |

Displacement is an independent value type, not a Position or a subclass of Position. Coordinate is not reused for its components: a difference between locations is not an origin-relative location. No DisplacementComponent type is needed because components have no current requirement to exist as independent domain objects. This preserves the existing Coordinate and Length contracts without introducing a generic vector or units framework.

## Displacement contract

The public API in namespace `robot_core` is:

```cpp
Displacement(double dx_meters, double dy_meters, double dz_meters);
[[nodiscard]] double dx_meters() const noexcept;
[[nodiscard]] double dy_meters() const noexcept;
[[nodiscard]] double dz_meters() const noexcept;
```

Each component accepts finite negative values, zero, and finite positive values. NaN and positive or negative infinity are invalid. Construction throws `std::invalid_argument` if any component is non-finite. Storage is private; there is no default constructor or setter API.

## Position spatial relationships

```cpp
[[nodiscard]] Length distance_to(const Position& other) const;
[[nodiscard]] Displacement displacement_to(const Position& other) const;
```

`distance_to()` returns non-negative scalar separation. Its existing implementation remains unchanged: coordinate differences feed `std::hypot`, and Length validates the result.

`displacement_to()` returns the signed Cartesian difference from this Position to `other`:

```text
dx = other.x - this.x
dy = other.y - this.y
dz = other.z - this.z
```

For example, `(5, 2, 1).displacement_to((2, 6, 3))` conceptually yields `(-3, 4, 2)` meters. Both endpoints are preserved. Neither relationship is declared `noexcept`, because the result's value-type validation may throw.

Individually valid finite Coordinates can produce a non-finite subtraction result when their difference exceeds double's finite range. Position passes its differences directly to Displacement construction; that constructor remains the authoritative validation boundary and rejects the result with `std::invalid_argument`. No duplicate validation, clamping, normalization, or replacement is introduced.

## Scope and implementation status

The implemented domain consists of Length, Coordinate, Position, and Displacement. Broader components described in v1.2 remain architectural intent, not a claim of implementation. World Frame remains a fixed spatial convention, not a reference-frame type.

Displacement does not represent movement execution, a path, trajectory, velocity, orientation, pose, obstacle information, planning, or control. No magnitude method, arithmetic operators, approximate equality, tolerance policy, transforms, vector abstraction, controller, actuator, kinematics, or dynamics are added by Phase 04.4.

See [Phase 04.4 continuation](../development/04.4-continuation.md) for verification and publication status. This version records the established decision; it does not authorize additional behavior or publication.
