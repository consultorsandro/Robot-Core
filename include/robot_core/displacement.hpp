#pragma once

namespace robot_core
{

// A signed Cartesian difference between positions in the same fixed World Frame.
// Components are finite and expressed in meters.
class Displacement
{
public:
    // Throws std::invalid_argument if any component is non-finite.
    Displacement(double dx_meters, double dy_meters, double dz_meters);

    [[nodiscard]] double dx_meters() const noexcept;
    [[nodiscard]] double dy_meters() const noexcept;
    [[nodiscard]] double dz_meters() const noexcept;

private:
    double dx_meters_;
    double dy_meters_;
    double dz_meters_;
};

} // namespace robot_core
