#include "Simulation.h"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace
{
void validateMassPoint(const MassPoint& point)
{
    if (!std::isfinite(point.mass) || point.mass <= 0.0 ||
        !point.position.isFinite() || !point.velocity.isFinite())
    {
        throw std::invalid_argument(
            "Mass points must have a positive finite mass and finite state.");
    }
}
}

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
    setPoints(points_);
}

Simulation::Simulation(const Simulation& other)
    : points_(other.points_)
{
}

Simulation& Simulation::operator=(const Simulation& other)
{
    if (this != &other)
    {
        setPoints(other.points_);
    }
    return *this;
}

void Simulation::setPoints(std::vector<MassPoint> points)
{
    for (const MassPoint& point : points)
    {
        validateMassPoint(point);
    }
    points_ = std::move(points);
    notifyChange(SimulationChangeType::PointsReplaced);
}

void Simulation::setChangeCallback(ChangeCallback callback)
{
    changeCallback_ = std::move(callback);
}

void Simulation::addPoint(const MassPoint& point)
{
    validateMassPoint(point);
    points_.push_back(point);
    notifyChange(SimulationChangeType::PointAdded, points_.size() - 1);
}

void Simulation::setPoint(std::size_t index, const MassPoint& point)
{
    if (index >= points_.size())
    {
        throw std::out_of_range("The mass-point index is outside the simulation.");
    }
    validateMassPoint(point);
    points_[index] = point;
    notifyChange(SimulationChangeType::PointUpdated, index);
}

void Simulation::removePoint(std::size_t index)
{
    if (index >= points_.size())
    {
        throw std::out_of_range("The mass-point index is outside the simulation.");
    }
    points_.erase(points_.begin() + static_cast<std::ptrdiff_t>(index));
    notifyChange(SimulationChangeType::PointRemoved, index);
}

void Simulation::clearPoints()
{
    if (points_.empty())
    {
        return;
    }
    points_.clear();
    notifyChange(SimulationChangeType::PointsCleared);
}

void Simulation::notifyChange(SimulationChangeType changeType, std::size_t index)
{
    if (changeCallback_)
    {
        changeCallback_(changeType, index);
    }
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

    const double forceScale = GRAVITATIONAL_CONSTANT * first.mass * second.mass /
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
