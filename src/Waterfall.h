#pragma once
#include <QMouseEvent>
#include <QPainter>
#include <QWidget>
#include <functional>

// Placeholder: a 0-3000 Hz scale with click-to-tune. No DSP yet.
class Waterfall : public QWidget {
public:
    std::function<void(int)> onTune;
    Waterfall() { setMinimumHeight(120); }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.fillRect(rect(), QColor("#0e141b"));
        p.setPen(QColor("#6b7785"));
        for (int hz = 500; hz < 3000; hz += 500) {
            const int x = hz * width() / 3000;
            p.drawLine(x, 16, x, height());
            p.drawText(x - 14, 12, QString::number(hz));
        }
        p.setPen(QPen(QColor("#66c0f4"), 2));
        const int x = m_hz * width() / 3000;
        p.drawLine(x, 16, x, height());
    }
    void mousePressEvent(QMouseEvent *e) override {
        if (e->button() != Qt::LeftButton) return;
        m_hz = qBound(0, int(e->position().x() * 3000 / width()), 3000);
        update();
        if (onTune) onTune(m_hz);
    }

private:
    int m_hz = 1000;
};
