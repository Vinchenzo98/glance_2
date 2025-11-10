#include "AudioObserver.h"
#include <iostream>
#include <chrono>
#include <algorithm>

namespace audio {

AudioObserver::AudioObserver()
    : config_(AudioConfig{}) {
    capture_ = std::make_unique<AudioCapture>(config_);
}

AudioObserver::~AudioObserver() {
    stop();
}

void AudioObserver::addListener(std::shared_ptr<IAudioListener> listener) {
    std::lock_guard<std::mutex> lock(listenersMutex_);
    listeners_.push_back(listener);
    std::cout << "[AudioObserver] Listener added. Total: "
              << listeners_.size() << std::endl;
}

void AudioObserver::removeListener(std::shared_ptr<IAudioListener> listener) {
    std::lock_guard<std::mutex> lock(listenersMutex_);
    listeners_.erase(
        std::remove(listeners_.begin(), listeners_.end(), listener),
        listeners_.end()
    );
    std::cout << "[AudioObserver] Listener removed. Total: "
              << listeners_.size() << std::endl;
}

bool AudioObserver::start() {
    if (!capture_->initialize()) {
        return false;
    }

    // Set callback to handle audio data
    capture_->setCallback(
        [this](const std::vector<int16_t>& data, size_t numSamples) {
            handleAudioData(data, numSamples);
        }
    );

    return capture_->start();
}

bool AudioObserver::stop() {
    return capture_->stop();
}

bool AudioObserver::isActive() const {
    return capture_->isCapturing();
}

void AudioObserver::setConfig(const AudioConfig& config) {
    config_ = config;
    capture_ = std::make_unique<AudioCapture>(config_);
}

void AudioObserver::handleAudioData(
    const std::vector<int16_t>& data,
    size_t numSamples
) {
    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()
    ).count();

    AudioChunk chunk{
        data,
        static_cast<size_t>(config_.sampleRate),
        static_cast<size_t>(config_.channels),
        static_cast<uint64_t>(timestamp)
    };

    notifyListeners(chunk);
}

void AudioObserver::notifyListeners(const AudioChunk& chunk) {
    std::lock_guard<std::mutex> lock(listenersMutex_);

    for (auto& listener : listeners_) {
        try {
            listener->onAudioData(chunk);
        } catch (const std::exception& e) {
            std::cerr << "[AudioObserver] Listener error: "
                      << e.what() << std::endl;
        }
    }
}

} // namespace audio
