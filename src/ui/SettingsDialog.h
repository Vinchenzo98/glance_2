#pragma once

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui { class SettingsDialog; }
QT_END_NAMESPACE

namespace glance {

class SettingsDialog : public QDialog {
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget *parent = nullptr);
    ~SettingsDialog();

private slots:
    void accept() override;

private:
    void loadSettings();
    void saveSettings();

    Ui::SettingsDialog *ui;
};

} // namespace glance
