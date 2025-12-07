#include <QApplication>
#include <QMessageBox>
#include "ui/MainWindow.h"
#include "core/Logger.h"
#include "glance/Version.h"
#include <spdlog/spdlog.h>

int main(int argc, char *argv[]) {
    // Initialize Qt application
    QApplication app(argc, argv);
    app.setApplicationName("Glance AI Assistant");
    app.setApplicationVersion(glance::VERSION);
    app.setOrganizationName("Glance AI");

    // Initialize logger
    try {
        glance::Logger::initialize();
        spdlog::info("Glance AI Assistant v{} starting...", glance::VERSION);
        spdlog::info("Build date: {} {}", glance::BUILD_DATE, glance::BUILD_TIME);
    } catch (const std::exception& e) {
        QMessageBox::critical(nullptr, "Error",
            QString("Failed to initialize logger: %1").arg(e.what()));
        return 1;
    }

    // Create and show main window
    try {
        glance::MainWindow mainWindow;
        mainWindow.show();

        spdlog::info("Main window displayed successfully");
        return app.exec();
    } catch (const std::exception& e) {
        spdlog::error("Fatal error: {}", e.what());
        QMessageBox::critical(nullptr, "Fatal Error",
            QString("Application failed to start: %1").arg(e.what()));
        return 1;
    }
}
