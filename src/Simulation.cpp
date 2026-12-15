#include "Simulation.h"

#include <cmath>
#include <stdexcept>
#include <utility>

Vector2 Vector2::operator+(const Vector2& other) const
{
    return {x + other.x, y + other.y};
}

Vector2 Vector2::operator-(const Vector2& other) const
{
    return {x - other.x, y - other.y};
}

Vector2 Vector2::operator*(double scalar) const
{
    return {x * scalar, y * scalar};
}

Vector2 Vector2::operator/(double scalar) const
{
    return {x / scalar, y / scalar};
}

Vector2& Vector2::operator+=(const Vector2& other)
{
    x += other.x;
    y += other.y;
    return *this;
}

bool Vector2::isFinite() const
{
    return std::isfinite(x) && std::isfinite(y);
}

Simulation::Simulation(std::vector<MassPoint> points)
    : points_(std::move(points))
{
    for (const MassPoint& point : points_)
    {
        if (!std::isfinite(point.mass) || point.mass <= 0.0 ||
            !point.position.isFinite() || !point.velocity.isFinite())
        {
            throw std::invalid_argument("Mass points must have a positive finite mass and finite state.");
        }
    }
}

Simulation Simulation::defaultScenario()
{
    constexpr double centralMass = 80000.0;
    constexpr double binaryRadius = 30.0;
    constexpr double totalCentralMass = 2.0 * centralMass;
    const double binarySpeed = std::sqrt(
        gravitationalConstant * centralMass / (4.0 * binaryRadius));
    const auto orbitalSpeed = [](double radius) {
        return std::sqrt(gravitationalConstant * totalCentralMass / radius);
    };

    return Simulation({
        {centralMass, {-binaryRadius, 0.0}, {0.0, -binarySpeed}},
        {centralMass, {2*binaryRadius, 0.0}, {0.0, binarySpeed}},
        {14.0, {130.0, 0.0}, {0.0, orbitalSpeed(130.0)}},
        {20.0, {-225.0, 0.0}, {0.0, -orbitalSpeed(225.0)}},
        {18.0, {0.0, -320.0}, {orbitalSpeed(320.0), 0.0}},
    });
}

void Simulation::step(double timeStep)
{
    if (!std::isfinite(timeStep) || timeStep <= 0.0)
    {
        throw std::invalid_argument("The simulation time step must be positive and finite.");
    }

    const std::vector<Vector2> initialAccelerations = accelerations();
    for (std::size_t index = 0; index < points_.size(); ++index)
    {
        points_[index].velocity += initialAccelerations[index] * (timeStep * 0.5);
        points_[index].position += points_[index].velocity * timeStep;
    }

    const std::vector<Vector2> updatedAccelerations = accelerations();
    for (std::size_t index = 0; index < points_.size(); ++index)
    {
        points_[index].velocity += updatedAccelerations[index] * (timeStep * 0.5);
    }
}

const std::vector<MassPoint>& Simulation::points() const
{
    return points_;
}

Vector2 Simulation::forceBetween(const MassPoint& first, const MassPoint& second)
{
    const Vector2 displacement = second.position - first.position;
    const double distanceSquared = displacement.x * displacement.x +
                                  displacement.y * displacement.y;
    if (distanceSquared == 0.0)
    {
        return {};
    }

    const double forceScale = gravitationalConstant * first.mass * second.mass /
                              (distanceSquared * std::sqrt(distanceSquared));
    return displacement * forceScale;
}

std::vector<Vector2> Simulation::accelerations() const
{
    std::vector<Vector2> result(points_.size());
    for (std::size_t first = 0; first < points_.size(); ++first)
    {
        for (std::size_t second = first + 1; second < points_.size(); ++second)
        {
            const Vector2 force = forceBetween(points_[first], points_[second]);
            result[first] += force / points_[first].mass;
            result[second] += force * (-1.0 / points_[second].mass);
        }
    }
    return result;
}
