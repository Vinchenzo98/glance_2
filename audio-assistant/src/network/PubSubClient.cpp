#include "PubSubClient.h"
#include <QDebug>
#include <QTimer>
#include <chrono>

namespace network {

PubSubClient::PubSubClient(const QString& serverUrl, QObject* parent)
    : QObject(parent)
    , lastPingTime_(0) {

    wsClient_ = std::make_unique<WebSocketClient>(serverUrl, this);

    wsClient_->setMessageCallback([this](const QByteArray& data) {
        handleMessage(data);
    });

    wsClient_->setConnectionCallback([this](bool connected) {
        emit connectionStatusChanged(connected);
        if (connected) {
            resubscribe();
        }
    });

    // Setup ping timer for latency measurement
    pingTimer_.setInterval(5000); // 5 seconds
    QObject::connect(&pingTimer_, &QTimer::timeout, this, &PubSubClient::sendPing);
}

PubSubClient::~PubSubClient() {
    disconnect();
}

void PubSubClient::connect() {
    wsClient_->connect();
    pingTimer_.start();
}

void PubSubClient::disconnect() {
    pingTimer_.stop();
    wsClient_->disconnect();
}

void PubSubClient::subscribe(const std::string& topic, TopicCallback callback) {
    subscriptions_[topic] = callback;

    if (isConnected()) {
        json msg = {
            {"type", "subscribe"},
            {"topic", topic},
            {"timestamp", std::chrono::system_clock::now().time_since_epoch().count()}
        };

        QString jsonStr = QString::fromStdString(msg.dump());
        wsClient_->sendText(jsonStr);

        qDebug() << "[PubSubClient] Subscribed to topic:" << QString::fromStdString(topic);
    }
}

void PubSubClient::unsubscribe(const std::string& topic) {
    subscriptions_.erase(topic);

    if (isConnected()) {
        json msg = {
            {"type", "unsubscribe"},
            {"topic", topic}
        };

        QString jsonStr = QString::fromStdString(msg.dump());
        wsClient_->sendText(jsonStr);
    }
}

void PubSubClient::publish(const std::string& topic, const std::vector<uint8_t>& data) {
    if (!isConnected()) {
        qWarning() << "[PubSubClient] Cannot publish: not connected";
        return;
    }

    // Convert binary data to base64 for JSON transport
    QByteArray qData(reinterpret_cast<const char*>(data.data()), data.size());
    QString base64Data = qData.toBase64();

    json msg = {
        {"type", "publish"},
        {"topic", topic},
        {"data", base64Data.toStdString()},
        {"timestamp", std::chrono::system_clock::now().time_since_epoch().count()}
    };

    QString jsonStr = QString::fromStdString(msg.dump());
    wsClient_->sendText(jsonStr);

    qDebug() << "[PubSubClient] Published" << data.size() << "bytes to"
             << QString::fromStdString(topic);
}

bool PubSubClient::isConnected() const {
    return wsClient_->isConnected();
}

void PubSubClient::handleMessage(const QByteArray& data) {
    try {
        json msg = json::parse(data.toStdString());

        std::string type = msg["type"];

        if (type == "message") {
            std::string topic = msg["topic"];

            auto it = subscriptions_.find(topic);
            if (it != subscriptions_.end()) {
                // Decode base64 data
                QString base64Data = QString::fromStdString(msg["data"]);
                QByteArray decodedData = QByteArray::fromBase64(base64Data.toUtf8());

                Message message{
                    topic,
                    std::vector<uint8_t>(decodedData.begin(), decodedData.end()),
                    msg["publisherId"],
                    msg["timestamp"]
                };

                it->second(message);
            }
        } else if (type == "pong") {
            auto now = std::chrono::system_clock::now().time_since_epoch().count();
            uint64_t serverTime = msg["timestamp"];
            int latency = (now - lastPingTime_) / 1000000; // Convert to ms

            emit latencyMeasured(latency);
            qDebug() << "[PubSubClient] Latency:" << latency << "ms";
        } else if (type == "subscribed") {
            qDebug() << "[PubSubClient] Subscription confirmed:"
                     << QString::fromStdString(msg["topic"].get<std::string>());
        }
    } catch (const std::exception& e) {
        qWarning() << "[PubSubClient] Parse error:" << e.what();
    }
}

void PubSubClient::resubscribe() {
    for (const auto& [topic, callback] : subscriptions_) {
        subscribe(topic, callback);
    }
}

void PubSubClient::sendPing() {
    if (!isConnected()) return;

    lastPingTime_ = std::chrono::system_clock::now().time_since_epoch().count();

    json msg = {
        {"type", "ping"},
        {"timestamp", lastPingTime_}
    };

    QString jsonStr = QString::fromStdString(msg.dump());
    wsClient_->sendText(jsonStr);
}

} // namespace network
