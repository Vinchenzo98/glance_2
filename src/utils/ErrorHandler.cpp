#include "ErrorHandler.h"
#include <QMessageBox>
#include <spdlog/spdlog.h>

namespace glance {

QString ErrorHandler::formatError(const std::exception& e) {
    return QString::fromStdString(e.what());
}

void ErrorHandler::showError(const QString& title, const QString& message) {
    spdlog::error("Showing error dialog - {}: {}",
                  title.toStdString(), message.toStdString());
    QMessageBox::critical(nullptr, title, message);
}

void ErrorHandler::logError(const std::string& context, const std::exception& e) {
    spdlog::error("[{}] Exception: {}", context, e.what());
}

} // namespace glance
