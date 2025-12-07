#include "VoiceActivityDetector.h"
#include <cmath>
#include <algorithm>
#include <spdlog/spdlog.h>

namespace glance {

VoiceActivityDetector::VoiceActivityDetector(double threshold_db,
                                             double silence_duration,
                                             int sample_rate)
    : threshold_db_(threshold_db)
    , silence_duration_(silence_duration)
    , sample_rate_(sample_rate)
    , is_speaking_(false)
    , silence_detected_(false)
    , current_level_db_(-60.0) {

    spdlog::debug("VoiceActivityDetector created - threshold: {} dB, silence duration: {} s",
                  threshold_db, silence_duration);
}

void VoiceActivityDetector::processAudio(const float* data, size_t num_samples) {
    double rms = calculateRMS(data, num_samples);
    current_level_db_ = rmsToDb(rms);

    auto now = std::chrono::steady_clock::now();

    if (current_level_db_ > threshold_db_) {
        // Speech detected
        if (!is_speaking_) {
            spdlog::debug("Speech started (level: {:.2f} dB)", current_level_db_);
            is_speaking_ = true;
        }
        last_speech_ = now;
        silence_detected_ = false;
    } else {
        // Below threshold
        if (is_speaking_) {
            auto silence_elapsed = std::chrono::duration<double>(now - last_speech_).count();

            if (silence_elapsed >= silence_duration_) {
                spdlog::debug("Silence detected after {:.2f} seconds", silence_elapsed);
                is_speaking_ = false;
                silence_detected_ = true;
            }
        }
    }
}

void VoiceActivityDetector::resetSilenceDetection() {
    silence_detected_ = false;
    is_speaking_ = false;
}

void VoiceActivityDetector::setThreshold(double threshold_db) {
    threshold_db_ = threshold_db;
    spdlog::debug("VAD threshold set to {} dB", threshold_db);
}

void VoiceActivityDetector::setSilenceDuration(double seconds) {
    silence_duration_ = seconds;
    spdlog::debug("VAD silence duration set to {} seconds", seconds);
}

double VoiceActivityDetector::calculateRMS(const float* data, size_t num_samples) {
    if (num_samples == 0) return 0.0;

    double sum = 0.0;
    for (size_t i = 0; i < num_samples; ++i) {
        sum += data[i] * data[i];
    }
    return std::sqrt(sum / num_samples);
}

double VoiceActivityDetector::rmsToDb(double rms) {
    if (rms < 1e-10) return -60.0; // Minimum dB level
    return 20.0 * std::log10(rms);
}

} // namespace glance
