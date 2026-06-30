#include <QApplication>
#include "mainwindow.h"

/**
 * @brief Application entry point
 *
 * Professional Qt Widgets + QML hybrid application:
 * - QApplication (not QGuiApplication) for full widget support
 * - MainWindow loads .ui file with QStackedWidget
 * - QQuickWidget (promoted) loads QML map view
 * - C++ models exposed to QML via QQmlContext
 */
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Application metadata
//    app.setOrganizationName("DTARANG");
    app.setApplicationName("METS Dry Run Simulation");
    app.setApplicationVersion("1.0.0");

    // Create and show main window
    MainWindow window;
    window.showMaximized();

    return app.exec();
}
