# REAL-TIME AI ASSISTANT PROJECT PLAN
## C++ Desktop Application Architecture & Implementation Guide

**Timeline:** 12-16 weeks  
**Goal:** Production-ready C++ desktop real-time AI assistant with video/audio streaming

---

## TABLE OF CONTENTS
1. [Technology Stack](#technology-stack)
2. [Phase 1: Core Audio Streaming](#phase-1-core-audio-streaming)
3. [Phase 2A: Video Integration](#phase-2a-video-integration)
4. [Phase 2B: RAG System](#phase-2b-rag-system)
5. [Phase 3A: Privacy Features](#phase-3a-privacy-features)
6. [Phase 3B: AI Real-Time Suggestions](#phase-3b-ai-real-time-suggestions)
7. [Phase 3C: Full Integration](#phase-3c-full-integration)
8. [Build System & Dependencies](#build-system--dependencies)

---

## TECHNOLOGY STACK

### Core Technologies
- **Language:** C++17/20
- **Build System:** CMake 3.20+
- **GUI Framework:** Qt 6.x (cross-platform desktop)
- **Networking:** Boost.Asio / Qt Network (WebSocket)
- **Audio:** PortAudio / RtAudio
- **Video:** FFmpeg / OpenCV
- **Threading:** std::thread, std::async
- **JSON:** nlohmann/json
- **HTTP Client:** libcurl / cpp-httplib
- **Testing:** Google Test + Google Mock

### External Services
- **AI:** Anthropic Claude API
- **Vector DB:** Qdrant (for RAG)
- **Embeddings:** ONNX Runtime (local) or OpenAI API

---

# PHASE 1: CORE AUDIO STREAMING
**Duration:** 2-3 weeks  
**Success Criteria:** End-to-end latency < 100ms, stable connections

## 1. Architecture Overview

```
┌──────────────────────────────────┐
│   C++ Desktop Application        │
│                                  │
│  ┌────────────────────────────┐ │
│  │   Audio Capture Thread     │ │
│  │   (PortAudio/RtAudio)      │ │
│  └───────────┬────────────────┘ │
│              │                   │
│              ▼                   │
│  ┌────────────────────────────┐ │
│  │   Observer Pattern         │ │
│  │   (AudioObserver)          │ │
│  └───────────┬────────────────┘ │
│              │                   │
│              ▼                   │
│  ┌────────────────────────────┐ │
│  │   WebSocket Client         │ │
│  │   (Boost.Beast/Qt)         │ │
│  └───────────┬────────────────┘ │
│              │                   │
└──────────────┼───────────────────┘
               │ TCP/WebSocket
               ▼
┌──────────────────────────────────┐
│   Server (C++ or Node.js)        │
│                                  │
│  ┌────────────────────────────┐ │
│  │   Pub/Sub Broker           │ │
│  │   (Message Router)         │ │
│  └────────────────────────────┘ │
└──────────────────────────────────┘
```

## 2. Project Structure

```
audio-assistant/
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   ├── audio/
│   │   ├── AudioCapture.h
│   │   ├── AudioCapture.cpp
│   │   ├── AudioObserver.h
│   │   └── AudioObserver.cpp
│   ├── network/
│   │   ├── WebSocketClient.h
│   │   ├── WebSocketClient.cpp
│   │   ├── PubSubClient.h
│   │   └── PubSubClient.cpp
│   ├── server/
│   │   ├── PubSubBroker.h
│   │   ├── PubSubBroker.cpp
│   │   ├── PubSubServer.h
│   │   └── PubSubServer.cpp
│   ├── ui/
│   │   ├── MainWindow.h
│   │   ├── MainWindow.cpp
│   │   └── MainWindow.ui
│   └── utils/
│       ├── Logger.h
│       └── Base64.h
├── tests/
│   ├── AudioCaptureTest.cpp
│   ├── PubSubBrokerTest.cpp
│   └── IntegrationTest.cpp
└── third_party/
    └── (external dependencies)
```

## 3. CMakeLists.txt Configuration

```cmake
cmake_minimum_required(VERSION 3.20)
project(AudioAssistant VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find packages
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network WebSockets)
find_package(Boost REQUIRED COMPONENTS system thread)
find_package(OpenSSL REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(GTest REQUIRED)

# PortAudio
find_library(PORTAUDIO_LIBRARY portaudio)
find_path(PORTAUDIO_INCLUDE_DIR portaudio.h)

# Source files
set(SOURCES
    src/main.cpp
    src/audio/AudioCapture.cpp
    src/audio/AudioObserver.cpp
    src/network/WebSocketClient.cpp
    src/network/PubSubClient.cpp
    src/ui/MainWindow.cpp
)

set(HEADERS
    src/audio/AudioCapture.h
    src/audio/AudioObserver.h
    src/network/WebSocketClient.h
    src/network/PubSubClient.h
    src/ui/MainWindow.h
)

# Create executable
add_executable(AudioAssistant ${SOURCES} ${HEADERS})

# Link libraries
target_link_libraries(AudioAssistant
    Qt6::Core
    Qt6::Widgets
    Qt6::Network
    Qt6::WebSockets
    Boost::system
    Boost::thread
    OpenSSL::SSL
    OpenSSL::Crypto
    nlohmann_json::nlohmann_json
    ${PORTAUDIO_LIBRARY}
)

target_include_directories(AudioAssistant PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${PORTAUDIO_INCLUDE_DIR}
)

# Server executable
add_executable(AudioServer
    src/server/PubSubBroker.cpp
    src/server/PubSubServer.cpp
)

target_link_libraries(AudioServer
    Boost::system
    Boost::thread
    nlohmann_json::nlohmann_json
)

# Tests
enable_testing()
add_subdirectory(tests)
```

## 4. Audio Capture Implementation

### AudioCapture.h
```cpp
#pragma once
#include <portaudio.h>
#include <vector>
#include <functional>
#include <atomic>
#include <memory>

namespace audio {

struct AudioConfig {
    int sampleRate = 48000;
    int channels = 1;
    int framesPerBuffer = 512;
    PaSampleFormat format = paInt16;
};

class AudioCapture {
public:
    using AudioCallback = std::function<void(const std::vector<int16_t>&, size_t)>;

    explicit AudioCapture(const AudioConfig& config = AudioConfig{});
    ~AudioCapture();

    bool initialize();
    bool start();
    bool stop();
    bool isCapturing() const { return isCapturing_; }

    void setCallback(AudioCallback callback);
    
    // Get device info
    static std::vector<std::string> getInputDevices();
    static int getDefaultInputDevice();

private:
    static int audioCallback(
        const void* inputBuffer,
        void* outputBuffer,
        unsigned long framesPerBuffer,
        const PaStreamCallbackTimeInfo* timeInfo,
        PaStreamCallbackFlags statusFlags,
        void* userData
    );

    AudioConfig config_;
    PaStream* stream_;
    std::atomic<bool> isCapturing_;
    AudioCallback callback_;
};

} // namespace audio
```

### AudioCapture.cpp
```cpp
#include "AudioCapture.h"
#include <iostream>
#include <cstring>

namespace audio {

AudioCapture::AudioCapture(const AudioConfig& config)
    : config_(config), stream_(nullptr), isCapturing_(false) {
}

AudioCapture::~AudioCapture() {
    stop();
    if (stream_) {
        Pa_CloseStream(stream_);
    }
    Pa_Terminate();
}

bool AudioCapture::initialize() {
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        std::cerr << "[AudioCapture] Failed to initialize: " 
                  << Pa_GetErrorText(err) << std::endl;
        return false;
    }

    PaStreamParameters inputParams;
    inputParams.device = Pa_GetDefaultInputDevice();
    
    if (inputParams.device == paNoDevice) {
        std::cerr << "[AudioCapture] No input device found" << std::endl;
        return false;
    }

    inputParams.channelCount = config_.channels;
    inputParams.sampleFormat = config_.format;
    inputParams.suggestedLatency = 
        Pa_GetDeviceInfo(inputParams.device)->defaultLowInputLatency;
    inputParams.hostApiSpecificStreamInfo = nullptr;

    err = Pa_OpenStream(
        &stream_,
        &inputParams,
        nullptr,  // No output
        config_.sampleRate,
        config_.framesPerBuffer,
        paClipOff,
        &AudioCapture::audioCallback,
        this
    );

    if (err != paNoError) {
        std::cerr << "[AudioCapture] Failed to open stream: " 
                  << Pa_GetErrorText(err) << std::endl;
        return false;
    }

    std::cout << "[AudioCapture] Initialized successfully" << std::endl;
    return true;
}

bool AudioCapture::start() {
    if (!stream_) {
        std::cerr << "[AudioCapture] Stream not initialized" << std::endl;
        return false;
    }

    PaError err = Pa_StartStream(stream_);
    if (err != paNoError) {
        std::cerr << "[AudioCapture] Failed to start: " 
                  << Pa_GetErrorText(err) << std::endl;
        return false;
    }

    isCapturing_ = true;
    std::cout << "[AudioCapture] Started capturing" << std::endl;
    return true;
}

bool AudioCapture::stop() {
    if (!stream_ || !isCapturing_) {
        return false;
    }

    isCapturing_ = false;
    PaError err = Pa_StopStream(stream_);
    
    if (err != paNoError) {
        std::cerr << "[AudioCapture] Failed to stop: " 
                  << Pa_GetErrorText(err) << std::endl;
        return false;
    }

    std::cout << "[AudioCapture] Stopped capturing" << std::endl;
    return true;
}

void AudioCapture::setCallback(AudioCallback callback) {
    callback_ = std::move(callback);
}

int AudioCapture::audioCallback(
    const void* inputBuffer,
    void* outputBuffer,
    unsigned long framesPerBuffer,
    const PaStreamCallbackTimeInfo* timeInfo,
    PaStreamCallbackFlags statusFlags,
    void* userData
) {
    auto* self = static_cast<AudioCapture*>(userData);
    
    if (!self->callback_) {
        return paContinue;
    }

    const auto* buffer = static_cast<const int16_t*>(inputBuffer);
    size_t numSamples = framesPerBuffer * self->config_.channels;
    
    std::vector<int16_t> audioData(buffer, buffer + numSamples);
    
    // Call user callback
    self->callback_(audioData, numSamples);

    return paContinue;
}

std::vector<std::string> AudioCapture::getInputDevices() {
    std::vector<std::string> devices;
    
    Pa_Initialize();
    int numDevices = Pa_GetDeviceCount();
    
    for (int i = 0; i < numDevices; i++) {
        const PaDeviceInfo* deviceInfo = Pa_GetDeviceInfo(i);
        if (deviceInfo->maxInputChannels > 0) {
            devices.push_back(deviceInfo->name);
        }
    }
    
    Pa_Terminate();
    return devices;
}

int AudioCapture::getDefaultInputDevice() {
    Pa_Initialize();
    int device = Pa_GetDefaultInputDevice();
    Pa_Terminate();
    return device;
}

} // namespace audio
```

## 5. Observer Pattern Implementation

### AudioObserver.h
```cpp
#pragma once
#include <vector>
#include <functional>
#include <mutex>
#include <memory>
#include "AudioCapture.h"

namespace audio {

struct AudioChunk {
    std::vector<int16_t> data;
    size_t sampleRate;
    size_t channels;
    uint64_t timestamp;
};

class IAudioListener {
public:
    virtual ~IAudioListener() = default;
    virtual void onAudioData(const AudioChunk& chunk) = 0;
};

class AudioObserver {
public:
    AudioObserver();
    ~AudioObserver();

    // Observer pattern methods
    void addListener(std::shared_ptr<IAudioListener> listener);
    void removeListener(std::shared_ptr<IAudioListener> listener);
    
    // Audio control
    bool start();
    bool stop();
    bool isActive() const;

    // Configuration
    void setConfig(const AudioConfig& config);
    AudioConfig getConfig() const { return config_; }

private:
    void notifyListeners(const AudioChunk& chunk);
    void handleAudioData(const std::vector<int16_t>& data, size_t numSamples);

    std::unique_ptr<AudioCapture> capture_;
    std::vector<std::shared_ptr<IAudioListener>> listeners_;
    std::mutex listenersMutex_;
    AudioConfig config_;
};

} // namespace audio
```

### AudioObserver.cpp
```cpp
#include "AudioObserver.h"
#include <iostream>
#include <chrono>
#include <algorithm>

namespace audio {

AudioObserver::AudioObserver()
    : config_(AudioConfig{}) {
    capture_ = std::make_unique<AudioCapture>(config_);
}

AudioObserver::~AudioObserver() {
    stop();
}

void AudioObserver::addListener(std::shared_ptr<IAudioListener> listener) {
    std::lock_guard<std::mutex> lock(listenersMutex_);
    listeners_.push_back(listener);
    std::cout << "[AudioObserver] Listener added. Total: " 
              << listeners_.size() << std::endl;
}

void AudioObserver::removeListener(std::shared_ptr<IAudioListener> listener) {
    std::lock_guard<std::mutex> lock(listenersMutex_);
    listeners_.erase(
        std::remove(listeners_.begin(), listeners_.end(), listener),
        listeners_.end()
    );
    std::cout << "[AudioObserver] Listener removed. Total: " 
              << listeners_.size() << std::endl;
}

bool AudioObserver::start() {
    if (!capture_->initialize()) {
        return false;
    }

    // Set callback to handle audio data
    capture_->setCallback(
        [this](const std::vector<int16_t>& data, size_t numSamples) {
            handleAudioData(data, numSamples);
        }
    );

    return capture_->start();
}

bool AudioObserver::stop() {
    return capture_->stop();
}

bool AudioObserver::isActive() const {
    return capture_->isCapturing();
}

void AudioObserver::setConfig(const AudioConfig& config) {
    config_ = config;
    capture_ = std::make_unique<AudioCapture>(config_);
}

void AudioObserver::handleAudioData(
    const std::vector<int16_t>& data, 
    size_t numSamples
) {
    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()
    ).count();

    AudioChunk chunk{
        data,
        static_cast<size_t>(config_.sampleRate),
        static_cast<size_t>(config_.channels),
        static_cast<uint64_t>(timestamp)
    };

    notifyListeners(chunk);
}

void AudioObserver::notifyListeners(const AudioChunk& chunk) {
    std::lock_guard<std::mutex> lock(listenersMutex_);
    
    for (auto& listener : listeners_) {
        try {
            listener->onAudioData(chunk);
        } catch (const std::exception& e) {
            std::cerr << "[AudioObserver] Listener error: " 
                      << e.what() << std::endl;
        }
    }
}

} // namespace audio
```

## 6. WebSocket Client (Qt Implementation)

### WebSocketClient.h
```cpp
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
```

### WebSocketClient.cpp
```cpp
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
```

## 7. Pub/Sub Client

### PubSubClient.h
```cpp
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
```

### PubSubClient.cpp
```cpp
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
```

## 8. Main Application Integration

### main.cpp
```cpp
#include <QApplication>
#include "ui/MainWindow.h"
#include "audio/AudioObserver.h"
#include "network/PubSubClient.h"
#include <memory>
#include <iostream>

// Audio listener that publishes to Pub/Sub
class AudioPublisher : public audio::IAudioListener {
public:
    explicit AudioPublisher(network::PubSubClient* client)
        : client_(client) {}
    
    void onAudioData(const audio::AudioChunk& chunk) override {
        // Convert audio data to bytes
        const auto* byteData = reinterpret_cast<const uint8_t*>(chunk.data.data());
        size_t byteSize = chunk.data.size() * sizeof(int16_t);
        
        std::vector<uint8_t> audioBytes(byteData, byteData + byteSize);
        
        // Publish to server
        client_->publish("audio-stream", audioBytes);
    }

private:
    network::PubSubClient* client_;
};

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    
    // Create audio observer
    auto audioObserver = std::make_shared<audio::AudioObserver>();
    
    // Create pub/sub client
    auto pubSubClient = std::make_unique<network::PubSubClient>(
        "ws://localhost:8080"
    );
    
    // Connect audio observer to pub/sub
    auto audioPublisher = std::make_shared<AudioPublisher>(pubSubClient.get());
    audioObserver->addListener(audioPublisher);
    
    // Subscribe to receive audio from others
    pubSubClient->subscribe("audio-stream", [](const network::Message& msg) {
        std::cout << "[App] Received audio: " << msg.data.size() 
                  << " bytes from " << msg.publisherId << std::endl;
        // TODO: Play audio
    });
    
    // Connect to server
    pubSubClient->connect();
    
    // Create and show main window
    MainWindow window(audioObserver.get(), pubSubClient.get());
    window.show();
    
    return app.exec();
}
```

## 9. Qt Main Window UI

### MainWindow.h
```cpp
#pragma once
#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QVBoxLayout>
#include "audio/AudioObserver.h"
#include "network/PubSubClient.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(
        audio::AudioObserver* audioObserver,
        network::PubSubClient* pubSubClient,
        QWidget* parent = nullptr
    );
    ~MainWindow();

private slots:
    void onStartCapture();
    void onStopCapture();
    void onConnectionStatusChanged(bool connected);
    void onLatencyUpdate(int milliseconds);

private:
    void setupUI();
    void updateStatus(bool connected);

    audio::AudioObserver* audioObserver_;
    network::PubSubClient* pubSubClient_;
    
    // UI Elements
    QLabel* statusLabel_;
    QLabel* latencyLabel_;
    QPushButton* startButton_;
    QPushButton* stopButton_;
    QTextEdit* logText_;
    
    bool isCapturing_;
};
```

### MainWindow.cpp
```cpp
#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QDateTime>

MainWindow::MainWindow(
    audio::AudioObserver* audioObserver,
    network::PubSubClient* pubSubClient,
    QWidget* parent
)
    : QMainWindow(parent)
    , audioObserver_(audioObserver)
    , pubSubClient_(pubSubClient)
    , isCapturing_(false) {
    
    setupUI();
    
    // Connect signals
    connect(pubSubClient_, &network::PubSubClient::connectionStatusChanged,
            this, &MainWindow::onConnectionStatusChanged);
    connect(pubSubClient_, &network::PubSubClient::latencyMeasured,
            this, &MainWindow::onLatencyUpdate);
    
    setWindowTitle("Audio Streaming Assistant");
    resize(800, 600);
}

MainWindow::~MainWindow() {
    if (isCapturing_) {
        audioObserver_->stop();
    }
}

void MainWindow::setupUI() {
    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    
    // Status Group
    QGroupBox* statusGroup = new QGroupBox("Connection Status", this);
    QVBoxLayout* statusLayout = new QVBoxLayout(statusGroup);
    
    statusLabel_ = new QLabel("Status: Disconnected", this);
    statusLabel_->setStyleSheet("QLabel { padding: 10px; border-radius: 5px; background: #ff5555; color: white; }");
    statusLayout->addWidget(statusLabel_);
    
    latencyLabel_ = new QLabel("Latency: -- ms", this);
    latencyLabel_->setStyleSheet("QLabel { padding: 5px; }");
    statusLayout->addWidget(latencyLabel_);
    
    mainLayout->addWidget(statusGroup);
    
    // Controls Group
    QGroupBox* controlsGroup = new QGroupBox("Audio Controls", this);
    QHBoxLayout* controlsLayout = new QHBoxLayout(controlsGroup);
    
    startButton_ = new QPushButton("Start Capture", this);
    stopButton_ = new QPushButton("Stop Capture", this);
    stopButton_->setEnabled(false);
    
    connect(startButton_, &QPushButton::clicked, this, &MainWindow::onStartCapture);
    connect(stopButton_, &QPushButton::clicked, this, &MainWindow::onStopCapture);
    
    controlsLayout->addWidget(startButton_);
    controlsLayout->addWidget(stopButton_);
    
    mainLayout->addWidget(controlsGroup);
    
    // Log Group
    QGroupBox* logGroup = new QGroupBox("Activity Log", this);
    QVBoxLayout* logLayout = new QVBoxLayout(logGroup);
    
    logText_ = new QTextEdit(this);
    logText_->setReadOnly(true);
    logText_->setStyleSheet("QTextEdit { background: #2a2a2a; color: #ffffff; font-family: monospace; }");
    logLayout->addWidget(logText_);
    
    mainLayout->addWidget(logGroup);
    
    setCentralWidget(centralWidget);
}

void MainWindow::onStartCapture() {
    if (audioObserver_->start()) {
        isCapturing_ = true;
        startButton_->setEnabled(false);
        stopButton_->setEnabled(true);
        
        QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
        logText_->append(QString("[%1] Audio capture started").arg(timestamp));
    } else {
        logText_->append("Failed to start audio capture");
    }
}

void MainWindow::onStopCapture() {
    if (audioObserver_->stop()) {
        isCapturing_ = false;
        startButton_->setEnabled(true);
        stopButton_->setEnabled(false);
        
        QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
        logText_->append(QString("[%1] Audio capture stopped").arg(timestamp));
    }
}

void MainWindow::onConnectionStatusChanged(bool connected) {
    updateStatus(connected);
    
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString status = connected ? "Connected" : "Disconnected";
    logText_->append(QString("[%1] %2 to server").arg(timestamp, status));
}

void MainWindow::onLatencyUpdate(int milliseconds) {
    latencyLabel_->setText(QString("Latency: %1 ms").arg(milliseconds));
}

void MainWindow::updateStatus(bool connected) {
    if (connected) {
        statusLabel_->setText("Status: Connected");
        statusLabel_->setStyleSheet("QLabel { padding: 10px; border-radius: 5px; background: #55ff55; color: black; }");
    } else {
        statusLabel_->setText("Status: Disconnected");
        statusLabel_->setStyleSheet("QLabel { padding: 10px; border-radius: 5px; background: #ff5555; color: white; }");
    }
}
```

---

