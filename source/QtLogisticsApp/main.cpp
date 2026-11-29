#include "MainWindow.h"
#include "LegacyBridge.h"

#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setApplicationName("Z2A Logistics Management System");
    app.setOrganizationName("Z2A Logistics");

    QString storageError;
    if (!loadLogisticsData(storageError))
    {
        QMessageBox::warning(nullptr, "Saved Data Not Loaded",
                             storageError + "\n\nThe app will continue with an empty session. "
                                            "The saved file is preserved, and new changes cannot be saved until it is repaired or removed.");
    }

    MainWindow window;
    window.show();

    return app.exec();
}
