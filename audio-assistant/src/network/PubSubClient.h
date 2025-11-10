#pragma once
#include "WebSocketClient.h"
#include <nlohmann/json.hpp>
#include <QString>
#include <QByteArray>
#include <map>
#include <functional>
#include <vector>

using json = nlohmann::json;

namespace network {

struct Message {
    std::string topic;
    std::vector<uint8_t> data;
    std::string publisherId;
    uint64_t timestamp;
};

class PubSubClient : public QObject {
    Q_OBJECT

public:
    using TopicCallback = std::function<void(const Message&)>;

    explicit PubSubClient(const QString& serverUrl, QObject* parent = nullptr);
    ~PubSubClient();

    void connect();
    void disconnect();

    void subscribe(const std::string& topic, TopicCallback callback);
    void unsubscribe(const std::string& topic);
    void publish(const std::string& topic, const std::vector<uint8_t>& data);

    bool isConnected() const;

signals:
    void connectionStatusChanged(bool connected);
    void latencyMeasured(int milliseconds);

private:
    void handleMessage(const QByteArray& data);
    void resubscribe();
    void sendPing();

    std::unique_ptr<WebSocketClient> wsClient_;
    std::map<std::string, TopicCallback> subscriptions_;
    QTimer pingTimer_;
    uint64_t lastPingTime_;
};

} // namespace network
