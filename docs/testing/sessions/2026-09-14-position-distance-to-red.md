# Phase 04.3.1: Position distance_to — first testing session

## Scope and contracts

Prepare behavior tests before introducing `[[nodiscard]] Length distance_to(const Position& other) const;`. Inspected the headers and implementations of Position, Coordinate, and Length. Position stores three Coordinates in the World Frame and currently exposes only construction, accessors, and equality. Coordinate accepts every finite signed double in meters. Length accepts finite, non-negative meters and rejects negative or non-finite values with `std::invalid_argument`.

Only `tests/position_test.cpp` and this report were changed/created. No production code was modified and no commit was created.

## Tests added

- `DistanceToSelfIsZero`: a non-origin position returns `Length{0.0}`.
- `DistanceAlongEachSingleAxis`: independent X, Y, and Z displacements return `Length{5.0}`.
- `DistanceInThreeDimensions`: differences (2, 3, 6) return `Length{7.0}`.
- `DistanceSupportsNegativeCoordinates`: endpoints crossing from negative to positive coordinates return `Length{7.0}`.
- `DistanceIsSymmetric`: forward and reverse results are stored as Length and compared.
- `DistanceUnrepresentableAsLengthIsRejected`: endpoints at opposite signs of `std::numeric_limits<double>::max()` are valid Coordinates, but their separation exceeds the finite Length range; expect `std::invalid_argument` under the existing Length contract.

These six runtime cases exercise public behavior through const Positions. Expected distances use Length, not raw doubles. The selected integer distances need no approximate-comparison infrastructure. The extreme case specifies rejection without prescribing a distance algorithm or exception message.

## Commands and observed result

Working directory: `C:\Users\Meu Computador\Documents\Robotics\Robot-Core`. Used the existing configured MSVC build directory, Debug configuration.

Exact build command attempted:

```powershell
cmake --build build --config Debug
```

Expected: compilation fails because Position does not yet declare `distance_to`.

Observed: exit code 1. The library and application built; compilation of `tests/position_test.cpp` in `robot_core_tests` failed. Relevant diagnostic at line 100 (also repeated at the other calls):

```text
error C2039: ' distance_to': não é um membro de 'robot_core::Position'
```

Translation: `distance_to` is not a member of `robot_core::Position`. Additional C2660 GoogleTest comparison and C2737 initialization diagnostics follow the missing member errors.

No test command was attempted. Intended command after a successful build:

```powershell
ctest --test-dir build -C Debug --output-on-failure
```

CTest was not executed because the current test sources did not compile; an older executable would not verify these changes. Runtime cases executed: 0; pass/fail outcomes are unavailable.

## Diagnosis and next step

This is the expected compile-time red state of test-first development: the tests specify a new public API that production code deliberately does not yet provide. It is not a runtime assertion failure. No correction or retest was performed in this session.

Next intended step, in the implementation phase: declare and implement the requested method, preserving the Length contract, then repeat the build command and run CTest once compilation succeeds.

## GREEN phase — 2026-09-14

Production files changed: `include/robot_core/position.hpp` and `src/position.cpp`.
The header includes Length and declares `[[nodiscard]] Length distance_to(const Position& other) const;` without `noexcept`. The implementation reads each endpoint's coordinates, computes the three differences in meters, and returns `Length{std::hypot(dx, dy, dz)}`. Neither Position is modified. Length's existing constructor validation rejects non-finite results; Coordinate and Length behavior remain unchanged.

From the same repository root and existing Debug build configuration, executed:

```powershell
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

The initial GREEN build succeeded with exit code 0. The complete CTest suite then succeeded with exit code 0: **42 executed, 42 passed, 0 failed**, including all six distance cases and the unrepresentable-distance rejection case. Compile-time assertions also compiled successfully and are not included in the runtime totals.

No GREEN-phase build or test failures occurred, and no corrective changes or repeat runs were needed. The original missing-member RED failure is resolved by the production declaration and implementation. The earlier RED evidence above is preserved unchanged. Tests were not modified after the RED phase, and no commit was created.
