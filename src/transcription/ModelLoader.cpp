#include "ModelLoader.h"
#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QEventLoop>
#include <QCoreApplication>
#include <spdlog/spdlog.h>

namespace glance {

bool ModelLoader::modelExists(const QString& path) {
    QFileInfo file_info(path);
    bool exists = file_info.exists() && file_info.isFile();

    if (exists) {
        spdlog::info("Model file found: {} ({} MB)",
                     path.toStdString(),
                     file_info.size() / (1024.0 * 1024.0));
    } else {
        spdlog::warn("Model file not found: {}", path.toStdString());
    }

    return exists;
}

bool ModelLoader::downloadModel(const QString& url, const QString& destination) {
    spdlog::info("Downloading model from {} to {}", url.toStdString(), destination.toStdString());

    // Create directory if it doesn't exist
    QFileInfo file_info(destination);
    QDir dir = file_info.dir();
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    QNetworkAccessManager manager;
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "Glance/0.1.0");

    QNetworkReply* reply = manager.get(request);
    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);

    // Show progress
    QObject::connect(reply, &QNetworkReply::downloadProgress,
                    [](qint64 received, qint64 total) {
        if (total > 0) {
            spdlog::info("Download progress: {:.1f}%", (received * 100.0) / total);
        }
    });

    loop.exec();

    if (reply->error() != QNetworkReply::NoError) {
        spdlog::error("Download failed: {}", reply->errorString().toStdString());
        reply->deleteLater();
        return false;
    }

    // Write to file
    QFile file(destination);
    if (!file.open(QIODevice::WriteOnly)) {
        spdlog::error("Failed to open file for writing: {}", destination.toStdString());
        reply->deleteLater();
        return false;
    }

    file.write(reply->readAll());
    file.close();
    reply->deleteLater();

    spdlog::info("Model downloaded successfully");
    return true;
}

bool ModelLoader::verifyModel(const QString& path, size_t expected_size) {
    QFileInfo file_info(path);

    if (!file_info.exists()) {
        spdlog::error("Model file does not exist: {}", path.toStdString());
        return false;
    }

    size_t file_size = file_info.size();
    size_t tolerance = 1024 * 1024; // 1MB tolerance

    if (file_size < expected_size - tolerance || file_size > expected_size + tolerance) {
        spdlog::warn("Model file size mismatch: {} bytes (expected ~{} bytes)",
                     file_size, expected_size);
        return false;
    }

    spdlog::info("Model file verified: {} bytes", file_size);
    return true;
}

QString ModelLoader::getDefaultModelPath() {
    return QString("models/%1").arg(DEFAULT_MODEL_FILENAME);
}

QString ModelLoader::getModelDownloadUrl() {
    return QString(DEFAULT_MODEL_URL);
}

} // namespace glance
