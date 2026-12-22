#include "SimulationWidget.h"

#include <QColor>
#include <QKeyEvent>
#include <QPainter>
#include <QPaintEvent>
#include <QTimer>

#include <algorithm>

SimulationWidget::SimulationWidget(QWidget* parent)
    : QWidget(parent),
      simulation_(Simulation::defaultScenario()),
      timer_(new QTimer(this))
{
    setMinimumSize(480, 360);
    setAutoFillBackground(false);
    setFocusPolicy(Qt::StrongFocus);
    connect(timer_, &QTimer::timeout, this, [this] {
        simulation_.step(0.2);
        update();
    });
}

void SimulationWidget::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Escape)
    {
        close();
        return;
    }

    if (event->key() == Qt::Key_Space)
    {
        if (timer_->isActive())
        {
            timer_->stop();
        }
        else
        {
            timer_->start(16);
        }
        return;
    }

    QWidget::keyPressEvent(event);
}

void SimulationWidget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), QColor(8, 12, 24));

    const double scale = std::min(width() / 900.0, height() / 700.0);
    painter.translate(width() * 0.5, height() * 0.5);
    painter.scale(scale, -scale);

    QPen gridPen(QColor(36, 48, 68));
    gridPen.setWidthF(0.7 / scale);
    painter.setPen(gridPen);
    for (int coordinate = -400; coordinate <= 400; coordinate += 50)
    {
        painter.drawLine(QPointF(coordinate, -350), QPointF(coordinate, 350));
    }
    for (int coordinate = -350; coordinate <= 350; coordinate += 50)
    {
        painter.drawLine(QPointF(-450, coordinate), QPointF(450, coordinate));
    }

    QPen axisPen(QColor(70, 83, 106));
    axisPen.setWidthF(1.0 / scale);
    painter.setPen(axisPen);
    painter.drawLine(QPointF(-450, 0), QPointF(450, 0));
    painter.drawLine(QPointF(0, -350), QPointF(0, 350));

    const auto& points = simulation_.points();
    for (std::size_t index = 0; index < points.size(); ++index)
    {
        const MassPoint& point = points[index];
        const bool centralMass = point.mass >= 1000.0;
        const double radius = centralMass ? 8.0 : 3.0 + std::log10(point.mass);
        const QColor color = centralMass ? QColor(255, 195, 92) : QColor(109, 211, 255);

        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(color.red(), color.green(), color.blue(), 35));
        painter.drawEllipse(QPointF(point.position.x, point.position.y), radius * 2.4, radius * 2.4);
        painter.setBrush(color);
        painter.drawEllipse(QPointF(point.position.x, point.position.y), radius, radius);
    }
}
