#pragma once

#include "robot_core/position.hpp"

#include <variant>

namespace robot_core
{

// What the Controller is currently expected to accomplish.
class ControlObjective
{
public:
    enum class Kind
    {
        none,
        reach_target_position
    };

    [[nodiscard]] static ControlObjective none() noexcept;
    [[nodiscard]] static ControlObjective reach_target(Position target) noexcept;

    [[nodiscard]] Kind kind() const noexcept;

    // Throws std::logic_error when this objective has no target position.
    // The reference must not outlive this ControlObjective. Replacing the
    // stored objective may invalidate it. Copy the Position to retain it.
    [[nodiscard]] const Position& target_position() const;

private:
    struct NoObjective
    {
    };

    struct ReachTargetPosition
    {
        Position target;
    };

    using Objective = std::variant<NoObjective, ReachTargetPosition>;

    explicit ControlObjective(NoObjective objective) noexcept;
    explicit ControlObjective(ReachTargetPosition objective) noexcept;

    Objective objective_;
};

} // namespace robot_core
