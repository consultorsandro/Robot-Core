#include "robot_core/position.hpp"
#include "robot_core/length.hpp"

#include <gtest/gtest.h>

#include <cmath>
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

TEST(PositionTest, AdjacentCoordinatesCompareUnequal)
{
    const Position first{Coordinate{1.0}, Coordinate{0.0}, Coordinate{0.0}};
    const Position next{Coordinate{std::nextafter(1.0, 2.0)}, Coordinate{0.0}, Coordinate{0.0}};

    EXPECT_FALSE(first == next);
    EXPECT_NE(first, next);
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

TEST(PositionTest, FiniteDifferencesCanOverflowDistance)
{
    const double maximum = std::numeric_limits<double>::max();
    const Position origin{Coordinate{0.0}, Coordinate{0.0}, Coordinate{0.0}};
    const Position far{Coordinate{maximum}, Coordinate{maximum}, Coordinate{0.0}};

    EXPECT_THROW(static_cast<void>(origin.distance_to(far)), std::invalid_argument);
}

TEST(PositionTest, LargeRepresentableDistanceAvoidsIntermediateOverflow)
{
    // Scale a 3-4-5 triangle so the norm fits but the squared legs would not.
    const double scale = std::numeric_limits<double>::max() / 8.0;
    const Position origin{Coordinate{0.0}, Coordinate{0.0}, Coordinate{0.0}};
    const Position far{Coordinate{3.0 * scale}, Coordinate{4.0 * scale}, Coordinate{0.0}};

    EXPECT_DOUBLE_EQ(origin.distance_to(far).meters(), 5.0 * scale);
}

TEST(PositionTest, DisplacementToSelfIsZero)
{
    const Position position{Coordinate{-1.0}, Coordinate{2.0}, Coordinate{3.0}};
    const Displacement displacement = position.displacement_to(position);

    EXPECT_EQ(displacement.dx_meters(), 0.0);
    EXPECT_EQ(displacement.dy_meters(), 0.0);
    EXPECT_EQ(displacement.dz_meters(), 0.0);
}

TEST(PositionTest, DisplacementSupportsPositiveDifferences)
{
    const Position current{Coordinate{-1.0}, Coordinate{-2.0}, Coordinate{-3.0}};
    const Position target{Coordinate{1.0}, Coordinate{1.0}, Coordinate{3.0}};
    const Displacement displacement = current.displacement_to(target);

    EXPECT_EQ(displacement.dx_meters(), 2.0);
    EXPECT_EQ(displacement.dy_meters(), 3.0);
    EXPECT_EQ(displacement.dz_meters(), 6.0);
}

TEST(PositionTest, DisplacementSupportsNegativeDifferences)
{
    const Position current{Coordinate{1.0}, Coordinate{1.0}, Coordinate{3.0}};
    const Position target{Coordinate{-1.0}, Coordinate{-2.0}, Coordinate{-3.0}};
    const Displacement displacement = current.displacement_to(target);

    EXPECT_EQ(displacement.dx_meters(), -2.0);
    EXPECT_EQ(displacement.dy_meters(), -3.0);
    EXPECT_EQ(displacement.dz_meters(), -6.0);
}

TEST(PositionTest, DisplacementSupportsMixedSignedDifferences)
{
    const Position current{Coordinate{5.0}, Coordinate{2.0}, Coordinate{1.0}};
    const Position target{Coordinate{2.0}, Coordinate{6.0}, Coordinate{3.0}};
    const Displacement displacement = current.displacement_to(target);

    EXPECT_EQ(displacement.dx_meters(), -3.0);
    EXPECT_EQ(displacement.dy_meters(), 4.0);
    EXPECT_EQ(displacement.dz_meters(), 2.0);
}

TEST(PositionTest, ReversingDisplacementNegatesEachComponent)
{
    const Position first{Coordinate{5.0}, Coordinate{2.0}, Coordinate{1.0}};
    const Position second{Coordinate{2.0}, Coordinate{6.0}, Coordinate{3.0}};
    const Displacement forward = first.displacement_to(second);
    const Displacement reverse = second.displacement_to(first);

    EXPECT_EQ(reverse.dx_meters(), -forward.dx_meters());
    EXPECT_EQ(reverse.dy_meters(), -forward.dy_meters());
    EXPECT_EQ(reverse.dz_meters(), -forward.dz_meters());
}

TEST(PositionTest, DisplacementPreservesBothPositions)
{
    Position current{Coordinate{5.0}, Coordinate{2.0}, Coordinate{1.0}};
    Position target{Coordinate{2.0}, Coordinate{6.0}, Coordinate{3.0}};
    const Position original_current = current;
    const Position original_target = target;

    static_cast<void>(current.displacement_to(target));

    EXPECT_EQ(current, original_current);
    EXPECT_EQ(target, original_target);
}

TEST(PositionTest, DisplacementOverflowInAnyComponentIsRejected)
{
    const Coordinate minimum{std::numeric_limits<double>::lowest()};
    const Coordinate maximum{std::numeric_limits<double>::max()};
    const Coordinate zero{0.0};
    const Position negative[] = {
        Position{minimum, zero, zero},
        Position{zero, minimum, zero},
        Position{zero, zero, minimum}
    };
    const Position positive[] = {
        Position{maximum, zero, zero},
        Position{zero, maximum, zero},
        Position{zero, zero, maximum}
    };

    for (int axis = 0; axis < 3; ++axis)
    {
        SCOPED_TRACE(axis);
        // Valid endpoints overflow to positive or negative infinity on this axis.
        EXPECT_THROW(static_cast<void>(negative[axis].displacement_to(positive[axis])),
                     std::invalid_argument);
        EXPECT_THROW(static_cast<void>(positive[axis].displacement_to(negative[axis])),
                     std::invalid_argument);
    }
}

} // namespace
} // namespace robot_core
