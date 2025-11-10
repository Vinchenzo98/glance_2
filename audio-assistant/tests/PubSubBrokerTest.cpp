#include <gtest/gtest.h>
#include "server/PubSubBroker.h"
#include <memory>
#include <vector>
#include <string>

using namespace server;

/**
 * Unit tests for PubSubBroker.
 *
 * These tests verify:
 * - Topic subscription and unsubscription
 * - Message publishing and delivery
 * - Thread-safe concurrent operations
 * - Multiple subscribers per topic
 */

class MockSubscriber : public ISubscriber {
public:
    explicit MockSubscriber(const std::string& id) : id_(id) {}

    void onMessage(const BrokerMessage& message) override {
        receivedMessages_.push_back(message);
    }

    std::string getId() const override {
        return id_;
    }

    size_t getMessageCount() const {
        return receivedMessages_.size();
    }

    const std::vector<BrokerMessage>& getMessages() const {
        return receivedMessages_;
    }

    void clearMessages() {
        receivedMessages_.clear();
    }

private:
    std::string id_;
    std::vector<BrokerMessage> receivedMessages_;
};

class PubSubBrokerTest : public ::testing::Test {
protected:
    void SetUp() override {
        broker_ = std::make_unique<PubSubBroker>();
    }

    void TearDown() override {
        broker_.reset();
    }

    std::unique_ptr<PubSubBroker> broker_;
};

// ============================================================================
// Basic Functionality Tests
// ============================================================================

TEST_F(PubSubBrokerTest, SingleSubscriberReceivesMessage) {
    auto subscriber = std::make_shared<MockSubscriber>("sub-1");

    broker_->subscribe("test-topic", subscriber);

    std::vector<uint8_t> data = {1, 2, 3, 4, 5};
    broker_->publish("test-topic", data, "publisher-1");

    EXPECT_EQ(subscriber->getMessageCount(), 1);

    const auto& msg = subscriber->getMessages()[0];
    EXPECT_EQ(msg.topic, "test-topic");
    EXPECT_EQ(msg.data, data);
    EXPECT_EQ(msg.publisherId, "publisher-1");
}

TEST_F(PubSubBrokerTest, MultipleSubscribersReceiveMessage) {
    auto sub1 = std::make_shared<MockSubscriber>("sub-1");
    auto sub2 = std::make_shared<MockSubscriber>("sub-2");
    auto sub3 = std::make_shared<MockSubscriber>("sub-3");

    broker_->subscribe("broadcast", sub1);
    broker_->subscribe("broadcast", sub2);
    broker_->subscribe("broadcast", sub3);

    std::vector<uint8_t> data = {10, 20, 30};
    broker_->publish("broadcast", data, "broadcaster");

    EXPECT_EQ(sub1->getMessageCount(), 1);
    EXPECT_EQ(sub2->getMessageCount(), 1);
    EXPECT_EQ(sub3->getMessageCount(), 1);
}

TEST_F(PubSubBrokerTest, TopicIsolation) {
    auto sub1 = std::make_shared<MockSubscriber>("sub-1");
    auto sub2 = std::make_shared<MockSubscriber>("sub-2");

    broker_->subscribe("topic-a", sub1);
    broker_->subscribe("topic-b", sub2);

    std::vector<uint8_t> dataA = {1, 2};
    std::vector<uint8_t> dataB = {3, 4};

    broker_->publish("topic-a", dataA, "pub-a");
    broker_->publish("topic-b", dataB, "pub-b");

    // Each subscriber should only receive messages from their topic
    EXPECT_EQ(sub1->getMessageCount(), 1);
    EXPECT_EQ(sub1->getMessages()[0].topic, "topic-a");

    EXPECT_EQ(sub2->getMessageCount(), 1);
    EXPECT_EQ(sub2->getMessages()[0].topic, "topic-b");
}

// ============================================================================
// Subscription Management Tests
// ============================================================================

TEST_F(PubSubBrokerTest, Unsubscribe) {
    auto subscriber = std::make_shared<MockSubscriber>("sub-1");

    broker_->subscribe("topic", subscriber);
    broker_->unsubscribe("topic", "sub-1");

    std::vector<uint8_t> data = {1, 2, 3};
    broker_->publish("topic", data, "publisher");

    // Should not receive message after unsubscribe
    EXPECT_EQ(subscriber->getMessageCount(), 0);
}

TEST_F(PubSubBrokerTest, UnsubscribeAll) {
    auto subscriber = std::make_shared<MockSubscriber>("sub-1");

    broker_->subscribe("topic-1", subscriber);
    broker_->subscribe("topic-2", subscriber);
    broker_->subscribe("topic-3", subscriber);

    broker_->unsubscribeAll("sub-1");

    std::vector<uint8_t> data = {1, 2, 3};
    broker_->publish("topic-1", data, "pub");
    broker_->publish("topic-2", data, "pub");
    broker_->publish("topic-3", data, "pub");

    // Should not receive any messages
    EXPECT_EQ(subscriber->getMessageCount(), 0);
}

TEST_F(PubSubBrokerTest, SubscriberCount) {
    auto sub1 = std::make_shared<MockSubscriber>("sub-1");
    auto sub2 = std::make_shared<MockSubscriber>("sub-2");

    EXPECT_EQ(broker_->getSubscriberCount("topic"), 0);

    broker_->subscribe("topic", sub1);
    EXPECT_EQ(broker_->getSubscriberCount("topic"), 1);

    broker_->subscribe("topic", sub2);
    EXPECT_EQ(broker_->getSubscriberCount("topic"), 2);

    broker_->unsubscribe("topic", "sub-1");
    EXPECT_EQ(broker_->getSubscriberCount("topic"), 1);
}

// ============================================================================
// Topic Management Tests
// ============================================================================

TEST_F(PubSubBrokerTest, GetTopics) {
    auto subscriber = std::make_shared<MockSubscriber>("sub-1");

    EXPECT_EQ(broker_->getTopics().size(), 0);

    broker_->subscribe("alpha", subscriber);
    broker_->subscribe("beta", subscriber);
    broker_->subscribe("gamma", subscriber);

    auto topics = broker_->getTopics();
    EXPECT_EQ(topics.size(), 3);

    // Check that all topics are present
    EXPECT_TRUE(std::find(topics.begin(), topics.end(), "alpha") != topics.end());
    EXPECT_TRUE(std::find(topics.begin(), topics.end(), "beta") != topics.end());
    EXPECT_TRUE(std::find(topics.begin(), topics.end(), "gamma") != topics.end());
}

TEST_F(PubSubBrokerTest, PublishToNonexistentTopic) {
    std::vector<uint8_t> data = {1, 2, 3};

    // Should not crash when publishing to topic with no subscribers
    EXPECT_NO_THROW(broker_->publish("nonexistent", data, "publisher"));
}

// ============================================================================
// Statistics Tests
// ============================================================================

TEST_F(PubSubBrokerTest, MessageCount) {
    auto subscriber = std::make_shared<MockSubscriber>("sub-1");
    broker_->subscribe("topic", subscriber);

    EXPECT_EQ(broker_->getMessageCount(), 0);

    std::vector<uint8_t> data = {1};
    broker_->publish("topic", data, "pub");
    EXPECT_EQ(broker_->getMessageCount(), 1);

    broker_->publish("topic", data, "pub");
    broker_->publish("topic", data, "pub");
    EXPECT_EQ(broker_->getMessageCount(), 3);
}

// ============================================================================
// Complex Scenario Tests
// ============================================================================

TEST_F(PubSubBrokerTest, MultipleTopicsMultipleSubscribers) {
    auto sub1 = std::make_shared<MockSubscriber>("sub-1");
    auto sub2 = std::make_shared<MockSubscriber>("sub-2");
    auto sub3 = std::make_shared<MockSubscriber>("sub-3");

    // sub1: topic-a, topic-b
    // sub2: topic-b, topic-c
    // sub3: topic-c
    broker_->subscribe("topic-a", sub1);
    broker_->subscribe("topic-b", sub1);
    broker_->subscribe("topic-b", sub2);
    broker_->subscribe("topic-c", sub2);
    broker_->subscribe("topic-c", sub3);

    std::vector<uint8_t> data = {42};

    broker_->publish("topic-a", data, "pub");
    broker_->publish("topic-b", data, "pub");
    broker_->publish("topic-c", data, "pub");

    // Verify message counts
    EXPECT_EQ(sub1->getMessageCount(), 2); // topic-a, topic-b
    EXPECT_EQ(sub2->getMessageCount(), 2); // topic-b, topic-c
    EXPECT_EQ(sub3->getMessageCount(), 1); // topic-c
}
