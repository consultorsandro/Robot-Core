#include "robot_core/robot_state.hpp"

namespace robot_core
{

RobotState::RobotState(bool operational, Position position) noexcept
    : operational_(operational),
      position_(position)
{
}

bool RobotState::is_operational() const noexcept
{
    return operational_;
}

Position RobotState::position() const noexcept
{
    return position_;
}

} // namespace robot_core
