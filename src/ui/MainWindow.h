#pragma once

#include <QMainWindow>
#include <memory>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

namespace glance {

class AudioManager;
enum class AppState;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartClicked();
    void onStopClicked();
    void onClearClicked();
    void onSettingsClicked();

    void onStateChanged(AppState state);
    void onTranscriptionReady(QString text);
    void onLLMResponseReady(QString response);
    void onErrorOccurred(QString error);
    void onAudioLevelChanged(double level_db);

private:
    void setupConnections();
    void updateUIState(AppState state);
    void updateStatusBar(const QString& message);

    Ui::MainWindow *ui;
    std::unique_ptr<AudioManager> audio_manager_;
};

} // namespace glance
