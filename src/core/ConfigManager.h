#pragma once

#include <QString>
#include <QSettings>
#include <memory>
#include <string>

namespace glance {

class ConfigManager {
public:
    static ConfigManager& instance();

    // Audio settings
    QString getAudioDevice() const;
    void setAudioDevice(const QString& device);

    int getSampleRate() const;
    void setSampleRate(int rate);

    // VAD settings
    double getVadThreshold() const;
    void setVadThreshold(double threshold);

    double getSilenceDuration() const;
    void setSilenceDuration(double seconds);

    // Whisper settings
    QString getModelPath() const;
    void setModelPath(const QString& path);

    int getWhisperThreads() const;
    void setWhisperThreads(int threads);

    // LLM settings
    QString getLlmEndpoint() const;
    void setLlmEndpoint(const QString& endpoint);

    int getLlmTimeout() const;
    void setLlmTimeout(int seconds);

    // UI settings
    bool getAutoStart() const;
    void setAutoStart(bool enabled);

    // Save all settings
    void save();
    void load();

private:
    ConfigManager();
    ~ConfigManager();

    std::unique_ptr<QSettings> settings_;

    // Default values
    static constexpr int DEFAULT_SAMPLE_RATE = 16000;
    static constexpr double DEFAULT_VAD_THRESHOLD = -40.0;
    static constexpr double DEFAULT_SILENCE_DURATION = 1.5;
    static constexpr int DEFAULT_WHISPER_THREADS = 4;
    static constexpr int DEFAULT_LLM_TIMEOUT = 10;
};

} // namespace glance
