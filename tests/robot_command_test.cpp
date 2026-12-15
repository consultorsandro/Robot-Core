#include "robot_core/robot_command.hpp"

#include <gtest/gtest.h>

#include <type_traits>

namespace robot_core
{
namespace
{

static_assert(std::is_enum_v<RobotCommand>);
static_assert(!std::is_convertible_v<RobotCommand, int>);

TEST(RobotCommandTest, EnumeratorsHaveDistinctValues)
{
    EXPECT_NE(RobotCommand::wait, RobotCommand::stop);
    EXPECT_NE(RobotCommand::wait, RobotCommand::move);
    EXPECT_NE(RobotCommand::stop, RobotCommand::move);
}

} // namespace
} // namespace robot_core
