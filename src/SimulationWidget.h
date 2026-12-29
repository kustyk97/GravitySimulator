#pragma once

#include "Simulation.h"

#include <QColor>
#include <QWidget>

#include <vector>

class QTimer;

class SimulationWidget final : public QWidget
{
public:
    explicit SimulationWidget(QWidget* parent = nullptr);
    void startSimulation();
    void toggleSimulation();
    Simulation& simulation();
    const std::vector<MassPoint>& points() const;
    void setPoints(std::vector<MassPoint> points);
    void setPoint(std::size_t index, const MassPoint& point);
    void addPoint(const MassPoint& point);
    void removePoint(std::size_t index);
    void clearPoints();
    static double radiusForMass(double mass);

protected:
    void paintEvent(QPaintEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    void handleSimulationChange(SimulationChangeType changeType, std::size_t index);

    Simulation simulation_;
    std::vector<QColor> pointColors_;
    QTimer* timer_;
};
