#include "SimulationWidget.h"

#include <QApplication>
#include <QKeyEvent>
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
    require(timer != nullptr, "The simulation timer should be owned by the widget.");
    require(!timer->isActive(), "The simulation should launch paused.");

    widget.show();
    QApplication::processEvents();

    QKeyEvent startEvent(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier);
    QApplication::sendEvent(&widget, &startEvent);
    require(timer->isActive(), "Space should start the simulation.");

    QKeyEvent pauseEvent(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier);
    QApplication::sendEvent(&widget, &pauseEvent);
    require(!timer->isActive(), "Space should pause a running simulation.");

    QKeyEvent resumeEvent(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier);
    QApplication::sendEvent(&widget, &resumeEvent);
    require(timer->isActive(), "Space should resume a paused simulation.");

    QKeyEvent closeEvent(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
    QApplication::sendEvent(&widget, &closeEvent);
    require(!widget.isVisible(), "Escape should close the widget.");
}
}

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    try
    {
        testStartupAndControls();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Simulation widget test failed: " << error.what() << '\n';
        return 1;
    }

    std::cout << "All simulation widget tests passed.\n";
    return 0;
}
