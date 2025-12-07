#pragma once

#include <QObject>
#include <QString>
#include <memory>
#include <atomic>

namespace glance {

class LLMClient : public QObject {
    Q_OBJECT

public:
    explicit LLMClient(QObject* parent = nullptr);
    ~LLMClient() = default;

    void setEndpoint(const QString& endpoint);
    void setTimeout(int seconds);

    void sendRequestAsync(const QString& prompt);

signals:
    void responseReceived(QString response);
    void requestFailed(QString error);

private:
    void performRequest(QString prompt);

    QString endpoint_;
    int timeout_seconds_;
    std::atomic<bool> is_requesting_;
};

} // namespace glance
