#pragma once

#include <QString>
#include <cstddef>
#include <functional>
#include <vector>

struct Vector2
{
    double x = 0.0;
    double y = 0.0;

    Vector2 operator+(const Vector2& other) const;
    Vector2 operator-(const Vector2& other) const;
    Vector2 operator*(double scalar) const;
    Vector2 operator/(double scalar) const;
    Vector2& operator+=(const Vector2& other);
    bool isFinite() const;
};

struct MassPoint
{
    double mass;
    Vector2 position;
    Vector2 velocity;
    QString name = {};
};

enum class SimulationChangeType
{
    PointsReplaced,
    PointAdded,
    PointUpdated,
    PointRemoved,
    PointsCleared
};

class Simulation
{
public:
    using ChangeCallback = std::function<void(SimulationChangeType, std::size_t)>;

    static constexpr double GRAVITATIONAL_CONSTANT = 1.0;

    explicit Simulation(std::vector<MassPoint> points);
    Simulation(const Simulation& other);
    Simulation& operator=(const Simulation& other);
    static Simulation defaultScenario();

    void step(double timeStep);
    void setChangeCallback(ChangeCallback callback);
    void setPoints(std::vector<MassPoint> points);
    void addPoint(const MassPoint& point);
    void setPoint(std::size_t index, const MassPoint& point);
    void removePoint(std::size_t index);
    void clearPoints();
    const std::vector<MassPoint>& points() const;
    static Vector2 forceBetween(const MassPoint& first, const MassPoint& second);

private:
    std::vector<Vector2> accelerations() const;
    void notifyChange(SimulationChangeType changeType, std::size_t index = 0);

    std::vector<MassPoint> points_;
    ChangeCallback changeCallback_;
};
