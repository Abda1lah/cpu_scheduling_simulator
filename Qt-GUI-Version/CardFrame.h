#pragma once
// ============================================================================
// CardFrame.h
// A rounded off-white "card" with a soft shadow, painted by hand. This avoids
// QGraphicsEffect, which can cause repaint glitches with editable tables.
// ============================================================================
#include <QColor>
#include <QFrame>
#include <QPainter>
#include <QPen>
#include <QRectF>
#include <QVBoxLayout>

class CardFrame : public QFrame {
public:
    explicit CardFrame(QWidget* parent = nullptr) : QFrame(parent) {}

    // Creates the card's vertical layout with margins that leave room for the shadow.
    QVBoxLayout* createLayout(int spacing = 10) {
        auto* layout = new QVBoxLayout(this);
        const int margin = kShadow + 18;
        layout->setContentsMargins(margin, margin, margin, margin);
        layout->setSpacing(spacing);
        return layout;
    }

protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        const QRectF body = QRectF(rect()).adjusted(kShadow, kShadow, -kShadow, -kShadow - 3);

        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(16, 91, 87, 5));
        for (int i = kShadow; i >= 1; --i) {
            painter.drawRoundedRect(body.adjusted(-i, -i + 3, i, i + 3), kRadius + i, kRadius + i);
        }

        painter.setBrush(QColor("#FAF8EF"));
        painter.setPen(QPen(QColor("#DDD3B5"), 1));
        painter.drawRoundedRect(body, kRadius, kRadius);
    }

private:
    static constexpr int kShadow = 8;
    static constexpr int kRadius = 14;
};
