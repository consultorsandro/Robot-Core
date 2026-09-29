#pragma once

#include "robot_core/position.hpp"

namespace robot_core
{

// The software's current knowledge of the robot's operational condition and position.
class RobotState
{
public:
    RobotState(bool operational, Position position) noexcept;

    [[nodiscard]] bool is_operational() const noexcept;
    [[nodiscard]] Position position() const noexcept;

private:
    bool operational_;
    Position position_;
};

} // namespace robot_core
