#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "SettingsDialog.h"
#include "AudioVisualizer.h"
#include "../core/AudioManager.h"
#include "../glance/Version.h"
#include <QMessageBox>
#include <QVBoxLayout>
#include <spdlog/spdlog.h>

namespace glance {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {

    ui->setupUi(this);

    // Set window title with version
    setWindowTitle(QString("Glance AI Assistant v%1").arg(VERSION));

    // Replace visualizer label with actual AudioVisualizer widget
    auto* visualizer = new AudioVisualizer(this);
    visualizer->setMinimumHeight(100);
    visualizer->setMaximumHeight(150);

    // Replace the label in the layout
    auto* layout = qobject_cast<QVBoxLayout*>(ui->centralwidget->layout());
    if (layout) {
        layout->replaceWidget(ui->visualizerLabel, visualizer);
        delete ui->visualizerLabel;
        ui->visualizerLabel = nullptr;
    }

    // Initialize audio manager
    audio_manager_ = std::make_unique<AudioManager>();

    if (!audio_manager_->initialize()) {
        QMessageBox::critical(this, "Initialization Error",
            "Failed to initialize audio system. Please check the logs.");
        spdlog::error("AudioManager initialization failed in MainWindow");
    }

    // Setup connections
    setupConnections();

    // Connect visualizer to audio manager
    if (audio_manager_) {
        connect(audio_manager_.get(), &AudioManager::audioLevelChanged,
                visualizer, &AudioVisualizer::updateLevel);
    }

    updateStatusBar("Ready");
    spdlog::info("MainWindow initialized");
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::setupConnections() {
    // Button connections
    connect(ui->startButton, &QPushButton::clicked,
            this, &MainWindow::onStartClicked);
    connect(ui->stopButton, &QPushButton::clicked,
            this, &MainWindow::onStopClicked);
    connect(ui->clearButton, &QPushButton::clicked,
            this, &MainWindow::onClearClicked);
    connect(ui->settingsButton, &QPushButton::clicked,
            this, &MainWindow::onSettingsClicked);

    // Audio manager connections
    if (audio_manager_) {
        connect(audio_manager_.get(), &AudioManager::stateChanged,
                this, &MainWindow::onStateChanged);
        connect(audio_manager_.get(), &AudioManager::transcriptionReady,
                this, &MainWindow::onTranscriptionReady);
        connect(audio_manager_.get(), &AudioManager::llmResponseReady,
                this, &MainWindow::onLLMResponseReady);
        connect(audio_manager_.get(), &AudioManager::errorOccurred,
                this, &MainWindow::onErrorOccurred);
        connect(audio_manager_.get(), &AudioManager::audioLevelChanged,
                this, &MainWindow::onAudioLevelChanged);
    }
}

void MainWindow::onStartClicked() {
    spdlog::info("Start button clicked");

    if (audio_manager_) {
        audio_manager_->startRecording();
    }
}

void MainWindow::onStopClicked() {
    spdlog::info("Stop button clicked");

    if (audio_manager_) {
        audio_manager_->stopRecording();
    }
}

void MainWindow::onClearClicked() {
    spdlog::info("Clear button clicked");

    ui->transcriptionText->clear();
    ui->responseText->clear();
    updateStatusBar("Display cleared");
}

void MainWindow::onSettingsClicked() {
    spdlog::info("Settings button clicked");

    SettingsDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        spdlog::info("Settings saved");
        // Reload settings if needed
    }
}

void MainWindow::onStateChanged(AppState state) {
    updateUIState(state);

    switch (state) {
        case AppState::Idle:
            updateStatusBar("Ready");
            break;
        case AppState::Recording:
            updateStatusBar("Recording...");
            break;
        case AppState::Transcribing:
            updateStatusBar("Transcribing...");
            break;
        case AppState::WaitingForLLM:
            updateStatusBar("Waiting for LLM response...");
            break;
        case AppState::Error:
            updateStatusBar("Error occurred");
            break;
    }
}

void MainWindow::onTranscriptionReady(QString text) {
    spdlog::info("Displaying transcription in UI");
    ui->transcriptionText->setPlainText(text);
}

void MainWindow::onLLMResponseReady(QString response) {
    spdlog::info("Displaying LLM response in UI");
    ui->responseText->setPlainText(response);
}

void MainWindow::onErrorOccurred(QString error) {
    spdlog::error("Error displayed in UI: {}", error.toStdString());
    updateStatusBar("Error: " + error);
    QMessageBox::warning(this, "Error", error);
}

void MainWindow::onAudioLevelChanged(double level_db) {
    // Audio level visualization is handled by AudioVisualizer widget
    // This slot can be used for additional processing if needed
}

void MainWindow::updateUIState(AppState state) {
    bool is_recording = (state == AppState::Recording);
    bool is_idle = (state == AppState::Idle);

    ui->startButton->setEnabled(is_idle);
    ui->stopButton->setEnabled(is_recording);
}

void MainWindow::updateStatusBar(const QString& message) {
    ui->statusBar->showMessage(message);
}

} // namespace glance
