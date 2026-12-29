#pragma once

#include <QString>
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

class Simulation
{
public:
    static constexpr double GRAVITATIONAL_CONSTANT = 1.0;

    explicit Simulation(std::vector<MassPoint> points);
    static Simulation defaultScenario();

    void step(double timeStep);
    void setPoints(std::vector<MassPoint> points);
    const std::vector<MassPoint>& points() const;
    static Vector2 forceBetween(const MassPoint& first, const MassPoint& second);

private:
    std::vector<Vector2> accelerations() const;

    std::vector<MassPoint> points_;
};
