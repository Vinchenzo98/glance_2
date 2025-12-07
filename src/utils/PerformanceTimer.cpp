#include "PerformanceTimer.h"
#include <spdlog/spdlog.h>

namespace glance {

PerformanceTimer::PerformanceTimer()
    : name_("Timer"), running_(false) {}

PerformanceTimer::PerformanceTimer(const std::string& name)
    : name_(name), running_(false) {}

void PerformanceTimer::start() {
    start_time_ = std::chrono::high_resolution_clock::now();
    running_ = true;
}

void PerformanceTimer::stop() {
    end_time_ = std::chrono::high_resolution_clock::now();
    running_ = false;
}

void PerformanceTimer::reset() {
    running_ = false;
}

double PerformanceTimer::elapsedMilliseconds() const {
    auto end = running_ ? std::chrono::high_resolution_clock::now() : end_time_;
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start_time_);
    return duration.count() / 1000.0;
}

double PerformanceTimer::elapsedSeconds() const {
    return elapsedMilliseconds() / 1000.0;
}

void PerformanceTimer::logElapsed() const {
    spdlog::info("[{}] Elapsed time: {:.2f} ms", name_, elapsedMilliseconds());
}

} // namespace glance
