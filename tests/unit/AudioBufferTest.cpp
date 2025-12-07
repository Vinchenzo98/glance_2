#include <gtest/gtest.h>
#include "audio/AudioBuffer.h"
#include <vector>

using namespace glance;

class AudioBufferTest : public ::testing::Test {
protected:
    void SetUp() override {
        buffer = std::make_unique<AudioBuffer>(1, 16000); // 1 second buffer
    }

    std::unique_ptr<AudioBuffer> buffer;
};

TEST_F(AudioBufferTest, InitialState) {
    EXPECT_EQ(buffer->size(), 0);
    EXPECT_TRUE(buffer->isEmpty());
    EXPECT_EQ(buffer->capacity(), 16000);
}

TEST_F(AudioBufferTest, WriteAndRead) {
    std::vector<float> test_data = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f};

    buffer->write(test_data.data(), test_data.size());
    EXPECT_EQ(buffer->size(), test_data.size());
    EXPECT_FALSE(buffer->isEmpty());

    std::vector<float> read_data(test_data.size());
    size_t read_count = buffer->read(read_data.data(), read_data.size());

    EXPECT_EQ(read_count, test_data.size());
    EXPECT_EQ(buffer->size(), 0);

    for (size_t i = 0; i < test_data.size(); ++i) {
        EXPECT_FLOAT_EQ(read_data[i], test_data[i]);
    }
}

TEST_F(AudioBufferTest, CircularBehavior) {
    // Fill buffer beyond capacity
    std::vector<float> large_data(20000, 1.0f);
    buffer->write(large_data.data(), large_data.size());

    // Should only contain last 16000 samples
    EXPECT_EQ(buffer->size(), 16000);
}

TEST_F(AudioBufferTest, GetLatestSeconds) {
    // Write 0.5 seconds of data
    std::vector<float> test_data(8000, 0.5f);
    buffer->write(test_data.data(), test_data.size());

    auto latest = buffer->getLatestSeconds(0.5);
    EXPECT_EQ(latest.size(), 8000);

    for (float value : latest) {
        EXPECT_FLOAT_EQ(value, 0.5f);
    }
}

TEST_F(AudioBufferTest, Clear) {
    std::vector<float> test_data(100, 1.0f);
    buffer->write(test_data.data(), test_data.size());

    EXPECT_FALSE(buffer->isEmpty());
    buffer->clear();
    EXPECT_TRUE(buffer->isEmpty());
    EXPECT_EQ(buffer->size(), 0);
}
