#include "AudioCapture.h"
#include "../utils/ErrorHandler.h"
#include <spdlog/spdlog.h>
#include <stdexcept>

namespace glance {

AudioCapture::AudioCapture(QObject* parent)
    : QObject(parent)
    , stream_(nullptr)
    , is_recording_(false)
    , sample_rate_(16000)
    , device_index_(-1)
    , pa_initialized_(false) {

    // Initialize PortAudio
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        std::string error_msg = std::string("Failed to initialize PortAudio: ") + Pa_GetErrorText(err);
        spdlog::error(error_msg);
        throw AudioException(error_msg);
    }

    pa_initialized_ = true;
    spdlog::info("PortAudio initialized successfully");

    // Create audio buffer and VAD
    audio_buffer_ = std::make_unique<AudioBuffer>(10, sample_rate_);
    vad_ = std::make_unique<VoiceActivityDetector>(-40.0, 1.5, sample_rate_);
}

AudioCapture::~AudioCapture() {
    closeStream();

    if (pa_initialized_) {
        Pa_Terminate();
        spdlog::info("PortAudio terminated");
    }
}

std::vector<AudioDeviceInfo> AudioCapture::enumerateDevices() {
    std::vector<AudioDeviceInfo> devices;

    int device_count = Pa_GetDeviceCount();
    if (device_count < 0) {
        spdlog::error("Failed to get device count: {}", Pa_GetErrorText(device_count));
        return devices;
    }

    spdlog::info("Found {} audio devices", device_count);

    for (int i = 0; i < device_count; ++i) {
        const PaDeviceInfo* device_info = Pa_GetDeviceInfo(i);
        if (device_info && device_info->maxInputChannels > 0) {
            AudioDeviceInfo info;
            info.index = i;
            info.name = device_info->name;
            info.max_input_channels = device_info->maxInputChannels;
            info.default_sample_rate = device_info->defaultSampleRate;

            devices.push_back(info);
            spdlog::debug("Device {}: {} ({} channels, {} Hz)",
                         i, info.name, info.max_input_channels, info.default_sample_rate);
        }
    }

    return devices;
}

bool AudioCapture::openStream(int device_index, int sample_rate) {
    if (stream_) {
        spdlog::warn("Stream already open, closing first");
        closeStream();
    }

    sample_rate_ = sample_rate;
    device_index_ = device_index;

    PaStreamParameters input_params;
    input_params.device = (device_index < 0) ? Pa_GetDefaultInputDevice() : device_index;

    if (input_params.device == paNoDevice) {
        spdlog::error("No default input device found");
        emit errorOccurred("No microphone found");
        return false;
    }

    const PaDeviceInfo* device_info = Pa_GetDeviceInfo(input_params.device);
    spdlog::info("Opening stream on device: {}", device_info->name);

    input_params.channelCount = 1; // Mono
    input_params.sampleFormat = paFloat32;
    input_params.suggestedLatency = device_info->defaultLowInputLatency;
    input_params.hostApiSpecificStreamInfo = nullptr;

    PaError err = Pa_OpenStream(
        &stream_,
        &input_params,
        nullptr, // No output
        sample_rate,
        512, // Frames per buffer (~32ms at 16kHz)
        paClipOff,
        &AudioCapture::audioCallback,
        this
    );

    if (err != paNoError) {
        std::string error_msg = std::string("Failed to open stream: ") + Pa_GetErrorText(err);
        spdlog::error(error_msg);
        emit errorOccurred(QString::fromStdString(error_msg));
        return false;
    }

    spdlog::info("Audio stream opened successfully");
    return true;
}

bool AudioCapture::closeStream() {
    if (!stream_) {
        return true;
    }

    if (is_recording_) {
        stopRecording();
    }

    PaError err = Pa_CloseStream(stream_);
    if (err != paNoError) {
        spdlog::error("Failed to close stream: {}", Pa_GetErrorText(err));
        return false;
    }

    stream_ = nullptr;
    spdlog::info("Audio stream closed");
    return true;
}

bool AudioCapture::startRecording() {
    if (!stream_) {
        spdlog::error("Cannot start recording: stream not open");
        emit errorOccurred("Audio stream not initialized");
        return false;
    }

    if (is_recording_) {
        spdlog::warn("Already recording");
        return true;
    }

    PaError err = Pa_StartStream(stream_);
    if (err != paNoError) {
        std::string error_msg = std::string("Failed to start stream: ") + Pa_GetErrorText(err);
        spdlog::error(error_msg);
        emit errorOccurred(QString::fromStdString(error_msg));
        return false;
    }

    is_recording_ = true;
    audio_buffer_->clear();
    vad_->resetSilenceDetection();

    spdlog::info("Recording started");
    emit recordingStarted();
    return true;
}

bool AudioCapture::stopRecording() {
    if (!is_recording_) {
        return true;
    }

    if (stream_) {
        PaError err = Pa_StopStream(stream_);
        if (err != paNoError) {
            spdlog::error("Failed to stop stream: {}", Pa_GetErrorText(err));
            return false;
        }
    }

    is_recording_ = false;
    spdlog::info("Recording stopped");
    emit recordingStopped();
    return true;
}

int AudioCapture::audioCallback(const void* input,
                                void* output,
                                unsigned long frame_count,
                                const PaStreamCallbackTimeInfo* time_info,
                                PaStreamCallbackFlags status_flags,
                                void* user_data) {
    (void)output;
    (void)time_info;

    auto* capture = static_cast<AudioCapture*>(user_data);

    if (status_flags & paInputOverflow) {
        spdlog::warn("Audio input overflow detected");
    }

    if (input && capture->is_recording_) {
        capture->processAudioData(static_cast<const float*>(input), frame_count);
    }

    return paContinue;
}

void AudioCapture::processAudioData(const float* input, unsigned long frame_count) {
    // Write to buffer
    audio_buffer_->write(input, frame_count);

    // Process VAD
    vad_->processAudio(input, frame_count);

    // Emit signals
    emit audioDataAvailable();

    if (vad_->silenceDetected()) {
        spdlog::debug("Silence detected signal emitted");
        emit silenceDetected();
        vad_->resetSilenceDetection();
    }
}

} // namespace glance
