#include "PubSubServer.h"
#include "utils/Base64.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <thread>

using json = nlohmann::json;

namespace server {

// ============================================================================
// WebSocketSession Implementation
// ============================================================================

WebSocketSession::WebSocketSession(tcp::socket socket, PubSubBroker* broker)
    : ws_(std::move(socket))
    , broker_(broker) {
    // Generate unique client ID
    static std::atomic<uint64_t> idCounter{0};
    clientId_ = "client-" + std::to_string(++idCounter);
    std::cout << "[WebSocketSession] Client connected: " << clientId_ << std::endl;
}

WebSocketSession::~WebSocketSession() {
    // Unsubscribe from all topics
    broker_->unsubscribeAll(clientId_);
    std::cout << "[WebSocketSession] Client disconnected: " << clientId_ << std::endl;
}

void WebSocketSession::run() {
    // Accept the websocket handshake
    ws_.async_accept(
        [self = shared_from_this()](beast::error_code ec) {
            if (ec) {
                std::cerr << "[WebSocketSession] Accept error: " << ec.message() << std::endl;
                return;
            }
            self->doRead();
        }
    );
}

void WebSocketSession::send(const std::string& message) {
    std::lock_guard<std::mutex> lock(writeMutex_);
    writeQueue_.push_back(message);

    if (writeQueue_.size() == 1) {
        doWrite();
    }
}

void WebSocketSession::onMessage(const BrokerMessage& message) {
    // Convert broker message to JSON
    // Binary data must be Base64-encoded for JSON transport
    json msg = {
        {"type", "message"},
        {"topic", message.topic},
        {"data", utils::Base64::encode(message.data)},
        {"publisherId", message.publisherId},
        {"timestamp", message.timestamp}
    };

    send(msg.dump());
}

void WebSocketSession::doRead() {
    ws_.async_read(
        buffer_,
        [self = shared_from_this()](beast::error_code ec, std::size_t bytes_transferred) {
            self->onRead(ec, bytes_transferred);
        }
    );
}

void WebSocketSession::onRead(beast::error_code ec, std::size_t bytes_transferred) {
    if (ec == websocket::error::closed) {
        return;
    }

    if (ec) {
        std::cerr << "[WebSocketSession] Read error: " << ec.message() << std::endl;
        return;
    }

    // Parse and handle the message
    std::string messageStr = beast::buffers_to_string(buffer_.data());
    buffer_.consume(buffer_.size());

    handleMessage(messageStr);

    // Continue reading
    doRead();
}

void WebSocketSession::doWrite() {
    if (writeQueue_.empty()) {
        return;
    }

    std::string message = writeQueue_.front();

    ws_.async_write(
        net::buffer(message),
        [self = shared_from_this()](beast::error_code ec, std::size_t bytes_transferred) {
            if (ec) {
                std::cerr << "[WebSocketSession] Write error: " << ec.message() << std::endl;
                return;
            }

            std::lock_guard<std::mutex> lock(self->writeMutex_);
            self->writeQueue_.erase(self->writeQueue_.begin());

            if (!self->writeQueue_.empty()) {
                self->doWrite();
            }
        }
    );
}

void WebSocketSession::handleMessage(const std::string& message) {
    try {
        // Parse JSON with exception handling
        json msg = json::parse(message);

        // Validate required fields
        if (!msg.contains("type") || !msg["type"].is_string()) {
            std::cerr << "[WebSocketSession] Invalid message: missing or invalid 'type' field" << std::endl;
            return;
        }

        std::string type = msg["type"];

        if (type == "subscribe") {
            if (!msg.contains("topic") || !msg["topic"].is_string()) {
                std::cerr << "[WebSocketSession] Subscribe missing 'topic' field" << std::endl;
                return;
            }
            std::string topic = msg["topic"];
            broker_->subscribe(topic, shared_from_this());

            // Send confirmation
            json response = {
                {"type", "subscribed"},
                {"topic", topic}
            };
            send(response.dump());

        } else if (type == "unsubscribe") {
            if (!msg.contains("topic") || !msg["topic"].is_string()) {
                std::cerr << "[WebSocketSession] Unsubscribe missing 'topic' field" << std::endl;
                return;
            }
            std::string topic = msg["topic"];
            broker_->unsubscribe(topic, clientId_);

        } else if (type == "publish") {
            if (!msg.contains("topic") || !msg["topic"].is_string()) {
                std::cerr << "[WebSocketSession] Publish missing 'topic' field" << std::endl;
                return;
            }
            if (!msg.contains("data") || !msg["data"].is_string()) {
                std::cerr << "[WebSocketSession] Publish missing or invalid 'data' field" << std::endl;
                return;
            }
            std::string topic = msg["topic"];
            // Decode Base64-encoded data from client
            std::string encodedData = msg["data"];
            std::vector<uint8_t> data = utils::Base64::decode(encodedData);
            broker_->publish(topic, data, clientId_);

        } else if (type == "ping") {
            // Respond with pong
            json response = {
                {"type", "pong"},
                {"timestamp", msg.value("timestamp", 0)}
            };
            send(response.dump());
        }

    } catch (const json::parse_error& e) {
        std::cerr << "[WebSocketSession] JSON parse error: " << e.what() << std::endl;
    } catch (const json::type_error& e) {
        std::cerr << "[WebSocketSession] JSON type error: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "[WebSocketSession] Message handling error: " << e.what() << std::endl;
    }
}

// ============================================================================
// PubSubServer Implementation
// ============================================================================

PubSubServer::PubSubServer(unsigned short port)
    : acceptor_(ioc_)
    , port_(port)
    , running_(false) {
}

PubSubServer::~PubSubServer() {
    stop();
}

void PubSubServer::start() {
    if (running_) {
        return;
    }

    // Setup acceptor
    tcp::endpoint endpoint{tcp::v4(), port_};
    acceptor_.open(endpoint.protocol());
    acceptor_.set_option(net::socket_base::reuse_address(true));
    acceptor_.bind(endpoint);
    acceptor_.listen(net::socket_base::max_listen_connections);

    std::cout << "[PubSubServer] Listening on port " << port_ << std::endl;

    running_ = true;
    doAccept();

    // Run in separate thread
    std::thread([this]() {
        ioc_.run();
    }).detach();
}

void PubSubServer::stop() {
    if (!running_) {
        return;
    }

    running_ = false;
    acceptor_.close();
    ioc_.stop();

    std::cout << "[PubSubServer] Server stopped" << std::endl;
}

void PubSubServer::doAccept() {
    acceptor_.async_accept(
        [this](beast::error_code ec, tcp::socket socket) {
            onAccept(ec, std::move(socket));
        }
    );
}

void PubSubServer::onAccept(beast::error_code ec, tcp::socket socket) {
    if (ec) {
        std::cerr << "[PubSubServer] Accept error: " << ec.message() << std::endl;
    } else {
        // Create new session
        auto session = std::make_shared<WebSocketSession>(std::move(socket), &broker_);

        {
            std::lock_guard<std::mutex> lock(sessionsMutex_);
            sessions_.insert(session);
        }

        session->run();
    }

    // Accept next connection
    if (running_) {
        doAccept();
    }
}

} // namespace server
