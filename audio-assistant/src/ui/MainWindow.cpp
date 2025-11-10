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
