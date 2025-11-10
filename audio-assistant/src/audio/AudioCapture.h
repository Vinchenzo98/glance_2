#pragma once
#include <portaudio.h>
#include <vector>
#include <functional>
#include <atomic>
#include <memory>
#include <mutex>

namespace audio {

struct AudioConfig {
    int sampleRate = 48000;
    int channels = 1;
    int framesPerBuffer = 512;
    PaSampleFormat format = paInt16;
};

class AudioCapture {
public:
    using AudioCallback = std::function<void(const std::vector<int16_t>&, size_t)>;

    explicit AudioCapture(const AudioConfig& config = AudioConfig{});
    ~AudioCapture();

    bool initialize();
    bool start();
    bool stop();
    bool isCapturing() const { return isCapturing_; }

    void setCallback(AudioCallback callback);

    // Get device info
    static std::vector<std::string> getInputDevices();
    static int getDefaultInputDevice();

private:
    static int audioCallback(
        const void* inputBuffer,
        void* outputBuffer,
        unsigned long framesPerBuffer,
        const PaStreamCallbackTimeInfo* timeInfo,
        PaStreamCallbackFlags statusFlags,
        void* userData
    );

    AudioConfig config_;
    PaStream* stream_;
    std::atomic<bool> isCapturing_;
    AudioCallback callback_;
    std::mutex callbackMutex_;  // Protects callback_ from race conditions
};

} // namespace audio
