#include "SimulationWidget.h"

#include <QApplication>
#include <QKeyEvent>
#include <QPushButton>
#include <QTimer>

#include <iostream>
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
    SimulationWidget widget;
    QTimer* timer = widget.findChild<QTimer*>();
    QPushButton* startButton = widget.findChild<QPushButton*>("startSimulationButton");
    QPushButton* dataButton = widget.findChild<QPushButton*>("simulationDataButton");
    QPushButton* loadButton = widget.findChild<QPushButton*>("loadSimulationButton");
    QPushButton* saveButton = widget.findChild<QPushButton*>("saveSimulationButton");
    QWidget* menu = widget.findChild<QWidget*>("mainMenu");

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

    widget.show();
    QApplication::processEvents();
    require(menu->isVisible(), "The main menu should be visible at startup.");
    require(dataButton->isVisible(), "The Simulation data control should be visible.");
    require(loadButton->isVisible(), "The Load simulation control should be visible.");
    require(saveButton->isVisible(), "The Save simulation control should be visible.");

    QKeyEvent startEvent(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier);
    QApplication::sendEvent(&widget, &startEvent);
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
    QApplication::sendEvent(&widget, &pauseEvent);
    require(!timer->isActive(), "Space should pause a running simulation after the menu is hidden.");

    QKeyEvent resumeEvent(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier);
    QApplication::sendEvent(&widget, &resumeEvent);
    require(timer->isActive(), "Space should resume a paused simulation after the menu is hidden.");

    QKeyEvent closeEvent(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
    QApplication::sendEvent(&widget, &closeEvent);
    require(!widget.isVisible(), "Escape should close the widget.");
}

void testCloseControl()
{
    SimulationWidget widget;
    QPushButton* closeButton = widget.findChild<QPushButton*>("closeAppButton");
    require(closeButton != nullptr, "The Close app control should be present.");
    require(closeButton->text() == "Close app", "The close control should have its semantic label.");

    widget.show();
    QApplication::processEvents();
    closeButton->click();
    require(!widget.isVisible(), "The Close app control should close the widget.");
}

void testEscapeClosesMenu()
{
    SimulationWidget widget;
    widget.show();
    QApplication::processEvents();

    QKeyEvent closeEvent(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
    QApplication::sendEvent(&widget, &closeEvent);
    require(!widget.isVisible(), "Escape should close the widget while the main menu is visible.");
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
    }
    catch (const std::exception& error)
    {
        std::cerr << "Simulation widget test failed: " << error.what() << '\n';
        return 1;
    }

    std::cout << "All simulation widget tests passed.\n";
    return 0;
}
