#include "LLMClient.h"
#include "RequestBuilder.h"
#include "../utils/PerformanceTimer.h"
#include <QThreadPool>
#include <QRunnable>
#include <spdlog/spdlog.h>
#include <httplib.h>

namespace glance {

class LLMRequestTask : public QRunnable {
public:
    LLMRequestTask(LLMClient* client, QString prompt)
        : client_(client)
        , prompt_(std::move(prompt)) {}

    void run() override {
        client_->performRequest(std::move(prompt_));
    }

private:
    LLMClient* client_;
    QString prompt_;
};

LLMClient::LLMClient(QObject* parent)
    : QObject(parent)
    , endpoint_("http://0.0.0.0:8080/api/llm-text")
    , timeout_seconds_(10)
    , is_requesting_(false) {

    spdlog::info("LLMClient initialized with endpoint: {}", endpoint_.toStdString());
}

void LLMClient::setEndpoint(const QString& endpoint) {
    endpoint_ = endpoint;
    spdlog::info("LLM endpoint set to: {}", endpoint_.toStdString());
}

void LLMClient::setTimeout(int seconds) {
    timeout_seconds_ = seconds;
    spdlog::debug("LLM timeout set to {} seconds", seconds);
}

void LLMClient::sendRequestAsync(const QString& prompt) {
    if (is_requesting_) {
        spdlog::warn("LLM request already in progress, skipping");
        return;
    }

    if (prompt.isEmpty()) {
        spdlog::warn("Prompt is empty, skipping request");
        return;
    }

    spdlog::info("Sending LLM request: \"{}\"", prompt.toStdString());
    is_requesting_ = true;

    auto* task = new LLMRequestTask(this, prompt);
    task->setAutoDelete(true);
    QThreadPool::globalInstance()->start(task);
}

void LLMClient::performRequest(QString prompt) {
    PerformanceTimer timer("LLM Request");
    timer.start();

    try {
        // Parse endpoint URL
        std::string endpoint_str = endpoint_.toStdString();

        // Extract host and path from URL
        std::string host;
        std::string path;
        int port = 8080;

        // Simple URL parsing (assuming http://host:port/path format)
        if (endpoint_str.find("http://") == 0) {
            endpoint_str = endpoint_str.substr(7); // Remove "http://"
        }

        size_t slash_pos = endpoint_str.find('/');
        if (slash_pos != std::string::npos) {
            host = endpoint_str.substr(0, slash_pos);
            path = endpoint_str.substr(slash_pos);
        } else {
            host = endpoint_str;
            path = "/";
        }

        // Extract port from host
        size_t colon_pos = host.find(':');
        if (colon_pos != std::string::npos) {
            port = std::stoi(host.substr(colon_pos + 1));
            host = host.substr(0, colon_pos);
        }

        spdlog::debug("Connecting to {}:{}{}", host, port, path);

        // Create HTTP client
        httplib::Client client(host, port);
        client.set_connection_timeout(0, timeout_seconds_ * 1000000); // microseconds
        client.set_read_timeout(timeout_seconds_, 0);
        client.set_write_timeout(timeout_seconds_, 0);

        // Build request
        std::string request_body = RequestBuilder::buildLLMRequest(prompt);

        // Send POST request
        auto result = client.Post(path.c_str(), request_body, "application/json");

        timer.stop();

        if (!result) {
            std::string error_msg = "Connection failed: " + httplib::to_string(result.error());
            spdlog::error(error_msg);
            emit requestFailed(QString::fromStdString(error_msg));
            is_requesting_ = false;
            return;
        }

        if (result->status != 200) {
            std::string error_msg = "HTTP error: " + std::to_string(result->status);
            spdlog::error(error_msg);
            emit requestFailed(QString::fromStdString(error_msg));
            is_requesting_ = false;
            return;
        }

        // Parse response
        QString response = RequestBuilder::parseLLMResponse(result->body);

        timer.logElapsed();
        spdlog::info("LLM response received: {} characters", response.length());

        is_requesting_ = false;
        emit responseReceived(response);

    } catch (const std::exception& e) {
        spdlog::error("LLM request exception: {}", e.what());
        emit requestFailed(QString("Request failed: %1").arg(e.what()));
        is_requesting_ = false;
    }
}

} // namespace glance
