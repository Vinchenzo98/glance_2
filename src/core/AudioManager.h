#pragma once

#include <QObject>
#include <QString>
#include <memory>

namespace glance {

class AudioCapture;
class TranscriptionEngine;
class LLMClient;

enum class AppState {
    Idle,
    Recording,
    Transcribing,
    WaitingForLLM,
    Error
};

class AudioManager : public QObject {
    Q_OBJECT

public:
    explicit AudioManager(QObject* parent = nullptr);
    ~AudioManager();

    bool initialize();

    void startRecording();
    void stopRecording();

    AppState getState() const { return state_; }

    AudioCapture* getAudioCapture() { return audio_capture_.get(); }
    TranscriptionEngine* getTranscriptionEngine() { return transcription_engine_.get(); }
    LLMClient* getLLMClient() { return llm_client_.get(); }

signals:
    void stateChanged(AppState state);
    void transcriptionReady(QString text);
    void llmResponseReady(QString response);
    void errorOccurred(QString error);
    void audioLevelChanged(double level_db);

private slots:
    void onSilenceDetected();
    void onTranscriptionReady(QString text);
    void onTranscriptionError(QString error);
    void onLLMResponseReceived(QString response);
    void onLLMRequestFailed(QString error);
    void onAudioDataAvailable();

private:
    void setState(AppState state);
    void handleError(const QString& error);

    std::unique_ptr<AudioCapture> audio_capture_;
    std::unique_ptr<TranscriptionEngine> transcription_engine_;
    std::unique_ptr<LLMClient> llm_client_;

    AppState state_;
    QString current_transcription_;
};

} // namespace glance
