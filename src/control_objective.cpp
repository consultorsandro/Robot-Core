#include "robot_core/control_objective.hpp"

#include <stdexcept>

namespace robot_core
{

ControlObjective ControlObjective::none() noexcept
{
    return ControlObjective{NoObjective{}};
}

ControlObjective ControlObjective::reach_target(Position target) noexcept
{
    return ControlObjective{ReachTargetPosition{target}};
}

ControlObjective::Kind ControlObjective::kind() const noexcept
{
    if (std::holds_alternative<ReachTargetPosition>(objective_))
    {
        return Kind::reach_target_position;
    }

    return Kind::none;
}

const Position& ControlObjective::target_position() const
{
    const auto* reach_target = std::get_if<ReachTargetPosition>(&objective_);
    if (reach_target == nullptr)
    {
        throw std::logic_error("ControlObjective has no target position.");
    }

    return reach_target->target;
}

ControlObjective::ControlObjective(NoObjective objective) noexcept
    : objective_(objective)
{
}

ControlObjective::ControlObjective(ReachTargetPosition objective) noexcept
    : objective_(objective)
{
}

} // namespace robot_core
