#pragma once

#include "AudioBuffer.h"
#include "VoiceActivityDetector.h"
#include <portaudio.h>
#include <QObject>
#include <memory>
#include <vector>
#include <string>
#include <atomic>

namespace glance {

struct AudioDeviceInfo {
    int index;
    std::string name;
    int max_input_channels;
    double default_sample_rate;
};

class AudioCapture : public QObject {
    Q_OBJECT

public:
    explicit AudioCapture(QObject* parent = nullptr);
    ~AudioCapture();

    std::vector<AudioDeviceInfo> enumerateDevices();
    bool openStream(int device_index = -1, int sample_rate = 16000);
    bool closeStream();

    bool startRecording();
    bool stopRecording();

    bool isRecording() const { return is_recording_; }

    AudioBuffer& getBuffer() { return *audio_buffer_; }
    VoiceActivityDetector& getVAD() { return *vad_; }

signals:
    void audioDataAvailable();
    void silenceDetected();
    void recordingStarted();
    void recordingStopped();
    void errorOccurred(QString error);

private:
    static int audioCallback(const void* input,
                           void* output,
                           unsigned long frame_count,
                           const PaStreamCallbackTimeInfo* time_info,
                           PaStreamCallbackFlags status_flags,
                           void* user_data);

    void processAudioData(const float* input, unsigned long frame_count);

    PaStream* stream_;
    std::unique_ptr<AudioBuffer> audio_buffer_;
    std::unique_ptr<VoiceActivityDetector> vad_;

    std::atomic<bool> is_recording_;
    int sample_rate_;
    int device_index_;

    bool pa_initialized_;
};

} // namespace glance
