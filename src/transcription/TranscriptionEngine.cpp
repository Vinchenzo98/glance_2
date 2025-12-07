#include "TranscriptionEngine.h"
#include "../utils/ErrorHandler.h"
#include "../utils/PerformanceTimer.h"
#include <QThreadPool>
#include <QRunnable>
#include <spdlog/spdlog.h>
#include <stdexcept>

namespace glance {

class TranscriptionTask : public QRunnable {
public:
    TranscriptionTask(TranscriptionEngine* engine,
                     std::vector<float> audio_data)
        : engine_(engine)
        , audio_data_(std::move(audio_data)) {}

    void run() override {
        engine_->performTranscription(std::move(audio_data_));
    }

private:
    TranscriptionEngine* engine_;
    std::vector<float> audio_data_;
};

TranscriptionEngine::TranscriptionEngine(QObject* parent)
    : QObject(parent)
    , ctx_(nullptr)
    , num_threads_(4)
    , language_("en")
    , is_transcribing_(false) {

    // Initialize default parameters
    params_ = whisper_full_default_params(WHISPER_SAMPLING_GREEDY);
    params_.print_realtime = false;
    params_.print_progress = false;
    params_.print_timestamps = false;
    params_.print_special = false;
    params_.translate = false;
    params_.language = "en";
    params_.n_threads = num_threads_;
    params_.offset_ms = 0;
    params_.no_context = true;
    params_.single_segment = false;

    spdlog::info("TranscriptionEngine initialized");
}

TranscriptionEngine::~TranscriptionEngine() {
    unloadModel();
}

bool TranscriptionEngine::loadModel(const QString& model_path) {
    if (ctx_) {
        spdlog::warn("Model already loaded, unloading first");
        unloadModel();
    }

    spdlog::info("Loading Whisper model: {}", model_path.toStdString());
    PerformanceTimer timer("Model Loading");
    timer.start();

    ctx_ = whisper_init_from_file(model_path.toStdString().c_str());

    timer.stop();

    if (!ctx_) {
        std::string error_msg = "Failed to load Whisper model: " + model_path.toStdString();
        spdlog::error(error_msg);
        emit transcriptionError(QString::fromStdString(error_msg));
        return false;
    }

    timer.logElapsed();
    spdlog::info("Whisper model loaded successfully");
    return true;
}

void TranscriptionEngine::unloadModel() {
    if (ctx_) {
        whisper_free(ctx_);
        ctx_ = nullptr;
        spdlog::info("Whisper model unloaded");
    }
}

void TranscriptionEngine::transcribeAsync(const std::vector<float>& audio_data) {
    if (!ctx_) {
        spdlog::error("Cannot transcribe: model not loaded");
        emit transcriptionError("Model not loaded");
        return;
    }

    if (is_transcribing_) {
        spdlog::warn("Transcription already in progress, skipping");
        return;
    }

    if (audio_data.empty()) {
        spdlog::warn("Audio data is empty, skipping transcription");
        return;
    }

    spdlog::info("Starting transcription of {} samples ({:.2f} seconds)",
                 audio_data.size(), audio_data.size() / 16000.0);

    is_transcribing_ = true;

    // Create and run transcription task
    auto* task = new TranscriptionTask(this, audio_data);
    task->setAutoDelete(true);
    QThreadPool::globalInstance()->start(task);
}

void TranscriptionEngine::performTranscription(std::vector<float> audio_data) {
    PerformanceTimer timer("Whisper Transcription");
    timer.start();

    // Update parameters
    params_.n_threads = num_threads_;
    params_.language = language_.c_str();

    // Run Whisper inference
    int result = whisper_full(ctx_, params_, audio_data.data(), audio_data.size());

    timer.stop();

    if (result != 0) {
        std::string error_msg = "Whisper transcription failed with code: " + std::to_string(result);
        spdlog::error(error_msg);
        emit transcriptionError(QString::fromStdString(error_msg));
        is_transcribing_ = false;
        return;
    }

    // Extract transcription text
    int n_segments = whisper_full_n_segments(ctx_);
    QString transcription;

    for (int i = 0; i < n_segments; ++i) {
        const char* text = whisper_full_get_segment_text(ctx_, i);
        transcription += QString::fromUtf8(text);
    }

    transcription = transcription.trimmed();

    timer.logElapsed();
    spdlog::info("Transcription completed: \"{}\"", transcription.toStdString());

    is_transcribing_ = false;
    emit transcriptionReady(transcription);
}

} // namespace glance
