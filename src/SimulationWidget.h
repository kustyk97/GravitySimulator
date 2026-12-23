#pragma once

#include "Simulation.h"

#include <QWidget>

class QTimer;
class QWidget;

class SimulationWidget final : public QWidget
{
public:
    explicit SimulationWidget(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    Simulation simulation_;
    QTimer* timer_;
    QWidget* menu_;
};
