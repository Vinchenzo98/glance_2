#pragma once

#include <QObject>
#include <QString>
#include <vector>
#include <memory>
#include <atomic>
#include "whisper.h"

namespace glance {

class TranscriptionEngine : public QObject {
    Q_OBJECT

public:
    explicit TranscriptionEngine(QObject* parent = nullptr);
    ~TranscriptionEngine();

    bool loadModel(const QString& model_path);
    void unloadModel();
    bool isModelLoaded() const { return ctx_ != nullptr; }

    void transcribeAsync(const std::vector<float>& audio_data);

    void setThreads(int threads) { num_threads_ = threads; }
    void setLanguage(const std::string& lang) { language_ = lang; }

signals:
    void transcriptionReady(QString text);
    void transcriptionError(QString error);
    void transcriptionProgress(int progress);

private:
    void performTranscription(std::vector<float> audio_data);

    whisper_context* ctx_;
    whisper_full_params params_;

    int num_threads_;
    std::string language_;
    std::atomic<bool> is_transcribing_;
};

} // namespace glance
