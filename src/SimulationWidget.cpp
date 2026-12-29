#include "SimulationWidget.h"

#include <QColor>
#include <QKeyEvent>
#include <QPainter>
#include <QPaintEvent>
#include <QRandomGenerator>
#include <QTimer>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <utility>
#include <vector>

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
constexpr int MINIMUM_RANDOM_POINT_HUE = 0;
constexpr int MAXIMUM_RANDOM_POINT_HUE = 359;
constexpr int RANDOM_POINT_SATURATION = 190;
constexpr int RANDOM_POINT_VALUE = 255;
constexpr int POINT_HALO_ALPHA = 35;

const QColor BACKGROUND_COLOR(8, 12, 24);
const QColor GRID_COLOR(36, 48, 68);
const QColor AXIS_COLOR(70, 83, 106);

std::vector<QColor> createPointColors(std::size_t pointCount)
{
    std::vector<QColor> colors;
    colors.reserve(pointCount);
    for (std::size_t index = 0; index < pointCount; ++index)
    {
        const int hue = QRandomGenerator::global()->bounded(
            MINIMUM_RANDOM_POINT_HUE, MAXIMUM_RANDOM_POINT_HUE + 1);
        colors.push_back(QColor::fromHsv(hue, RANDOM_POINT_SATURATION,
                                         RANDOM_POINT_VALUE));
    }
    return colors;
}

QColor createPointColor()
{
    const int hue = QRandomGenerator::global()->bounded(
        MINIMUM_RANDOM_POINT_HUE, MAXIMUM_RANDOM_POINT_HUE + 1);
    return QColor::fromHsv(hue, RANDOM_POINT_SATURATION, RANDOM_POINT_VALUE);
}
}

SimulationWidget::SimulationWidget(QWidget* parent)
    : QWidget(parent),
      simulation_(Simulation::defaultScenario()),
      pointColors_(createPointColors(simulation_.points().size())),
      timer_(new QTimer(this))
{
    setMinimumSize(MINIMUM_WIDGET_WIDTH, MINIMUM_WIDGET_HEIGHT);
    setAutoFillBackground(false);
    setFocusPolicy(Qt::StrongFocus);

    connect(timer_, &QTimer::timeout, this, [this] {
        simulation_.step(SIMULATION_TIME_STEP);
        update();
    });

    simulation_.setChangeCallback(
        [this](SimulationChangeType changeType, std::size_t index) {
            handleSimulationChange(changeType, index);
        });
}

Simulation& SimulationWidget::simulation()
{
    return simulation_;
}

const std::vector<MassPoint>& SimulationWidget::points() const
{
    return simulation_.points();
}

void SimulationWidget::setPoints(std::vector<MassPoint> points)
{
    simulation_.setPoints(std::move(points));
}

void SimulationWidget::setPoint(std::size_t index, const MassPoint& point)
{
    if (index >= simulation_.points().size())
    {
        return;
    }
    simulation_.setPoint(index, point);
}

void SimulationWidget::addPoint(const MassPoint& point)
{
    simulation_.addPoint(point);
}

void SimulationWidget::removePoint(std::size_t index)
{
    if (index >= simulation_.points().size())
    {
        return;
    }
    simulation_.removePoint(index);
}

void SimulationWidget::clearPoints()
{
    simulation_.clearPoints();
}

void SimulationWidget::handleSimulationChange(SimulationChangeType changeType,
                                              std::size_t index)
{
    switch (changeType)
    {
    case SimulationChangeType::PointsReplaced:
        pointColors_ = createPointColors(simulation_.points().size());
        break;
    case SimulationChangeType::PointAdded:
        if (index == pointColors_.size())
        {
            pointColors_.push_back(createPointColor());
        }
        else
        {
            pointColors_ = createPointColors(simulation_.points().size());
        }
        break;
    case SimulationChangeType::PointUpdated:
        break;
    case SimulationChangeType::PointRemoved:
        if (index < pointColors_.size())
        {
            pointColors_.erase(
                pointColors_.begin() + static_cast<std::ptrdiff_t>(index));
        }
        else
        {
            pointColors_ = createPointColors(simulation_.points().size());
        }
        break;
    case SimulationChangeType::PointsCleared:
        pointColors_.clear();
        break;
    }
    update();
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
        const double radius = radiusForMass(point.mass);
        const QColor& color = pointColors_[index];
        QColor haloColor = color;
        haloColor.setAlpha(POINT_HALO_ALPHA);

        painter.setPen(Qt::NoPen);
        painter.setBrush(haloColor);
        painter.drawEllipse(QPointF(point.position.x, point.position.y),
                            radius * HALO_RADIUS_SCALE, radius * HALO_RADIUS_SCALE);
        painter.setBrush(color);
        painter.drawEllipse(QPointF(point.position.x, point.position.y), radius, radius);
    }
}
