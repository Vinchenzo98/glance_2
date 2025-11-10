#pragma once
#include <string>
#include <vector>
#include <map>
#include <set>
#include <mutex>
#include <memory>
#include <functional>
#include <cstdint>

namespace server {

/**
 * Message structure for pub/sub communication.
 */
struct BrokerMessage {
    std::string topic;
    std::vector<uint8_t> data;
    std::string publisherId;
    uint64_t timestamp;
};

/**
 * Subscriber interface for receiving messages.
 */
class ISubscriber {
public:
    virtual ~ISubscriber() = default;
    virtual void onMessage(const BrokerMessage& message) = 0;
    virtual std::string getId() const = 0;
};

/**
 * Pub/Sub message broker for routing messages between clients.
 *
 * This broker implements a topic-based publish-subscribe pattern:
 * - Clients can subscribe to specific topics
 * - Clients can publish messages to topics
 * - Messages are routed to all subscribers of that topic
 *
 * Thread-safe implementation supports concurrent access from multiple clients.
 *
 * Usage:
 *   PubSubBroker broker;
 *   broker.subscribe("audio-stream", subscriberPtr);
 *   broker.publish("audio-stream", audioData, "client-1");
 */
class PubSubBroker {
public:
    PubSubBroker();
    ~PubSubBroker();

    /**
     * Subscribe a client to a topic.
     *
     * @param topic Topic to subscribe to
     * @param subscriber Subscriber instance that will receive messages
     */
    void subscribe(const std::string& topic, std::shared_ptr<ISubscriber> subscriber);

    /**
     * Unsubscribe a client from a topic.
     *
     * @param topic Topic to unsubscribe from
     * @param subscriberId ID of the subscriber to remove
     */
    void unsubscribe(const std::string& topic, const std::string& subscriberId);

    /**
     * Unsubscribe a client from all topics.
     *
     * @param subscriberId ID of the subscriber to remove
     */
    void unsubscribeAll(const std::string& subscriberId);

    /**
     * Publish a message to a topic.
     *
     * @param topic Topic to publish to
     * @param data Message payload
     * @param publisherId ID of the publishing client
     */
    void publish(const std::string& topic, const std::vector<uint8_t>& data,
                 const std::string& publisherId);

    /**
     * Get list of all active topics.
     *
     * @return Vector of topic names
     */
    std::vector<std::string> getTopics() const;

    /**
     * Get number of subscribers for a topic.
     *
     * @param topic Topic name
     * @return Number of subscribers
     */
    size_t getSubscriberCount(const std::string& topic) const;

    /**
     * Get total number of messages published.
     *
     * @return Message count
     */
    uint64_t getMessageCount() const { return messageCount_; }

private:
    // Topic -> Set of subscribers
    std::map<std::string, std::set<std::shared_ptr<ISubscriber>>> subscriptions_;

    // Protects subscriptions_ map
    mutable std::mutex mutex_;

    // Statistics
    uint64_t messageCount_;
};

} // namespace server
