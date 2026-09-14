#include "robot_core/position.hpp"
#include "robot_core/length.hpp"

#include <gtest/gtest.h>

#include <type_traits>
#include <limits>
#include <stdexcept>

namespace robot_core
{
namespace
{

static_assert(!std::is_default_constructible_v<Position>);
static_assert(std::is_constructible_v<Position, Coordinate, Coordinate, Coordinate>);
static_assert(!std::is_constructible_v<Position, double, double, double>);
static_assert(std::is_nothrow_constructible_v<Position,
                                              Coordinate,
                                              Coordinate,
                                              Coordinate>);

TEST(PositionTest, ConstructionPreservesXCoordinate)
{
    const Position position{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    EXPECT_EQ(position.x(), Coordinate{1.0});
}

TEST(PositionTest, ConstructionPreservesYCoordinate)
{
    const Position position{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    EXPECT_EQ(position.y(), Coordinate{2.0});
}

TEST(PositionTest, ConstructionPreservesZCoordinate)
{
    const Position position{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    EXPECT_EQ(position.z(), Coordinate{3.0});
}

TEST(PositionTest, NegativeCoordinatesArePreserved)
{
    const Position position{Coordinate{-1.0}, Coordinate{-2.0}, Coordinate{-3.0}};
    EXPECT_EQ(position.x(), Coordinate{-1.0});
    EXPECT_EQ(position.y(), Coordinate{-2.0});
    EXPECT_EQ(position.z(), Coordinate{-3.0});
}

TEST(PositionTest, MixedSignedCoordinatesAreSupported)
{
    const Position position{Coordinate{-1.0}, Coordinate{0.0}, Coordinate{1.0}};
    EXPECT_EQ(position.x(), Coordinate{-1.0});
    EXPECT_EQ(position.y(), Coordinate{0.0});
    EXPECT_EQ(position.z(), Coordinate{1.0});
}

TEST(PositionTest, ExplicitOriginIsRepresentable)
{
    const Position origin{Coordinate{0.0}, Coordinate{0.0}, Coordinate{0.0}};
    EXPECT_EQ(origin.x(), Coordinate{0.0});
    EXPECT_EQ(origin.y(), Coordinate{0.0});
    EXPECT_EQ(origin.z(), Coordinate{0.0});
}

TEST(PositionTest, IdenticalPositionsCompareEqual)
{
    const Position first{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    const Position second{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    EXPECT_TRUE(first == second);
    EXPECT_FALSE(first != second);
}

TEST(PositionTest, PositionsDifferingOnlyInXCompareUnequal)
{
    const Position first{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    const Position second{Coordinate{4.0}, Coordinate{2.0}, Coordinate{3.0}};
    EXPECT_FALSE(first == second);
    EXPECT_TRUE(first != second);
}

TEST(PositionTest, PositionsDifferingOnlyInYCompareUnequal)
{
    const Position first{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    const Position second{Coordinate{1.0}, Coordinate{4.0}, Coordinate{3.0}};
    EXPECT_FALSE(first == second);
    EXPECT_TRUE(first != second);
}

TEST(PositionTest, PositionsDifferingOnlyInZCompareUnequal)
{
    const Position first{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    const Position second{Coordinate{1.0}, Coordinate{2.0}, Coordinate{4.0}};
    EXPECT_FALSE(first == second);
    EXPECT_TRUE(first != second);
}

TEST(PositionTest, DistanceToSelfIsZero)
{
    const Position position{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    EXPECT_EQ(position.distance_to(position), Length{0.0});
}

TEST(PositionTest, DistanceAlongEachSingleAxis)
{
    const Position start{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    const Position along_x{Coordinate{6.0}, Coordinate{2.0}, Coordinate{3.0}};
    const Position along_y{Coordinate{1.0}, Coordinate{7.0}, Coordinate{3.0}};
    const Position along_z{Coordinate{1.0}, Coordinate{2.0}, Coordinate{8.0}};

    EXPECT_EQ(start.distance_to(along_x), Length{5.0});
    EXPECT_EQ(start.distance_to(along_y), Length{5.0});
    EXPECT_EQ(start.distance_to(along_z), Length{5.0});
}

TEST(PositionTest, DistanceInThreeDimensions)
{
    const Position first{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    const Position second{Coordinate{3.0}, Coordinate{5.0}, Coordinate{9.0}};

    // Axis differences 2, 3, and 6 give a distance of 7 meters.
    EXPECT_EQ(first.distance_to(second), Length{7.0});
}

TEST(PositionTest, DistanceSupportsNegativeCoordinates)
{
    const Position first{Coordinate{-1.0}, Coordinate{-2.0}, Coordinate{-3.0}};
    const Position second{Coordinate{1.0}, Coordinate{1.0}, Coordinate{3.0}};

    EXPECT_EQ(first.distance_to(second), Length{7.0});
}

TEST(PositionTest, DistanceIsSymmetric)
{
    const Position first{Coordinate{1.0}, Coordinate{2.0}, Coordinate{3.0}};
    const Position second{Coordinate{3.0}, Coordinate{5.0}, Coordinate{9.0}};

    const Length forward = first.distance_to(second);
    const Length reverse = second.distance_to(first);
    EXPECT_EQ(forward, reverse);
}

TEST(PositionTest, DistanceUnrepresentableAsLengthIsRejected)
{
    const double maximum = std::numeric_limits<double>::max();
    const Position first{Coordinate{-maximum}, Coordinate{0.0}, Coordinate{0.0}};
    const Position second{Coordinate{maximum}, Coordinate{0.0}, Coordinate{0.0}};

    // Both endpoints are valid, but their distance exceeds the finite Length range.
    EXPECT_THROW(static_cast<void>(first.distance_to(second)), std::invalid_argument);
}

} // namespace
} // namespace robot_core
