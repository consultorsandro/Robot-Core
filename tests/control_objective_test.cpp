#include "robot_core/control_objective.hpp"

#include <gtest/gtest.h>

#include <stdexcept>
#include <type_traits>
#include <utility>

namespace robot_core
{
namespace
{

static_assert(!std::is_default_constructible_v<ControlObjective>);
static_assert(!std::is_constructible_v<ControlObjective, Position>);
static_assert(!std::is_constructible_v<ControlObjective, ControlObjective::Kind>);
static_assert(std::is_same_v<decltype(ControlObjective::none()), ControlObjective>);
static_assert(std::is_same_v<decltype(ControlObjective::reach_target(
                                 std::declval<Position>())),
                             ControlObjective>);
static_assert(std::is_same_v<decltype(std::declval<const ControlObjective&>().kind()),
                             ControlObjective::Kind>);
static_assert(std::is_same_v<decltype(
                                 std::declval<const ControlObjective&>().target_position()),
                             const Position&>);
static_assert(noexcept(ControlObjective::none()));
static_assert(noexcept(ControlObjective::reach_target(std::declval<Position>())));
static_assert(noexcept(std::declval<const ControlObjective&>().kind()));
static_assert(!noexcept(std::declval<const ControlObjective&>().target_position()));

TEST(ControlObjectiveTest, NoneHasNoActiveObjective)
{
    const ControlObjective objective = ControlObjective::none();
    EXPECT_EQ(objective.kind(), ControlObjective::Kind::none);
}

TEST(ControlObjectiveTest, ReachTargetHasReachTargetPositionKind)
{
    const Position target{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    const ControlObjective objective = ControlObjective::reach_target(target);
    EXPECT_EQ(objective.kind(), ControlObjective::Kind::reach_target_position);
}

TEST(ControlObjectiveTest, ReachTargetPreservesTargetPosition)
{
    const Position target{Coordinate{-1.0}, Coordinate{2.0}, Coordinate{-3.0}};
    const ControlObjective objective = ControlObjective::reach_target(target);
    EXPECT_EQ(objective.target_position(), target);
}

TEST(ControlObjectiveTest, CopyConstructionPreservesTarget)
{
    const Position target{Coordinate{1.0}, Coordinate{-2.0}, Coordinate{3.0}};
    const ControlObjective original = ControlObjective::reach_target(target);
    const ControlObjective copy{original};

    ASSERT_EQ(copy.kind(), ControlObjective::Kind::reach_target_position);
    EXPECT_EQ(copy.target_position(), target);
}

TEST(ControlObjectiveTest, CopyAssignmentReplacesExistingTarget)
{
    const Position target{Coordinate{1.0}, Coordinate{-2.0}, Coordinate{3.0}};
    const ControlObjective original = ControlObjective::reach_target(target);
    ControlObjective copy = ControlObjective::reach_target(
        Position{Coordinate{0.0}, Coordinate{0.0}, Coordinate{0.0}});

    copy = original;
    ASSERT_EQ(copy.kind(), ControlObjective::Kind::reach_target_position);
    EXPECT_EQ(copy.target_position(), target);
}

TEST(ControlObjectiveTest, CopyAssignmentSwitchesAlternativesInBothDirections)
{
    const Position target{Coordinate{1.0}, Coordinate{-2.0}, Coordinate{3.0}};
    const ControlObjective active = ControlObjective::reach_target(target);
    const ControlObjective inactive = ControlObjective::none();
    ControlObjective objective = inactive;

    objective = active;
    ASSERT_EQ(objective.kind(), ControlObjective::Kind::reach_target_position);
    EXPECT_EQ(objective.target_position(), target);

    objective = inactive;
    EXPECT_EQ(objective.kind(), ControlObjective::Kind::none);
    EXPECT_THROW(static_cast<void>(objective.target_position()), std::logic_error);
    EXPECT_EQ(active.target_position(), target);
}

TEST(ControlObjectiveTest, TargetPositionOnNoneThrowsLogicError)
{
    const ControlObjective objective = ControlObjective::none();
    EXPECT_THROW(static_cast<void>(objective.target_position()), std::logic_error);
}

} // namespace
} // namespace robot_core
