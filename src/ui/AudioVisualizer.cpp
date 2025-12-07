#include "AudioVisualizer.h"
#include <QPainter>
#include <QPaintEvent>
#include <cmath>

namespace glance {

AudioVisualizer::AudioVisualizer(QWidget *parent)
    : QWidget(parent)
    , current_level_db_(-60.0) {

    // Set background
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::black);
    setPalette(pal);

    // Setup update timer for smooth animation
    update_timer_ = new QTimer(this);
    connect(update_timer_, &QTimer::timeout, this, QOverload<>::of(&AudioVisualizer::update));
    update_timer_->start(33); // ~30 FPS
}

void AudioVisualizer::updateLevel(double level_db) {
    current_level_db_ = level_db;

    // Add to history
    level_history_.push_back(level_db);
    if (level_history_.size() > MAX_HISTORY) {
        level_history_.erase(level_history_.begin());
    }
}

void AudioVisualizer::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int w = width();
    int h = height();

    // Draw background
    painter.fillRect(rect(), Qt::black);

    // Draw level meter (vertical bar on the right)
    int meter_width = 40;
    int meter_x = w - meter_width - 10;
    int meter_y = 10;
    int meter_h = h - 20;

    // Draw meter background
    painter.setPen(Qt::darkGray);
    painter.drawRect(meter_x, meter_y, meter_width, meter_h);

    // Calculate level percentage (-60dB to 0dB range)
    double level_normalized = (current_level_db_ + 60.0) / 60.0;
    level_normalized = std::max(0.0, std::min(1.0, level_normalized));

    // Draw level bar
    int bar_height = static_cast<int>(level_normalized * meter_h);
    QColor level_color;

    if (level_normalized > 0.8) {
        level_color = QColor(255, 0, 0); // Red (too loud)
    } else if (level_normalized > 0.5) {
        level_color = QColor(0, 255, 0); // Green (good)
    } else {
        level_color = QColor(100, 100, 100); // Gray (quiet)
    }

    painter.fillRect(meter_x, meter_y + meter_h - bar_height,
                     meter_width, bar_height, level_color);

    // Draw waveform/history
    if (level_history_.size() > 1) {
        painter.setPen(QPen(QColor(0, 200, 255), 2));

        int history_width = w - meter_width - 30;
        double x_step = static_cast<double>(history_width) / MAX_HISTORY;

        for (size_t i = 1; i < level_history_.size(); ++i) {
            double level1 = (level_history_[i - 1] + 60.0) / 60.0;
            double level2 = (level_history_[i] + 60.0) / 60.0;

            level1 = std::max(0.0, std::min(1.0, level1));
            level2 = std::max(0.0, std::min(1.0, level2));

            int x1 = static_cast<int>((i - 1) * x_step);
            int x2 = static_cast<int>(i * x_step);
            int y1 = h / 2 - static_cast<int>((level1 - 0.5) * h * 0.8);
            int y2 = h / 2 - static_cast<int>((level2 - 0.5) * h * 0.8);

            painter.drawLine(x1, y1, x2, y2);
        }
    }

    // Draw dB label
    painter.setPen(Qt::white);
    painter.drawText(meter_x, meter_y + meter_h + 15,
                     QString("%1 dB").arg(current_level_db_, 0, 'f', 1));
}

} // namespace glance
