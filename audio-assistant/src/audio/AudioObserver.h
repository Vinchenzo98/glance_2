#pragma once
#include <vector>
#include <functional>
#include <mutex>
#include <memory>
#include "AudioCapture.h"

namespace audio {

struct AudioChunk {
    std::vector<int16_t> data;
    size_t sampleRate;
    size_t channels;
    uint64_t timestamp;
};

class IAudioListener {
public:
    virtual ~IAudioListener() = default;
    virtual void onAudioData(const AudioChunk& chunk) = 0;
};

class AudioObserver {
public:
    AudioObserver();
    ~AudioObserver();

    // Observer pattern methods
    void addListener(std::shared_ptr<IAudioListener> listener);
    void removeListener(std::shared_ptr<IAudioListener> listener);

    // Audio control
    bool start();
    bool stop();
    bool isActive() const;

    // Configuration
    void setConfig(const AudioConfig& config);
    AudioConfig getConfig() const { return config_; }

private:
    void notifyListeners(const AudioChunk& chunk);
    void handleAudioData(const std::vector<int16_t>& data, size_t numSamples);

    std::unique_ptr<AudioCapture> capture_;
    std::vector<std::shared_ptr<IAudioListener>> listeners_;
    std::mutex listenersMutex_;
    AudioConfig config_;
};

} // namespace audio
