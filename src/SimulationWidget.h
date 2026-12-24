#pragma once

#include "Simulation.h"

#include <QWidget>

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
    QTimer* timer_;
};
