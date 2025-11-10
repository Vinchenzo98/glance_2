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
