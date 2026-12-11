#pragma once
// ============================================================================
// ArrowComboBox.h
// A QComboBox that paints its own teal drop-down arrow. Qt style sheets remove
// the default arrow once the combo box is restyled, and this avoids needing an
// image file or a resource (.qrc) just for one small triangle.
// ============================================================================
#include <QComboBox>
#include <QPainter>
#include <QPolygonF>

class ArrowComboBox : public QComboBox {
public:
    explicit ArrowComboBox(QWidget* parent = nullptr) : QComboBox(parent) {}

protected:
    void paintEvent(QPaintEvent* event) override {
        QComboBox::paintEvent(event);

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor("#105B57"));

        const double cx = width() - 20.0;
        const double cy = height() / 2.0;
        QPolygonF triangle;
        triangle << QPointF(cx - 5, cy - 3) << QPointF(cx + 5, cy - 3) << QPointF(cx, cy + 4);
        painter.drawPolygon(triangle);
    }
};
