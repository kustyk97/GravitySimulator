#include "Simulation.h"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

namespace
{
void requireNear(double actual, double expected, const std::string& message)
{
    const double tolerance = 1e-10 * (1.0 + std::abs(expected));
    if (std::abs(actual - expected) > tolerance)
    {
        throw std::runtime_error(message);
    }
}

void testNewtonianForce()
{
    const MassPoint first{2.0, {0.0, 0.0}, {0.0, 0.0}};
    const MassPoint second{3.0, {4.0, 0.0}, {0.0, 0.0}};
    const Vector2 force = Simulation::forceBetween(first, second);
    requireNear(force.x, 0.375, "Force should scale with both masses and inverse-square separation.");
    requireNear(force.y, 0.0, "Force should act along the line joining the points.");

    const MassPoint doubledMass{6.0, {4.0, 0.0}, {0.0, 0.0}};
    requireNear(Simulation::forceBetween(first, doubledMass).x, 0.75,
                "Doubling a mass should double the force.");

    const MassPoint doubledDistance{3.0, {8.0, 0.0}, {0.0, 0.0}};
    requireNear(Simulation::forceBetween(first, doubledDistance).x, 0.09375,
                "Doubling the separation should quarter the force.");
}

void testMotionAndCoincidentPoints()
{
    Simulation simulation({
        {10.0, {-5.0, 0.0}, {0.0, 0.0}},
        {10.0, {5.0, 0.0}, {0.0, 0.0}},
    });
    simulation.step(0.1);
    if (!(simulation.points()[0].position.x > -5.0 &&
          simulation.points()[1].position.x < 5.0))
    {
        throw std::runtime_error("Mass points should move toward one another under gravity.");
    }

    Simulation coincident({
        {1.0, {0.0, 0.0}, {1.0, 0.0}},
        {1.0, {0.0, 0.0}, {-1.0, 0.0}},
    });
    coincident.step(0.1);
    if (coincident.points().size() != 2 ||
        !(coincident.points()[0].position.x > coincident.points()[1].position.x))
    {
        throw std::runtime_error("Coincident points should not be merged or collision-resolved.");
    }
}

void testDefaultScenario()
{
    Simulation simulation = Simulation::defaultScenario();
    if (simulation.points().size() != 5)
    {
        throw std::runtime_error("The default scenario should contain two central and three lighter mass points.");
    }

    const auto& points = simulation.points();
    if (points[0].mass != points[1].mass || points[0].mass <= points[2].mass ||
        points[0].position.x != -points[1].position.x ||
        points[0].velocity.y != -points[1].velocity.y)
    {
        throw std::runtime_error("The two central masses should form a symmetric binary pair.");
    }

    for (std::size_t index = 2; index < points.size(); ++index)
    {
        if (points[index].mass >= points[0].mass)
        {
            throw std::runtime_error("The three orbiting mass points should be lighter than the central pair.");
        }
    }

    const Vector2 initialPosition = points[0].position;
    simulation.step(0.2);
    if (simulation.points()[0].position.x == initialPosition.x &&
        simulation.points()[0].position.y == initialPosition.y)
    {
        throw std::runtime_error("The default scenario should advance when stepped.");
    }
}

void testChangeCallbacksAreNotCopiedWithSimulationState()
{
    Simulation source({{1.0, {0.0, 0.0}, {0.0, 0.0}}});
    int sourceChangeCount = 0;
    source.setChangeCallback(
        [&sourceChangeCount](SimulationChangeType, std::size_t) {
            ++sourceChangeCount;
        });

    Simulation copy(source);
    copy.addPoint({2.0, {1.0, 0.0}, {0.0, 0.0}});
    if (sourceChangeCount != 0)
    {
        throw std::runtime_error("Copying a simulation must not copy its observer callback.");
    }

    source.addPoint({2.0, {1.0, 0.0}, {0.0, 0.0}});
    if (sourceChangeCount != 1)
    {
        throw std::runtime_error("The original simulation should retain its observer callback.");
    }

    Simulation assigned({{3.0, {0.0, 0.0}, {0.0, 0.0}}});
    int assignedChangeCount = 0;
    assigned.setChangeCallback(
        [&assignedChangeCount](SimulationChangeType, std::size_t) {
            ++assignedChangeCount;
        });
    assigned = source;
    if (assignedChangeCount != 1 ||
        assigned.points().size() != source.points().size())
    {
        throw std::runtime_error(
            "Copy assignment should preserve its observer while replacing point state.");
    }
}
}

int main()
{
    try
    {
        testNewtonianForce();
        testMotionAndCoincidentPoints();
        testDefaultScenario();
        testChangeCallbacksAreNotCopiedWithSimulationState();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Simulation test failed: " << error.what() << '\n';
        return 1;
    }

    std::cout << "All simulation tests passed.\n";
    return 0;
}
