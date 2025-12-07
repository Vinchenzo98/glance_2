#include "AudioManager.h"
#include "ConfigManager.h"
#include "../audio/AudioCapture.h"
#include "../transcription/TranscriptionEngine.h"
#include "../transcription/ModelLoader.h"
#include "../network/LLMClient.h"
#include "../utils/ErrorHandler.h"
#include <QMessageBox>
#include <spdlog/spdlog.h>

namespace glance {

AudioManager::AudioManager(QObject* parent)
    : QObject(parent)
    , state_(AppState::Idle) {

    spdlog::info("AudioManager created");
}

AudioManager::~AudioManager() {
    if (audio_capture_) {
        audio_capture_->stopRecording();
        audio_capture_->closeStream();
    }
    spdlog::info("AudioManager destroyed");
}

bool AudioManager::initialize() {
    spdlog::info("Initializing AudioManager...");

    try {
        // Create components
        audio_capture_ = std::make_unique<AudioCapture>();
        transcription_engine_ = std::make_unique<TranscriptionEngine>();
        llm_client_ = std::make_unique<LLMClient>();

        // Load configuration
        auto& config = ConfigManager::instance();
        transcription_engine_->setThreads(config.getWhisperThreads());
        llm_client_->setEndpoint(config.getLlmEndpoint());
        llm_client_->setTimeout(config.getLlmTimeout());

        // Update VAD settings
        audio_capture_->getVAD().setThreshold(config.getVadThreshold());
        audio_capture_->getVAD().setSilenceDuration(config.getSilenceDuration());

        // Load Whisper model
        QString model_path = config.getModelPath();
        if (!ModelLoader::modelExists(model_path)) {
            spdlog::warn("Model not found at: {}", model_path.toStdString());

            // Try to download model
            QString download_url = ModelLoader::getModelDownloadUrl();
            spdlog::info("Attempting to download model...");

            if (!ModelLoader::downloadModel(download_url, model_path)) {
                handleError("Failed to download Whisper model. Please download manually.");
                return false;
            }
        }

        if (!transcription_engine_->loadModel(model_path)) {
            handleError("Failed to load Whisper model");
            return false;
        }

        // Open audio stream
        int device_index = -1; // Use default device
        if (!audio_capture_->openStream(device_index, config.getSampleRate())) {
            handleError("Failed to open audio stream");
            return false;
        }

        // Connect signals
        connect(audio_capture_.get(), &AudioCapture::silenceDetected,
                this, &AudioManager::onSilenceDetected);
        connect(audio_capture_.get(), &AudioCapture::audioDataAvailable,
                this, &AudioManager::onAudioDataAvailable);
        connect(audio_capture_.get(), &AudioCapture::errorOccurred,
                this, &AudioManager::handleError);

        connect(transcription_engine_.get(), &TranscriptionEngine::transcriptionReady,
                this, &AudioManager::onTranscriptionReady);
        connect(transcription_engine_.get(), &TranscriptionEngine::transcriptionError,
                this, &AudioManager::onTranscriptionError);

        connect(llm_client_.get(), &LLMClient::responseReceived,
                this, &AudioManager::onLLMResponseReceived);
        connect(llm_client_.get(), &LLMClient::requestFailed,
                this, &AudioManager::onLLMRequestFailed);

        spdlog::info("AudioManager initialized successfully");
        setState(AppState::Idle);
        return true;

    } catch (const std::exception& e) {
        spdlog::error("Failed to initialize AudioManager: {}", e.what());
        handleError(QString("Initialization failed: %1").arg(e.what()));
        return false;
    }
}

void AudioManager::startRecording() {
    if (state_ != AppState::Idle) {
        spdlog::warn("Cannot start recording in state: {}", static_cast<int>(state_));
        return;
    }

    spdlog::info("Starting recording...");

    if (audio_capture_->startRecording()) {
        setState(AppState::Recording);
    } else {
        handleError("Failed to start recording");
    }
}

void AudioManager::stopRecording() {
    if (state_ != AppState::Recording) {
        spdlog::warn("Not currently recording");
        return;
    }

    spdlog::info("Stopping recording...");

    if (audio_capture_->stopRecording()) {
        setState(AppState::Idle);
    }
}

void AudioManager::onSilenceDetected() {
    if (state_ != AppState::Recording) {
        return;
    }

    spdlog::info("Silence detected, starting transcription...");

    // Get audio data from buffer
    auto audio_data = audio_capture_->getBuffer().getLatestSeconds(10.0);

    if (audio_data.empty()) {
        spdlog::warn("No audio data available for transcription");
        return;
    }

    setState(AppState::Transcribing);
    transcription_engine_->transcribeAsync(audio_data);
}

void AudioManager::onTranscriptionReady(QString text) {
    spdlog::info("Transcription ready: \"{}\"", text.toStdString());

    current_transcription_ = text;
    emit transcriptionReady(text);

    if (text.isEmpty()) {
        spdlog::warn("Transcription is empty, returning to recording");
        setState(AppState::Recording);
        return;
    }

    // Send to LLM
    setState(AppState::WaitingForLLM);
    llm_client_->sendRequestAsync(text);
}

void AudioManager::onTranscriptionError(QString error) {
    spdlog::error("Transcription error: {}", error.toStdString());
    handleError("Transcription failed: " + error);
    setState(AppState::Recording);
}

void AudioManager::onLLMResponseReceived(QString response) {
    spdlog::info("LLM response received: {} characters", response.length());

    emit llmResponseReady(response);
    setState(AppState::Recording);
}

void AudioManager::onLLMRequestFailed(QString error) {
    spdlog::error("LLM request failed: {}", error.toStdString());
    handleError("LLM request failed: " + error);
    setState(AppState::Recording);
}

void AudioManager::onAudioDataAvailable() {
    // Update audio level for visualization
    if (state_ == AppState::Recording) {
        double level = audio_capture_->getVAD().getCurrentLevel();
        emit audioLevelChanged(level);
    }
}

void AudioManager::setState(AppState state) {
    if (state_ != state) {
        state_ = state;
        spdlog::debug("State changed to: {}", static_cast<int>(state));
        emit stateChanged(state);
    }
}

void AudioManager::handleError(const QString& error) {
    spdlog::error("Error: {}", error.toStdString());
    setState(AppState::Error);
    emit errorOccurred(error);
}

} // namespace glance
