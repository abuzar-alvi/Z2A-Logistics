#include "MainWindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setApplicationName("Z2A Logistics Management System");
    app.setOrganizationName("Z2A Logistics");

    MainWindow window;
    window.show();

    return app.exec();
}
