#include "WebSocketClient.h"
#include <QDebug>

namespace network {

WebSocketClient::WebSocketClient(const QString& url, QObject* parent)
    : QObject(parent)
    , url_(url)
    , isConnected_(false)
    , reconnectAttempts_(0)
    , maxReconnectAttempts_(5) {

    QObject::connect(&webSocket_, &QWebSocket::connected,
                     this, &WebSocketClient::onConnected);
    QObject::connect(&webSocket_, &QWebSocket::disconnected,
                     this, &WebSocketClient::onDisconnected);
    QObject::connect(&webSocket_, &QWebSocket::textMessageReceived,
                     this, &WebSocketClient::onTextMessageReceived);
    QObject::connect(&webSocket_, &QWebSocket::binaryMessageReceived,
                     this, &WebSocketClient::onBinaryMessageReceived);
    QObject::connect(&webSocket_,
                     QOverload<QAbstractSocket::SocketError>::of(&QWebSocket::error),
                     this, &WebSocketClient::onError);

    reconnectTimer_.setSingleShot(true);
    QObject::connect(&reconnectTimer_, &QTimer::timeout,
                     this, &WebSocketClient::attemptReconnect);
}

WebSocketClient::~WebSocketClient() {
    disconnect();
}

void WebSocketClient::connect() {
    qDebug() << "[WebSocketClient] Connecting to" << url_;
    webSocket_.open(QUrl(url_));
}

void WebSocketClient::disconnect() {
    if (isConnected_) {
        webSocket_.close();
    }
}

void WebSocketClient::send(const QByteArray& data) {
    if (isConnected_) {
        webSocket_.sendBinaryMessage(data);
    } else {
        qWarning() << "[WebSocketClient] Cannot send: not connected";
    }
}

void WebSocketClient::sendText(const QString& text) {
    if (isConnected_) {
        webSocket_.sendTextMessage(text);
    } else {
        qWarning() << "[WebSocketClient] Cannot send: not connected";
    }
}

void WebSocketClient::setMessageCallback(MessageCallback callback) {
    messageCallback_ = std::move(callback);
}

void WebSocketClient::setConnectionCallback(ConnectionCallback callback) {
    connectionCallback_ = std::move(callback);
}

void WebSocketClient::onConnected() {
    qDebug() << "[WebSocketClient] Connected";
    isConnected_ = true;
    reconnectAttempts_ = 0;

    if (connectionCallback_) {
        connectionCallback_(true);
    }

    emit connected();
}

void WebSocketClient::onDisconnected() {
    qDebug() << "[WebSocketClient] Disconnected";
    isConnected_ = false;

    if (connectionCallback_) {
        connectionCallback_(false);
    }

    emit disconnected();

    // Attempt reconnection
    if (reconnectAttempts_ < maxReconnectAttempts_) {
        int delay = 1000 * (1 << reconnectAttempts_); // Exponential backoff
        qDebug() << "[WebSocketClient] Reconnecting in" << delay << "ms";
        reconnectTimer_.start(delay);
    }
}

void WebSocketClient::onTextMessageReceived(const QString& message) {
    QByteArray data = message.toUtf8();

    if (messageCallback_) {
        messageCallback_(data);
    }

    emit messageReceived(data);
}

void WebSocketClient::onBinaryMessageReceived(const QByteArray& message) {
    if (messageCallback_) {
        messageCallback_(message);
    }

    emit messageReceived(message);
}

void WebSocketClient::onError(QAbstractSocket::SocketError error) {
    QString errorString = webSocket_.errorString();
    qWarning() << "[WebSocketClient] Error:" << errorString;
    emit errorOccurred(errorString);
}

void WebSocketClient::attemptReconnect() {
    reconnectAttempts_++;
    qDebug() << "[WebSocketClient] Reconnect attempt" << reconnectAttempts_;
    connect();
}

} // namespace network
