#include "SimulationWidget.h"

#include <QColor>
#include <QKeyEvent>
#include <QPainter>
#include <QPaintEvent>
#include <QTimer>

#include <algorithm>
#include <cmath>

namespace
{
constexpr int MINIMUM_WIDGET_WIDTH = 480;
constexpr int MINIMUM_WIDGET_HEIGHT = 360;
constexpr int TIMER_INTERVAL_MILLISECONDS = 16;
constexpr double SIMULATION_TIME_STEP = 0.2;
constexpr double SCENE_WIDTH = 900.0;
constexpr double SCENE_HEIGHT = 700.0;
constexpr double HORIZONTAL_GRID_LIMIT = 450.0;
constexpr double VERTICAL_GRID_LIMIT = 350.0;
constexpr double GRID_COORDINATE_LIMIT_X = 400.0;
constexpr double GRID_COORDINATE_LIMIT_Y = 350.0;
constexpr double GRID_SPACING = 50.0;
constexpr double GRID_PEN_WIDTH = 0.7;
constexpr double AXIS_PEN_WIDTH = 1.0;
constexpr double CENTRAL_MASS_THRESHOLD = 1000.0;
constexpr double CENTRAL_POINT_RADIUS = 8.0;
constexpr double SMALL_POINT_RADIUS_BASE = 3.0;
constexpr double MINIMUM_POINT_RADIUS = 0.25;
constexpr double HALO_RADIUS_SCALE = 2.4;
constexpr double VIEW_CENTER_FACTOR = 0.5;

const QColor BACKGROUND_COLOR(8, 12, 24);
const QColor GRID_COLOR(36, 48, 68);
const QColor AXIS_COLOR(70, 83, 106);
const QColor CENTRAL_POINT_COLOR(255, 195, 92);
const QColor SMALL_POINT_COLOR(109, 211, 255);
const QColor CENTRAL_POINT_HALO_COLOR(255, 195, 92, 35);
const QColor SMALL_POINT_HALO_COLOR(109, 211, 255, 35);
}

SimulationWidget::SimulationWidget(QWidget* parent)
    : QWidget(parent),
      simulation_(Simulation::defaultScenario()),
      timer_(new QTimer(this))
{
    setMinimumSize(MINIMUM_WIDGET_WIDTH, MINIMUM_WIDGET_HEIGHT);
    setAutoFillBackground(false);
    setFocusPolicy(Qt::StrongFocus);

    connect(timer_, &QTimer::timeout, this, [this] {
        simulation_.step(SIMULATION_TIME_STEP);
        update();
    });
}

void SimulationWidget::startSimulation()
{
    timer_->start(TIMER_INTERVAL_MILLISECONDS);
}

void SimulationWidget::toggleSimulation()
{
    if (timer_->isActive())
    {
        timer_->stop();
    }
    else
    {
        timer_->start(TIMER_INTERVAL_MILLISECONDS);
    }
}

double SimulationWidget::radiusForMass(double mass)
{
    if (!std::isfinite(mass) || mass <= 0.0)
    {
        return MINIMUM_POINT_RADIUS;
    }
    if (mass >= CENTRAL_MASS_THRESHOLD)
    {
        return CENTRAL_POINT_RADIUS;
    }
    return std::max(MINIMUM_POINT_RADIUS, SMALL_POINT_RADIUS_BASE + std::log10(mass));
}

void SimulationWidget::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Space)
    {
        toggleSimulation();
        event->accept();
        return;
    }

    QWidget::keyPressEvent(event);
}

void SimulationWidget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), BACKGROUND_COLOR);

    const double scale = std::min(width() / SCENE_WIDTH, height() / SCENE_HEIGHT);
    painter.translate(width() * VIEW_CENTER_FACTOR, height() * VIEW_CENTER_FACTOR);
    painter.scale(scale, -scale);

    QPen gridPen(GRID_COLOR);
    gridPen.setWidthF(GRID_PEN_WIDTH / scale);
    painter.setPen(gridPen);
    for (int coordinate = -static_cast<int>(GRID_COORDINATE_LIMIT_X);
         coordinate <= static_cast<int>(GRID_COORDINATE_LIMIT_X);
         coordinate += static_cast<int>(GRID_SPACING))
    {
        painter.drawLine(QPointF(coordinate, -GRID_COORDINATE_LIMIT_Y),
                         QPointF(coordinate, GRID_COORDINATE_LIMIT_Y));
    }
    for (int coordinate = -static_cast<int>(GRID_COORDINATE_LIMIT_Y);
         coordinate <= static_cast<int>(GRID_COORDINATE_LIMIT_Y);
         coordinate += static_cast<int>(GRID_SPACING))
    {
        painter.drawLine(QPointF(-HORIZONTAL_GRID_LIMIT, coordinate),
                         QPointF(HORIZONTAL_GRID_LIMIT, coordinate));
    }

    QPen axisPen(AXIS_COLOR);
    axisPen.setWidthF(AXIS_PEN_WIDTH / scale);
    painter.setPen(axisPen);
    painter.drawLine(QPointF(-HORIZONTAL_GRID_LIMIT, 0), QPointF(HORIZONTAL_GRID_LIMIT, 0));
    painter.drawLine(QPointF(0, -VERTICAL_GRID_LIMIT), QPointF(0, VERTICAL_GRID_LIMIT));

    const auto& points = simulation_.points();
    for (std::size_t index = 0; index < points.size(); ++index)
    {
        const MassPoint& point = points[index];
        const bool centralMassPoint = point.mass >= CENTRAL_MASS_THRESHOLD;
        const double radius = radiusForMass(point.mass);
        const QColor& color = centralMassPoint ? CENTRAL_POINT_COLOR : SMALL_POINT_COLOR;
        const QColor& haloColor =
            centralMassPoint ? CENTRAL_POINT_HALO_COLOR : SMALL_POINT_HALO_COLOR;

        painter.setPen(Qt::NoPen);
        painter.setBrush(haloColor);
        painter.drawEllipse(QPointF(point.position.x, point.position.y),
                            radius * HALO_RADIUS_SCALE, radius * HALO_RADIUS_SCALE);
        painter.setBrush(color);
        painter.drawEllipse(QPointF(point.position.x, point.position.y), radius, radius);
    }
}
