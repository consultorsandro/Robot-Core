#include "robot_core/displacement.hpp"

#include <gtest/gtest.h>

#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace robot_core
{
namespace
{

static_assert(!std::is_default_constructible_v<Displacement>);
static_assert(std::is_constructible_v<Displacement, double, double, double>);
static_assert(!std::is_nothrow_constructible_v<Displacement, double, double, double>);
static_assert(std::is_same_v<decltype(std::declval<const Displacement&>().dx_meters()), double>);
static_assert(std::is_same_v<decltype(std::declval<const Displacement&>().dy_meters()), double>);
static_assert(std::is_same_v<decltype(std::declval<const Displacement&>().dz_meters()), double>);
static_assert(noexcept(std::declval<const Displacement&>().dx_meters()));
static_assert(noexcept(std::declval<const Displacement&>().dy_meters()));
static_assert(noexcept(std::declval<const Displacement&>().dz_meters()));

TEST(DisplacementTest, PositiveComponentsArePreserved)
{
    const Displacement displacement{1.25, 2.5, 3.75};
    EXPECT_EQ(displacement.dx_meters(), 1.25);
    EXPECT_EQ(displacement.dy_meters(), 2.5);
    EXPECT_EQ(displacement.dz_meters(), 3.75);
}

TEST(DisplacementTest, NegativeComponentsArePreserved)
{
    const Displacement displacement{-1.25, -2.5, -3.75};
    EXPECT_EQ(displacement.dx_meters(), -1.25);
    EXPECT_EQ(displacement.dy_meters(), -2.5);
    EXPECT_EQ(displacement.dz_meters(), -3.75);
}

TEST(DisplacementTest, ZeroDisplacementIsValid)
{
    const Displacement displacement{0.0, 0.0, 0.0};
    EXPECT_EQ(displacement.dx_meters(), 0.0);
    EXPECT_EQ(displacement.dy_meters(), 0.0);
    EXPECT_EQ(displacement.dz_meters(), 0.0);
}

TEST(DisplacementTest, MixedSignedComponentsArePreserved)
{
    const Displacement displacement{-2.5, 0.0, 4.75};
    EXPECT_EQ(displacement.dx_meters(), -2.5);
    EXPECT_EQ(displacement.dy_meters(), 0.0);
    EXPECT_EQ(displacement.dz_meters(), 4.75);
}

TEST(DisplacementTest, NegativeZeroIsValid)
{
    const Displacement displacement{-0.0, -0.0, -0.0};
    EXPECT_EQ(displacement.dx_meters(), 0.0);
    EXPECT_EQ(displacement.dy_meters(), 0.0);
    EXPECT_EQ(displacement.dz_meters(), 0.0);
}

TEST(DisplacementTest, FiniteExtremesArePreservedInEachComponent)
{
    for (const double value : {std::numeric_limits<double>::lowest(),
                               std::numeric_limits<double>::max()})
    {
        const Displacement displacement{value, value, value};
        EXPECT_EQ(displacement.dx_meters(), value);
        EXPECT_EQ(displacement.dy_meters(), value);
        EXPECT_EQ(displacement.dz_meters(), value);
    }
}

TEST(DisplacementTest, SmallestSignedSubnormalComponentsArePreserved)
{
    for (const double value : {-std::numeric_limits<double>::denorm_min(),
                               std::numeric_limits<double>::denorm_min()})
    {
        const Displacement displacement{value, value, value};
        EXPECT_EQ(displacement.dx_meters(), value);
        EXPECT_EQ(displacement.dy_meters(), value);
        EXPECT_EQ(displacement.dz_meters(), value);
    }
}

TEST(DisplacementTest, NaNInAnyComponentThrows)
{
    const double nan = std::numeric_limits<double>::quiet_NaN();
    EXPECT_THROW((void)(Displacement{nan, 2.0, 3.0}), std::invalid_argument);
    EXPECT_THROW((void)(Displacement{1.0, nan, 3.0}), std::invalid_argument);
    EXPECT_THROW((void)(Displacement{1.0, 2.0, nan}), std::invalid_argument);
}

TEST(DisplacementTest, PositiveInfinityInAnyComponentThrows)
{
    const double infinity = std::numeric_limits<double>::infinity();
    EXPECT_THROW((void)(Displacement{infinity, 2.0, 3.0}), std::invalid_argument);
    EXPECT_THROW((void)(Displacement{1.0, infinity, 3.0}), std::invalid_argument);
    EXPECT_THROW((void)(Displacement{1.0, 2.0, infinity}), std::invalid_argument);
}

TEST(DisplacementTest, NegativeInfinityInAnyComponentThrows)
{
    const double infinity = -std::numeric_limits<double>::infinity();
    EXPECT_THROW((void)(Displacement{infinity, 2.0, 3.0}), std::invalid_argument);
    EXPECT_THROW((void)(Displacement{1.0, infinity, 3.0}), std::invalid_argument);
    EXPECT_THROW((void)(Displacement{1.0, 2.0, infinity}), std::invalid_argument);
}

} // namespace
} // namespace robot_core
