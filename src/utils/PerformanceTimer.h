#pragma once

#include <chrono>
#include <string>

namespace glance {

class PerformanceTimer {
public:
    PerformanceTimer();
    explicit PerformanceTimer(const std::string& name);

    void start();
    void stop();
    void reset();

    double elapsedMilliseconds() const;
    double elapsedSeconds() const;

    void logElapsed() const;

private:
    std::string name_;
    std::chrono::high_resolution_clock::time_point start_time_;
    std::chrono::high_resolution_clock::time_point end_time_;
    bool running_;
};

} // namespace glance
