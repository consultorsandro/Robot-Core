#include "robot_core/robot_state.hpp"

#include <gtest/gtest.h>

#include <type_traits>
#include <utility>

namespace robot_core
{
namespace
{

static_assert(!std::is_default_constructible_v<RobotState>);
static_assert(std::is_constructible_v<RobotState, bool, Position>);
static_assert(std::is_nothrow_constructible_v<RobotState, bool, Position>);
static_assert(std::is_same_v<decltype(std::declval<const RobotState&>().is_operational()),
                             bool>);
static_assert(std::is_same_v<decltype(std::declval<const RobotState&>().position()),
                             Position>);
static_assert(noexcept(std::declval<const RobotState&>().is_operational()));
static_assert(noexcept(std::declval<const RobotState&>().position()));

TEST(RobotStateTest, OperationalConditionIsPreservedWhenTrue)
{
    const Position position{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    const RobotState state{true, position};

    EXPECT_TRUE(state.is_operational());
}

TEST(RobotStateTest, OperationalConditionIsPreservedWhenFalse)
{
    const Position position{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    const RobotState state{false, position};

    EXPECT_FALSE(state.is_operational());
}

TEST(RobotStateTest, NonOperationalStateRetainsPosition)
{
    const Position position{Coordinate{-1.0}, Coordinate{2.0}, Coordinate{-3.0}};
    const RobotState state{false, position};

    EXPECT_EQ(state.position(), position);
}

TEST(RobotStateTest, PositionIsPreserved)
{
    const Position position{Coordinate{-1.0}, Coordinate{2.0}, Coordinate{-3.0}};
    const RobotState state{true, position};

    EXPECT_EQ(state.position(), position);
}

} // namespace
} // namespace robot_core
