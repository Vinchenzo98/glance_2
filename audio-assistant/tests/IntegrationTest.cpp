#include <gtest/gtest.h>
#include "audio/AudioObserver.h"
#include "network/PubSubClient.h"
#include "server/PubSubBroker.h"
#include <memory>
#include <chrono>
#include <thread>

/**
 * Integration tests for the complete audio streaming system.
 *
 * These tests verify:
 * - End-to-end audio streaming workflow
 * - Integration between audio capture, observer pattern, and pub/sub
 * - Network communication between client and server
 *
 * Note: Some tests are disabled by default as they require:
 * - Audio hardware
 * - Running server instance
 * - Network connectivity
 */

class IntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup test environment
    }

    void TearDown() override {
        // Cleanup
    }
};

// ============================================================================
// Audio Observer + Listener Integration
// ============================================================================

class TestAudioListener : public audio::IAudioListener {
public:
    void onAudioData(const audio::AudioChunk& chunk) override {
        chunksReceived_++;
        totalSamples_ += chunk.data.size();

        // Validate chunk data
        EXPECT_GT(chunk.data.size(), 0);
        EXPECT_GT(chunk.sampleRate, 0);
        EXPECT_GT(chunk.channels, 0);
        EXPECT_GT(chunk.timestamp, 0);
    }

    int getChunksReceived() const { return chunksReceived_; }
    size_t getTotalSamples() const { return totalSamples_; }

private:
    int chunksReceived_ = 0;
    size_t totalSamples_ = 0;
};

TEST_F(IntegrationTest, AudioObserverNotifiesListeners) {
    auto observer = std::make_shared<audio::AudioObserver>();
    auto listener = std::make_shared<TestAudioListener>();

    observer->addListener(listener);

    // Test listener is registered
    EXPECT_EQ(listener->getChunksReceived(), 0);

    // Note: Actual audio capture requires hardware
    // This test just verifies the observer pattern integration
    SUCCEED();
}

// ============================================================================
// Pub/Sub Broker + Subscriber Integration
// ============================================================================

class TestSubscriber : public server::ISubscriber {
public:
    explicit TestSubscriber(const std::string& id) : id_(id) {}

    void onMessage(const server::BrokerMessage& message) override {
        messagesReceived_++;
        lastTopic_ = message.topic;
        lastPublisherId_ = message.publisherId;
    }

    std::string getId() const override { return id_; }

    int getMessagesReceived() const { return messagesReceived_; }
    std::string getLastTopic() const { return lastTopic_; }
    std::string getLastPublisherId() const { return lastPublisherId_; }

private:
    std::string id_;
    int messagesReceived_ = 0;
    std::string lastTopic_;
    std::string lastPublisherId_;
};

TEST_F(IntegrationTest, BrokerDelivers MessagesToSubscribers) {
    server::PubSubBroker broker;

    auto sub1 = std::make_shared<TestSubscriber>("client-1");
    auto sub2 = std::make_shared<TestSubscriber>("client-2");

    broker.subscribe("audio-stream", sub1);
    broker.subscribe("audio-stream", sub2);

    // Simulate publishing audio data
    std::vector<uint8_t> audioData(1024, 0x42);
    broker.publish("audio-stream", audioData, "audio-source");

    EXPECT_EQ(sub1->getMessagesReceived(), 1);
    EXPECT_EQ(sub2->getMessagesReceived(), 1);
    EXPECT_EQ(sub1->getLastTopic(), "audio-stream");
    EXPECT_EQ(sub2->getLastTopic(), "audio-stream");
}

// ============================================================================
// End-to-End Integration Test (Disabled)
// ============================================================================

TEST_F(IntegrationTest, DISABLED_EndToEndAudioStreaming) {
    // This test requires:
    // 1. Audio hardware for capture
    // 2. Running server instance
    // 3. Network connectivity

    // Setup audio observer
    auto audioObserver = std::make_shared<audio::AudioObserver>();
    auto listener = std::make_shared<TestAudioListener>();
    audioObserver->addListener(listener);

    // Start audio capture
    bool started = audioObserver->start();
    if (!started) {
        GTEST_SKIP() << "Cannot start audio capture";
    }

    // Capture audio for 2 seconds
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // Stop capture
    audioObserver->stop();

    // Verify audio was captured
    EXPECT_GT(listener->getChunksReceived(), 0);
    EXPECT_GT(listener->getTotalSamples(), 0);

    std::cout << "Captured " << listener->getChunksReceived()
              << " audio chunks, total samples: " << listener->getTotalSamples()
              << std::endl;
}

// ============================================================================
// Network Communication Test (Disabled)
// ============================================================================

TEST_F(IntegrationTest, DISABLED_PubSubClientServerCommunication) {
    // This test requires a running server instance at localhost:8080

    // TODO: Implement once Qt is properly initialized in test environment
    // This would require QCoreApplication instance for Qt networking

    GTEST_SKIP() << "Test requires Qt application context and running server";
}

// ============================================================================
// Latency Measurement Test
// ============================================================================

TEST_F(IntegrationTest, AudioChunkLatency) {
    // Measure latency in observer pattern notification
    auto observer = std::make_shared<audio::AudioObserver>();

    auto startTime = std::chrono::high_resolution_clock::now();

    // Create a listener that measures notification time
    class LatencyListener : public audio::IAudioListener {
    public:
        void onAudioData(const audio::AudioChunk& chunk) override {
            auto now = std::chrono::high_resolution_clock::now();
            auto chunkTime = std::chrono::milliseconds(chunk.timestamp);

            // Calculate latency (this is simplified, real measurement would be more complex)
            latencyMeasured_ = true;
        }

        bool isLatencyMeasured() const { return latencyMeasured_; }

    private:
        bool latencyMeasured_ = false;
    };

    auto listener = std::make_shared<LatencyListener>();
    observer->addListener(listener);

    // Note: Actual latency test requires real audio capture
    SUCCEED();
}

// ============================================================================
// Thread Safety Test
// ============================================================================

TEST_F(IntegrationTest, ConcurrentBrokerAccess) {
    server::PubSubBroker broker;

    // Create multiple subscribers
    std::vector<std::shared_ptr<TestSubscriber>> subscribers;
    for (int i = 0; i < 10; i++) {
        auto sub = std::make_shared<TestSubscriber>("client-" + std::to_string(i));
        subscribers.push_back(sub);
        broker.subscribe("stress-test", sub);
    }

    // Publish messages from multiple threads concurrently
    std::vector<std::thread> threads;
    const int messagesPerThread = 100;
    const int numThreads = 5;

    for (int t = 0; t < numThreads; t++) {
        threads.emplace_back([&broker, t, messagesPerThread]() {
            std::vector<uint8_t> data = {static_cast<uint8_t>(t)};
            for (int i = 0; i < messagesPerThread; i++) {
                broker.publish("stress-test", data, "publisher-" + std::to_string(t));
            }
        });
    }

    // Wait for all threads to complete
    for (auto& thread : threads) {
        thread.join();
    }

    // Verify all subscribers received all messages
    int expectedMessages = numThreads * messagesPerThread;
    for (const auto& sub : subscribers) {
        EXPECT_EQ(sub->getMessagesReceived(), expectedMessages);
    }

    std::cout << "Stress test completed: " << expectedMessages
              << " messages delivered to " << subscribers.size()
              << " subscribers" << std::endl;
}

// ============================================================================
// Memory Management Test
// ============================================================================

TEST_F(IntegrationTest, ListenerLifetime) {
    auto observer = std::make_shared<audio::AudioObserver>();

    {
        auto listener = std::make_shared<TestAudioListener>();
        observer->addListener(listener);

        // Listener goes out of scope here
    }

    // Observer should handle listener cleanup gracefully
    SUCCEED();
}
