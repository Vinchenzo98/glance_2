#pragma once

#include <QWidget>
#include <QTimer>
#include <vector>

namespace glance {

class AudioVisualizer : public QWidget {
    Q_OBJECT

public:
    explicit AudioVisualizer(QWidget *parent = nullptr);
    ~AudioVisualizer() override = default;

public slots:
    void updateLevel(double level_db);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double current_level_db_;
    std::vector<double> level_history_;
    static constexpr size_t MAX_HISTORY = 100;
    QTimer* update_timer_;
};

} // namespace glance
