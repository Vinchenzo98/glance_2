#pragma once
#include <QObject>
#include <QWebSocket>
#include <QString>
#include <QTimer>
#include <functional>
#include <memory>

namespace network {

class WebSocketClient : public QObject {
    Q_OBJECT

public:
    using MessageCallback = std::function<void(const QByteArray&)>;
    using ConnectionCallback = std::function<void(bool)>;

    explicit WebSocketClient(const QString& url, QObject* parent = nullptr);
    ~WebSocketClient();

    void connect();
    void disconnect();
    void send(const QByteArray& data);
    void sendText(const QString& text);

    bool isConnected() const { return isConnected_; }

    void setMessageCallback(MessageCallback callback);
    void setConnectionCallback(ConnectionCallback callback);

signals:
    void connected();
    void disconnected();
    void messageReceived(const QByteArray& data);
    void errorOccurred(const QString& error);

private slots:
    void onConnected();
    void onDisconnected();
    void onTextMessageReceived(const QString& message);
    void onBinaryMessageReceived(const QByteArray& message);
    void onError(QAbstractSocket::SocketError error);
    void attemptReconnect();

private:
    QWebSocket webSocket_;
    QString url_;
    bool isConnected_;
    int reconnectAttempts_;
    int maxReconnectAttempts_;
    QTimer reconnectTimer_;

    MessageCallback messageCallback_;
    ConnectionCallback connectionCallback_;
};

} // namespace network
