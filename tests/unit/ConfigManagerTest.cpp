#include <gtest/gtest.h>
#include "core/ConfigManager.h"

using namespace glance;

class ConfigManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Get singleton instance
        config = &ConfigManager::instance();
    }

    ConfigManager* config;
};

TEST_F(ConfigManagerTest, DefaultValues) {
    // Test default values are set correctly
    EXPECT_EQ(config->getSampleRate(), 16000);
    EXPECT_EQ(config->getVadThreshold(), -40.0);
    EXPECT_EQ(config->getSilenceDuration(), 1.5);
    EXPECT_EQ(config->getWhisperThreads(), 4);
    EXPECT_EQ(config->getLlmTimeout(), 10);
}

TEST_F(ConfigManagerTest, SetAndGetValues) {
    // Test setting and getting values
    config->setVadThreshold(-35.0);
    EXPECT_EQ(config->getVadThreshold(), -35.0);

    config->setSilenceDuration(2.0);
    EXPECT_EQ(config->getSilenceDuration(), 2.0);

    config->setWhisperThreads(8);
    EXPECT_EQ(config->getWhisperThreads(), 8);

    config->setLlmTimeout(15);
    EXPECT_EQ(config->getLlmTimeout(), 15);
}

TEST_F(ConfigManagerTest, StringValues) {
    QString test_endpoint = "http://localhost:8080/test";
    config->setLlmEndpoint(test_endpoint);
    EXPECT_EQ(config->getLlmEndpoint(), test_endpoint);

    QString test_model_path = "models/test-model.bin";
    config->setModelPath(test_model_path);
    EXPECT_EQ(config->getModelPath(), test_model_path);
}

TEST_F(ConfigManagerTest, SaveAndLoad) {
    // Set some values
    config->setVadThreshold(-35.0);
    config->setSilenceDuration(2.0);

    // Save
    config->save();

    // Load (values should persist)
    config->load();

    EXPECT_EQ(config->getVadThreshold(), -35.0);
    EXPECT_EQ(config->getSilenceDuration(), 2.0);
}
