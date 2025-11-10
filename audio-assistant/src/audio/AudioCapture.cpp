#include "AudioCapture.h"
#include <iostream>
#include <cstring>

namespace audio {

AudioCapture::AudioCapture(const AudioConfig& config)
    : config_(config), stream_(nullptr), isCapturing_(false) {
}

AudioCapture::~AudioCapture() {
    stop();
    if (stream_) {
        Pa_CloseStream(stream_);
    }
    Pa_Terminate();
}

bool AudioCapture::initialize() {
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        std::cerr << "[AudioCapture] Failed to initialize: "
                  << Pa_GetErrorText(err) << std::endl;
        return false;
    }

    PaStreamParameters inputParams;
    inputParams.device = Pa_GetDefaultInputDevice();

    if (inputParams.device == paNoDevice) {
        std::cerr << "[AudioCapture] No input device found" << std::endl;
        return false;
    }

    inputParams.channelCount = config_.channels;
    inputParams.sampleFormat = config_.format;
    inputParams.suggestedLatency =
        Pa_GetDeviceInfo(inputParams.device)->defaultLowInputLatency;
    inputParams.hostApiSpecificStreamInfo = nullptr;

    err = Pa_OpenStream(
        &stream_,
        &inputParams,
        nullptr,  // No output
        config_.sampleRate,
        config_.framesPerBuffer,
        paClipOff,
        &AudioCapture::audioCallback,
        this
    );

    if (err != paNoError) {
        std::cerr << "[AudioCapture] Failed to open stream: "
                  << Pa_GetErrorText(err) << std::endl;
        return false;
    }

    std::cout << "[AudioCapture] Initialized successfully" << std::endl;
    return true;
}

bool AudioCapture::start() {
    if (!stream_) {
        std::cerr << "[AudioCapture] Stream not initialized" << std::endl;
        return false;
    }

    PaError err = Pa_StartStream(stream_);
    if (err != paNoError) {
        std::cerr << "[AudioCapture] Failed to start: "
                  << Pa_GetErrorText(err) << std::endl;
        return false;
    }

    isCapturing_ = true;
    std::cout << "[AudioCapture] Started capturing" << std::endl;
    return true;
}

bool AudioCapture::stop() {
    if (!stream_ || !isCapturing_) {
        return false;
    }

    isCapturing_ = false;
    PaError err = Pa_StopStream(stream_);

    if (err != paNoError) {
        std::cerr << "[AudioCapture] Failed to stop: "
                  << Pa_GetErrorText(err) << std::endl;
        return false;
    }

    std::cout << "[AudioCapture] Stopped capturing" << std::endl;
    return true;
}

void AudioCapture::setCallback(AudioCallback callback) {
    callback_ = std::move(callback);
}

int AudioCapture::audioCallback(
    const void* inputBuffer,
    void* outputBuffer,
    unsigned long framesPerBuffer,
    const PaStreamCallbackTimeInfo* timeInfo,
    PaStreamCallbackFlags statusFlags,
    void* userData
) {
    auto* self = static_cast<AudioCapture*>(userData);

    if (!self->callback_) {
        return paContinue;
    }

    const auto* buffer = static_cast<const int16_t*>(inputBuffer);
    size_t numSamples = framesPerBuffer * self->config_.channels;

    std::vector<int16_t> audioData(buffer, buffer + numSamples);

    // Call user callback
    self->callback_(audioData, numSamples);

    return paContinue;
}

std::vector<std::string> AudioCapture::getInputDevices() {
    std::vector<std::string> devices;

    Pa_Initialize();
    int numDevices = Pa_GetDeviceCount();

    for (int i = 0; i < numDevices; i++) {
        const PaDeviceInfo* deviceInfo = Pa_GetDeviceInfo(i);
        if (deviceInfo->maxInputChannels > 0) {
            devices.push_back(deviceInfo->name);
        }
    }

    Pa_Terminate();
    return devices;
}

int AudioCapture::getDefaultInputDevice() {
    Pa_Initialize();
    int device = Pa_GetDefaultInputDevice();
    Pa_Terminate();
    return device;
}

} // namespace audio
