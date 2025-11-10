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
