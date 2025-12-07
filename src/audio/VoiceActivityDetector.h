#pragma once

#include <vector>
#include <chrono>

namespace glance {

class VoiceActivityDetector {
public:
    explicit VoiceActivityDetector(double threshold_db = -40.0,
                                   double silence_duration = 1.5,
                                   int sample_rate = 16000);

    void processAudio(const float* data, size_t num_samples);

    bool isSpeaking() const { return is_speaking_; }
    bool silenceDetected() const { return silence_detected_; }
    void resetSilenceDetection();

    void setThreshold(double threshold_db);
    void setSilenceDuration(double seconds);

    double getCurrentLevel() const { return current_level_db_; }

private:
    double calculateRMS(const float* data, size_t num_samples);
    double rmsToDb(double rms);

    double threshold_db_;
    double silence_duration_;
    int sample_rate_;

    bool is_speaking_;
    bool silence_detected_;
    double current_level_db_;

    std::chrono::steady_clock::time_point silence_start_;
    std::chrono::steady_clock::time_point last_speech_;
};

} // namespace glance
