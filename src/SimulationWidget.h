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
    static double radiusForMass(double mass);

protected:
    void paintEvent(QPaintEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    Simulation simulation_;
    std::vector<QColor> pointColors_;
    QTimer* timer_;
};
