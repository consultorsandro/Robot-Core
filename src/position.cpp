#include "robot_core/position.hpp"

#include <cmath>

namespace robot_core
{

Position::Position(Coordinate x, Coordinate y, Coordinate z) noexcept
    : x_(x),
      y_(y),
      z_(z)
{
}

Coordinate Position::x() const noexcept
{
    return x_;
}

Coordinate Position::y() const noexcept
{
    return y_;
}

Coordinate Position::z() const noexcept
{
    return z_;
}

Length Position::distance_to(const Position& other) const
{
    const double dx = other.x_.meters() - x_.meters();
    const double dy = other.y_.meters() - y_.meters();
    const double dz = other.z_.meters() - z_.meters();

    return Length{std::hypot(dx, dy, dz)};
}

Displacement Position::displacement_to(const Position& other) const
{
    const double dx = other.x_.meters() - x_.meters();
    const double dy = other.y_.meters() - y_.meters();
    const double dz = other.z_.meters() - z_.meters();

    return Displacement{dx, dy, dz};
}

bool Position::operator==(const Position& other) const noexcept
{
    return x_ == other.x_ && y_ == other.y_ && z_ == other.z_;
}

bool Position::operator!=(const Position& other) const noexcept
{
    return !(*this == other);
}

} // namespace robot_core
