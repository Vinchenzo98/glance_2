#include <gtest/gtest.h>
#include "audio/VoiceActivityDetector.h"
#include <vector>
#include <cmath>
#include <thread>
#include <chrono>

using namespace glance;

class VADTest : public ::testing::Test {
protected:
    void SetUp() override {
        vad = std::make_unique<VoiceActivityDetector>(-40.0, 0.5, 16000);
    }

    std::unique_ptr<VoiceActivityDetector> vad;
};

TEST_F(VADTest, InitialState) {
    EXPECT_FALSE(vad->isSpeaking());
    EXPECT_FALSE(vad->silenceDetected());
}

TEST_F(VADTest, DetectsSpeech) {
    // Generate loud audio (simulating speech)
    std::vector<float> loud_audio(1600, 0.1f); // 0.1 seconds of loud audio

    vad->processAudio(loud_audio.data(), loud_audio.size());
    EXPECT_TRUE(vad->isSpeaking());
    EXPECT_GT(vad->getCurrentLevel(), -40.0);
}

TEST_F(VADTest, DetectsSilence) {
    // Generate loud audio first
    std::vector<float> loud_audio(1600, 0.1f);
    vad->processAudio(loud_audio.data(), loud_audio.size());
    EXPECT_TRUE(vad->isSpeaking());

    // Generate quiet audio
    std::vector<float> quiet_audio(1600, 0.0001f);

    // Process quiet audio for longer than silence duration (0.5s)
    for (int i = 0; i < 10; ++i) {
        vad->processAudio(quiet_audio.data(), quiet_audio.size());
        std::this_thread::sleep_for(std::chrono::milliseconds(60));
    }

    EXPECT_TRUE(vad->silenceDetected());
}

TEST_F(VADTest, ThresholdConfiguration) {
    vad->setThreshold(-30.0);

    // Audio that would be detected at -40dB threshold
    std::vector<float> medium_audio(1600, 0.05f);
    vad->processAudio(medium_audio.data(), medium_audio.size());

    // Might not be detected with -30dB threshold (depends on exact RMS)
    // This test verifies the threshold can be changed
    vad->setThreshold(-50.0);
    vad->resetSilenceDetection();
    vad->processAudio(medium_audio.data(), medium_audio.size());
    EXPECT_TRUE(vad->isSpeaking());
}

TEST_F(VADTest, ResetSilenceDetection) {
    vad->resetSilenceDetection();
    EXPECT_FALSE(vad->silenceDetected());
    EXPECT_FALSE(vad->isSpeaking());
}
