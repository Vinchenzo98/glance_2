#pragma once

#include <vector>
#include <mutex>
#include <cstddef>

namespace glance {

class AudioBuffer {
public:
    explicit AudioBuffer(size_t capacity_seconds = 10, int sample_rate = 16000);

    void write(const float* data, size_t num_samples);
    size_t read(float* data, size_t num_samples);

    std::vector<float> getLatestSeconds(double seconds);
    std::vector<float> getAllData();

    void clear();
    size_t size() const;
    size_t capacity() const;
    bool isEmpty() const;

private:
    std::vector<float> buffer_;
    size_t write_pos_;
    size_t read_pos_;
    size_t size_;
    size_t capacity_;
    int sample_rate_;
    mutable std::mutex mutex_;
};

} // namespace glance
