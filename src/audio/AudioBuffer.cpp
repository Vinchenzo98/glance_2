#include "AudioBuffer.h"
#include <algorithm>
#include <spdlog/spdlog.h>

namespace glance {

AudioBuffer::AudioBuffer(size_t capacity_seconds, int sample_rate)
    : write_pos_(0)
    , read_pos_(0)
    , size_(0)
    , sample_rate_(sample_rate) {

    capacity_ = capacity_seconds * sample_rate;
    buffer_.resize(capacity_);
    spdlog::debug("AudioBuffer created with capacity: {} samples ({} seconds at {} Hz)",
                  capacity_, capacity_seconds, sample_rate);
}

void AudioBuffer::write(const float* data, size_t num_samples) {
    std::lock_guard<std::mutex> lock(mutex_);

    for (size_t i = 0; i < num_samples; ++i) {
        buffer_[write_pos_] = data[i];
        write_pos_ = (write_pos_ + 1) % capacity_;

        if (size_ < capacity_) {
            ++size_;
        } else {
            // Buffer is full, advance read position
            read_pos_ = (read_pos_ + 1) % capacity_;
        }
    }
}

size_t AudioBuffer::read(float* data, size_t num_samples) {
    std::lock_guard<std::mutex> lock(mutex_);

    size_t samples_to_read = std::min(num_samples, size_);

    for (size_t i = 0; i < samples_to_read; ++i) {
        data[i] = buffer_[read_pos_];
        read_pos_ = (read_pos_ + 1) % capacity_;
    }

    size_ -= samples_to_read;
    return samples_to_read;
}

std::vector<float> AudioBuffer::getLatestSeconds(double seconds) {
    std::lock_guard<std::mutex> lock(mutex_);

    size_t num_samples = static_cast<size_t>(seconds * sample_rate_);
    num_samples = std::min(num_samples, size_);

    std::vector<float> result(num_samples);

    // Calculate start position (going backwards from write position)
    size_t start_pos = (write_pos_ + capacity_ - num_samples) % capacity_;

    for (size_t i = 0; i < num_samples; ++i) {
        result[i] = buffer_[(start_pos + i) % capacity_];
    }

    return result;
}

std::vector<float> AudioBuffer::getAllData() {
    std::lock_guard<std::mutex> lock(mutex_);

    std::vector<float> result(size_);
    size_t start_pos = (write_pos_ + capacity_ - size_) % capacity_;

    for (size_t i = 0; i < size_; ++i) {
        result[i] = buffer_[(start_pos + i) % capacity_];
    }

    return result;
}

void AudioBuffer::clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    write_pos_ = 0;
    read_pos_ = 0;
    size_ = 0;
    spdlog::debug("AudioBuffer cleared");
}

size_t AudioBuffer::size() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return size_;
}

size_t AudioBuffer::capacity() const {
    return capacity_;
}

bool AudioBuffer::isEmpty() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return size_ == 0;
}

} // namespace glance
