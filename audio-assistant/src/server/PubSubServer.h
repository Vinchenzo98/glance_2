#pragma once
#include "PubSubBroker.h"
#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <memory>
#include <string>
#include <set>
#include <mutex>

namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = boost::asio::ip::tcp;

namespace server {

/**
 * WebSocket session representing a single client connection.
 *
 * Each session:
 * - Maintains a WebSocket connection to a client
 * - Implements ISubscriber to receive broker messages
 * - Handles incoming messages from the client
 * - Forwards messages to the pub/sub broker
 */
class WebSocketSession : public ISubscriber,
                         public std::enable_shared_from_this<WebSocketSession> {
public:
    explicit WebSocketSession(tcp::socket socket, PubSubBroker* broker);
    ~WebSocketSession();

    void run();
    void send(const std::string& message);

    // ISubscriber interface
    void onMessage(const BrokerMessage& message) override;
    std::string getId() const override { return clientId_; }

private:
    void doRead();
    void onRead(beast::error_code ec, std::size_t bytes_transferred);
    void doWrite();
    void handleMessage(const std::string& message);

    websocket::stream<tcp::socket> ws_;
    PubSubBroker* broker_;
    beast::flat_buffer buffer_;
    std::string clientId_;
    std::vector<std::string> writeQueue_;
    std::mutex writeMutex_;
};

/**
 * Pub/Sub WebSocket server.
 *
 * This server:
 * - Accepts WebSocket connections from clients
 * - Creates a session for each client
 * - Routes messages through the pub/sub broker
 *
 * Protocol:
 * - Messages are JSON-formatted
 * - Message types: subscribe, unsubscribe, publish, ping
 *
 * Usage:
 *   PubSubServer server(8080);
 *   server.start();
 *   // Server runs until stopped
 *   server.stop();
 */
class PubSubServer {
public:
    explicit PubSubServer(unsigned short port);
    ~PubSubServer();

    /**
     * Start the server (non-blocking).
     * Creates worker threads to handle connections.
     */
    void start();

    /**
     * Stop the server and close all connections.
     */
    void stop();

    /**
     * Check if server is running.
     */
    bool isRunning() const { return running_; }

    /**
     * Get the pub/sub broker.
     */
    PubSubBroker* getBroker() { return &broker_; }

private:
    void doAccept();
    void onAccept(beast::error_code ec, tcp::socket socket);

    net::io_context ioc_;
    tcp::acceptor acceptor_;
    PubSubBroker broker_;
    unsigned short port_;
    bool running_;

    std::set<std::shared_ptr<WebSocketSession>> sessions_;
    std::mutex sessionsMutex_;
};

} // namespace server
