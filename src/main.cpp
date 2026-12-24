#include "MainWindow.h"

#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);

    MainWindow window;
    window.show();
    window.setFocus();

    return application.exec();
}
