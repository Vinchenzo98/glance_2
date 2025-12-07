#include "ConfigManager.h"
#include <QStandardPaths>
#include <QDir>
#include <spdlog/spdlog.h>

namespace glance {

ConfigManager& ConfigManager::instance() {
    static ConfigManager instance;
    return instance;
}

ConfigManager::ConfigManager() {
    // Create settings directory if it doesn't exist
    QString configPath = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    QDir dir;
    if (!dir.exists(configPath)) {
        dir.mkpath(configPath);
    }

    settings_ = std::make_unique<QSettings>(
        configPath + "/glance.ini",
        QSettings::IniFormat
    );

    load();
    spdlog::info("ConfigManager initialized, config file: {}",
                 settings_->fileName().toStdString());
}

ConfigManager::~ConfigManager() {
    save();
}

QString ConfigManager::getAudioDevice() const {
    return settings_->value("Audio/Device", "").toString();
}

void ConfigManager::setAudioDevice(const QString& device) {
    settings_->setValue("Audio/Device", device);
}

int ConfigManager::getSampleRate() const {
    return settings_->value("Audio/SampleRate", DEFAULT_SAMPLE_RATE).toInt();
}

void ConfigManager::setSampleRate(int rate) {
    settings_->setValue("Audio/SampleRate", rate);
}

double ConfigManager::getVadThreshold() const {
    return settings_->value("VAD/Threshold", DEFAULT_VAD_THRESHOLD).toDouble();
}

void ConfigManager::setVadThreshold(double threshold) {
    settings_->setValue("VAD/Threshold", threshold);
}

double ConfigManager::getSilenceDuration() const {
    return settings_->value("VAD/SilenceDuration", DEFAULT_SILENCE_DURATION).toDouble();
}

void ConfigManager::setSilenceDuration(double seconds) {
    settings_->setValue("VAD/SilenceDuration", seconds);
}

QString ConfigManager::getModelPath() const {
    return settings_->value("Whisper/ModelPath", "models/ggml-base.en.bin").toString();
}

void ConfigManager::setModelPath(const QString& path) {
    settings_->setValue("Whisper/ModelPath", path);
}

int ConfigManager::getWhisperThreads() const {
    return settings_->value("Whisper/Threads", DEFAULT_WHISPER_THREADS).toInt();
}

void ConfigManager::setWhisperThreads(int threads) {
    settings_->setValue("Whisper/Threads", threads);
}

QString ConfigManager::getLlmEndpoint() const {
    return settings_->value("LLM/Endpoint", "http://0.0.0.0:8080/api/llm-text").toString();
}

void ConfigManager::setLlmEndpoint(const QString& endpoint) {
    settings_->setValue("LLM/Endpoint", endpoint);
}

int ConfigManager::getLlmTimeout() const {
    return settings_->value("LLM/Timeout", DEFAULT_LLM_TIMEOUT).toInt();
}

void ConfigManager::setLlmTimeout(int seconds) {
    settings_->setValue("LLM/Timeout", seconds);
}

bool ConfigManager::getAutoStart() const {
    return settings_->value("UI/AutoStart", false).toBool();
}

void ConfigManager::setAutoStart(bool enabled) {
    settings_->setValue("UI/AutoStart", enabled);
}

void ConfigManager::save() {
    settings_->sync();
    spdlog::debug("Configuration saved");
}

void ConfigManager::load() {
    settings_->sync();
    spdlog::debug("Configuration loaded");
}

} // namespace glance
