#include "PubSubBroker.h"
#include <algorithm>
#include <iostream>
#include <chrono>

namespace server {

PubSubBroker::PubSubBroker()
    : messageCount_(0) {
    std::cout << "[PubSubBroker] Initialized" << std::endl;
}

PubSubBroker::~PubSubBroker() {
    std::cout << "[PubSubBroker] Shutting down. Total messages: "
              << messageCount_ << std::endl;
}

void PubSubBroker::subscribe(const std::string& topic,
                              std::shared_ptr<ISubscriber> subscriber) {
    std::lock_guard<std::mutex> lock(mutex_);

    subscriptions_[topic].insert(subscriber);

    std::cout << "[PubSubBroker] Client " << subscriber->getId()
              << " subscribed to topic '" << topic << "'. Total subscribers: "
              << subscriptions_[topic].size() << std::endl;
}

void PubSubBroker::unsubscribe(const std::string& topic,
                                const std::string& subscriberId) {
    std::lock_guard<std::mutex> lock(mutex_);

    auto topicIt = subscriptions_.find(topic);
    if (topicIt == subscriptions_.end()) {
        return;
    }

    // Find and remove the subscriber
    auto& subscribers = topicIt->second;
    auto it = std::find_if(subscribers.begin(), subscribers.end(),
                          [&subscriberId](const std::shared_ptr<ISubscriber>& sub) {
                              return sub->getId() == subscriberId;
                          });

    if (it != subscribers.end()) {
        subscribers.erase(it);
        std::cout << "[PubSubBroker] Client " << subscriberId
                  << " unsubscribed from topic '" << topic << "'" << std::endl;
    }

    // Remove topic if no subscribers left
    if (subscribers.empty()) {
        subscriptions_.erase(topicIt);
        std::cout << "[PubSubBroker] Topic '" << topic
                  << "' removed (no subscribers)" << std::endl;
    }
}

void PubSubBroker::unsubscribeAll(const std::string& subscriberId) {
    std::lock_guard<std::mutex> lock(mutex_);

    // Iterate through all topics and remove this subscriber
    for (auto it = subscriptions_.begin(); it != subscriptions_.end(); ) {
        auto& subscribers = it->second;

        auto subIt = std::find_if(subscribers.begin(), subscribers.end(),
                                  [&subscriberId](const std::shared_ptr<ISubscriber>& sub) {
                                      return sub->getId() == subscriberId;
                                  });

        if (subIt != subscribers.end()) {
            subscribers.erase(subIt);
            std::cout << "[PubSubBroker] Client " << subscriberId
                      << " unsubscribed from topic '" << it->first << "'" << std::endl;
        }

        // Remove topic if empty
        if (subscribers.empty()) {
            it = subscriptions_.erase(it);
        } else {
            ++it;
        }
    }
}

void PubSubBroker::publish(const std::string& topic,
                            const std::vector<uint8_t>& data,
                            const std::string& publisherId) {
    std::lock_guard<std::mutex> lock(mutex_);

    auto it = subscriptions_.find(topic);
    if (it == subscriptions_.end() || it->second.empty()) {
        // No subscribers for this topic
        return;
    }

    // Create message with timestamp
    auto now = std::chrono::system_clock::now();
    uint64_t timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()
    ).count();

    BrokerMessage message{
        topic,
        data,
        publisherId,
        timestamp
    };

    // Send to all subscribers (except the publisher)
    size_t deliveredCount = 0;
    for (const auto& subscriber : it->second) {
        // Optionally skip sending back to publisher
        // if (subscriber->getId() == publisherId) continue;

        try {
            subscriber->onMessage(message);
            deliveredCount++;
        } catch (const std::exception& e) {
            std::cerr << "[PubSubBroker] Error delivering message to "
                      << subscriber->getId() << ": " << e.what() << std::endl;
        }
    }

    messageCount_++;

    std::cout << "[PubSubBroker] Published message to topic '" << topic
              << "' from " << publisherId << ". Size: " << data.size()
              << " bytes. Delivered to " << deliveredCount << " subscribers."
              << std::endl;
}

std::vector<std::string> PubSubBroker::getTopics() const {
    std::lock_guard<std::mutex> lock(mutex_);

    std::vector<std::string> topics;
    for (const auto& [topic, subscribers] : subscriptions_) {
        topics.push_back(topic);
    }

    return topics;
}

size_t PubSubBroker::getSubscriberCount(const std::string& topic) const {
    std::lock_guard<std::mutex> lock(mutex_);

    auto it = subscriptions_.find(topic);
    if (it == subscriptions_.end()) {
        return 0;
    }

    return it->second.size();
}

} // namespace server
