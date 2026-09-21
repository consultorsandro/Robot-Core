#include "robot_core/displacement.hpp"

#include <cmath>
#include <stdexcept>

namespace robot_core
{

Displacement::Displacement(double dx_meters, double dy_meters, double dz_meters)
    : dx_meters_(dx_meters),
      dy_meters_(dy_meters),
      dz_meters_(dz_meters)
{
    if (!std::isfinite(dx_meters) || !std::isfinite(dy_meters) ||
        !std::isfinite(dz_meters))
    {
        throw std::invalid_argument("Displacement components must be finite.");
    }
}

double Displacement::dx_meters() const noexcept
{
    return dx_meters_;
}

double Displacement::dy_meters() const noexcept
{
    return dy_meters_;
}

double Displacement::dz_meters() const noexcept
{
    return dz_meters_;
}

} // namespace robot_core
