#include "SimulationWidget.h"

#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);

    SimulationWidget window;
    window.setWindowTitle("Gravity Simulator");
    window.resize(1100, 800);
    window.show();
    window.setFocus();

    return application.exec();
}
