#include "SettingsDialog.h"
#include "ui_SettingsDialog.h"
#include "../core/ConfigManager.h"
#include <spdlog/spdlog.h>

namespace glance {

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SettingsDialog) {

    ui->setupUi(this);
    loadSettings();
}

SettingsDialog::~SettingsDialog() {
    delete ui;
}

void SettingsDialog::loadSettings() {
    auto& config = ConfigManager::instance();

    // Load audio settings
    ui->vadThresholdSpinBox->setValue(config.getVadThreshold());
    ui->silenceDurationSpinBox->setValue(config.getSilenceDuration());

    // Load LLM settings
    ui->endpointLineEdit->setText(config.getLlmEndpoint());
    ui->timeoutSpinBox->setValue(config.getLlmTimeout());

    // Load Whisper settings
    ui->threadsSpinBox->setValue(config.getWhisperThreads());

    // TODO: Populate device combo box with available devices
    // This would require access to AudioCapture

    spdlog::debug("Settings loaded into dialog");
}

void SettingsDialog::saveSettings() {
    auto& config = ConfigManager::instance();

    // Save audio settings
    config.setVadThreshold(ui->vadThresholdSpinBox->value());
    config.setSilenceDuration(ui->silenceDurationSpinBox->value());

    // Save LLM settings
    config.setLlmEndpoint(ui->endpointLineEdit->text());
    config.setLlmTimeout(ui->timeoutSpinBox->value());

    // Save Whisper settings
    config.setWhisperThreads(ui->threadsSpinBox->value());

    config.save();
    spdlog::info("Settings saved from dialog");
}

void SettingsDialog::accept() {
    saveSettings();
    QDialog::accept();
}

} // namespace glance
