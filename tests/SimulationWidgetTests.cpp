#include "MainWindow.h"
#include "SimulationWidget.h"

#include <QApplication>
#include <QImage>
#include <QKeyEvent>
#include <QPushButton>
#include <QTimer>

#include <iostream>
#include <limits>
#include <stdexcept>

namespace
{
void require(bool condition, const char* message)
{
    if (!condition)
    {
        throw std::runtime_error(message);
    }
}

void testStartupAndControls()
{
    MainWindow window;
    SimulationWidget* simulation = window.simulationWidget();
    require(simulation != nullptr, "The main window should contain the simulation widget.");
    QTimer* timer = simulation->findChild<QTimer*>();
    QPushButton* startButton = window.findChild<QPushButton*>("startSimulationButton");
    QPushButton* dataButton = window.findChild<QPushButton*>("simulationDataButton");
    QPushButton* loadButton = window.findChild<QPushButton*>("loadSimulationButton");
    QPushButton* saveButton = window.findChild<QPushButton*>("saveSimulationButton");
    QWidget* menu = window.mainMenu();

    require(timer != nullptr, "The simulation timer should be owned by the widget.");
    require(menu != nullptr, "The main menu should be created.");
    require(startButton != nullptr, "The Start simulation control should be present.");
    require(dataButton != nullptr, "The Simulation data control should be present.");
    require(loadButton != nullptr, "The Load simulation control should be present.");
    require(saveButton != nullptr, "The Save simulation control should be present.");
    require(startButton->text() == "Start simulation", "The start control should have its semantic label.");
    require(dataButton->text() == "Simulation data", "The data control should have its semantic label.");
    require(loadButton->text() == "Load simulation", "The load control should have its semantic label.");
    require(saveButton->text() == "Save simulation", "The save control should have its semantic label.");
    require(!timer->isActive(), "The simulation should launch paused.");

    window.show();
    QApplication::processEvents();
    require(menu->isVisible(), "The main menu should be visible at startup.");
    require(dataButton->isVisible(), "The Simulation data control should be visible.");
    require(loadButton->isVisible(), "The Load simulation control should be visible.");
    require(saveButton->isVisible(), "The Save simulation control should be visible.");

    QKeyEvent startEvent(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier);
    QApplication::sendEvent(simulation, &startEvent);
    require(!timer->isActive(), "Space should not start the simulation while the menu is visible.");

    dataButton->click();
    loadButton->click();
    saveButton->click();
    require(menu->isVisible(), "The data, load, and save controls should remain inert.");
    require(!timer->isActive(), "The inert menu controls should not start the simulation.");

    startButton->click();
    require(timer->isActive(), "The Start simulation control should start the simulation.");
    require(!menu->isVisible(), "Starting the simulation should hide the main menu.");

    QKeyEvent pauseEvent(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier);
    QApplication::sendEvent(simulation, &pauseEvent);
    require(!timer->isActive(), "Space should pause a running simulation after the menu is hidden.");

    QKeyEvent resumeEvent(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier);
    QApplication::sendEvent(simulation, &resumeEvent);
    require(timer->isActive(), "Space should resume a paused simulation after the menu is hidden.");

    QKeyEvent closeEvent(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
    QApplication::sendEvent(simulation, &closeEvent);
    require(!window.isVisible(), "Escape should close the application.");
}

void testCloseControl()
{
    MainWindow window;
    QPushButton* closeButton = window.findChild<QPushButton*>("closeAppButton");
    require(closeButton != nullptr, "The Close app control should be present.");
    require(closeButton->text() == "Close app", "The close control should have its semantic label.");

    window.show();
    QApplication::processEvents();
    closeButton->click();
    require(!window.isVisible(), "The Close app control should close the application.");
}

void testEscapeClosesMenu()
{
    MainWindow window;
    SimulationWidget* simulation = window.simulationWidget();
    window.show();
    QApplication::processEvents();

    QKeyEvent closeEvent(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
    QApplication::sendEvent(simulation, &closeEvent);
    require(!window.isVisible(), "Escape should close the application while the main menu is visible.");
}

void testSimulationWidgetDoesNotOwnMenu()
{
    SimulationWidget widget;
    QWidget* menu = widget.findChild<QWidget*>("mainMenu");
    require(menu == nullptr, "SimulationWidget should not construct or own the main menu.");
}

void testPositiveMassRenderingRadii()
{
    require(SimulationWidget::radiusForMass(std::numeric_limits<double>::denorm_min()) > 0.0,
            "The smallest positive finite mass should have a positive rendering radius.");
    require(SimulationWidget::radiusForMass(1.0) > 0.0,
            "An ordinary positive mass should have a positive rendering radius.");
    require(SimulationWidget::radiusForMass(std::numeric_limits<double>::max()) > 0.0,
            "The largest finite mass should have a positive rendering radius.");
    require(SimulationWidget::radiusForMass(1.0) < SimulationWidget::radiusForMass(10.0) &&
                SimulationWidget::radiusForMass(10.0) < SimulationWidget::radiusForMass(100.0),
            "Increasing mass should increase the rendering radius.");
}

QImage renderWidget(SimulationWidget& widget)
{
    QImage image(widget.size(), QImage::Format_ARGB32);
    image.fill(Qt::transparent);
    widget.render(&image);
    return image;
}

void testRandomPointColorsRemainStableAcrossFrames()
{
    SimulationWidget firstWidget;
    firstWidget.resize(900, 700);
    const QImage firstFrame = renderWidget(firstWidget);
    const QImage repeatedFrame = renderWidget(firstWidget);
    require(firstFrame == repeatedFrame,
            "A mass point's randomly assigned color should remain stable across repaints.");

    SimulationWidget secondWidget;
    secondWidget.resize(900, 700);
    require(firstFrame != renderWidget(secondWidget),
            "Newly initialized widgets should receive independently randomized point colors.");
}
}

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    try
    {
        testStartupAndControls();
        testCloseControl();
        testEscapeClosesMenu();
        testSimulationWidgetDoesNotOwnMenu();
        testPositiveMassRenderingRadii();
        testRandomPointColorsRemainStableAcrossFrames();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Simulation widget test failed: " << error.what() << '\n';
        return 1;
    }

    std::cout << "All simulation widget tests passed.\n";
    return 0;
}
