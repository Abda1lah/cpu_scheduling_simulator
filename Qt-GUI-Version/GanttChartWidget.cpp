// ============================================================================
// GanttChartWidget.cpp
// ============================================================================
#include "GanttChartWidget.h"

#include <QFont>
#include <QMouseEvent>
#include <QPainter>
#include <QToolTip>
#include <algorithm>

namespace {
constexpr double kMarginX = 24.0;       // left/right margin
constexpr double kTop = 14.0;           // space above the blocks
constexpr double kBlockHeight = 56.0;
constexpr double kGapWidth = 44.0;      // visual spacer when the CPU was idle
constexpr double kMinPxPerUnit = 30.0;  // narrowest scale (the chart scrolls beyond this)
constexpr double kMaxPxPerUnit = 80.0;  // widest scale (short charts do not stretch forever)

const char* const kPalette[] = {
    "#105B57", "#C9A13B", "#31958B", "#5B3A29", "#7FBFB5",
    "#E3C879", "#8A6D3B", "#4C8C86", "#B07D4F", "#A9C7C1"
};
constexpr int kPaletteSize = int(sizeof(kPalette) / sizeof(kPalette[0]));
} // namespace

GanttChartWidget::GanttChartWidget(QWidget* parent) : QWidget(parent) {
    setMouseTracking(true);
    setMinimumHeight(kChartHeight);
}

void GanttChartWidget::setData(const std::vector<Segment>& segments, const QStringList& processOrder) {
    m_segments = segments;
    m_processOrder = processOrder;
    updateGeometry();
    update();
}

void GanttChartWidget::clear() {
    m_segments.clear();
    m_processOrder.clear();
    updateGeometry();
    update();
}

double GanttChartWidget::totalUnits() const {
    double total = 0;
    for (const Segment& s : m_segments) total += (s.endTime - s.startTime);
    return total;
}

int GanttChartWidget::gapCount() const {
    int gaps = 0;
    for (size_t i = 1; i < m_segments.size(); ++i) {
        if (m_segments[i].startTime > m_segments[i - 1].endTime) ++gaps;
    }
    return gaps;
}

int GanttChartWidget::requiredWidth() const {
    if (m_segments.empty()) return 300;
    return int(2 * kMarginX + gapCount() * kGapWidth + totalUnits() * kMinPxPerUnit);
}

double GanttChartWidget::pixelsPerUnit() const {
    const double total = totalUnits();
    if (total <= 0) return kMinPxPerUnit;
    const double available = width() - 2 * kMarginX - gapCount() * kGapWidth;
    return std::clamp(available / total, kMinPxPerUnit, kMaxPxPerUnit);
}

QSize GanttChartWidget::sizeHint() const { return QSize(requiredWidth(), kChartHeight); }
QSize GanttChartWidget::minimumSizeHint() const { return QSize(requiredWidth(), kChartHeight); }

QColor GanttChartWidget::colorFor(const QString& processName) const {
    int index = m_processOrder.indexOf(processName);
    if (index < 0) index = 0;
    return QColor(kPalette[index % kPaletteSize]);
}

std::vector<GanttChartWidget::Block> GanttChartWidget::computeBlocks() const {
    std::vector<Block> blocks;
    const double ppu = pixelsPerUnit();
    double x = kMarginX;
    for (size_t i = 0; i < m_segments.size(); ++i) {
        const Segment& s = m_segments[i];
        const bool gap = (i > 0 && s.startTime > m_segments[i - 1].endTime);
        if (gap) x += kGapWidth;
        const double w = (s.endTime - s.startTime) * ppu;
        blocks.push_back({QRectF(x, kTop, w, kBlockHeight), int(i), gap});
        x += w;
    }
    return blocks;
}

void GanttChartWidget::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    if (m_segments.empty()) {
        painter.setPen(QColor("#7A8A88"));
        painter.drawText(rect(), Qt::AlignCenter, "Run a simulation to see the Gantt chart here.");
        return;
    }

    QFont nameFont = font();
    nameFont.setBold(true);
    nameFont.setPointSize(10);
    QFont timeFont = font();
    timeFont.setPointSize(9);

    const std::vector<Block> blocks = computeBlocks();
    const double labelY = kTop + kBlockHeight + 8;

    for (const Block& block : blocks) {
        const Segment& seg = m_segments[block.segmentIndex];
        const QString name = QString::fromStdString(seg.processName);
        const QColor fill = colorFor(name);
        const QRectF r = block.rect.adjusted(1, 0, -1, 0);

        // Block
        painter.setPen(QPen(QColor("#FAF8EF"), 1));
        painter.setBrush(fill);
        painter.drawRoundedRect(r, 8, 8);

        // Process name (white on dark colours, dark on light colours)
        painter.setFont(nameFont);
        painter.setPen(fill.lightness() < 150 ? QColor("#FAF8EF") : QColor("#16302E"));
        const QString text = painter.fontMetrics().elidedText(name, Qt::ElideRight, int(r.width()) - 8);
        painter.drawText(r, Qt::AlignCenter, text);
    }

    // Start / end times under the block edges
    painter.setFont(timeFont);
    for (size_t i = 0; i < blocks.size(); ++i) {
        const Block& block = blocks[i];
        const Segment& seg = m_segments[block.segmentIndex];

        auto drawTime = [&](double centerX, int value) {
            painter.setPen(QPen(QColor("#9C8B5A"), 1));
            painter.drawLine(QPointF(centerX, kTop + kBlockHeight), QPointF(centerX, kTop + kBlockHeight + 5));
            painter.setPen(QColor("#2E4B49"));
            painter.drawText(QRectF(centerX - 25, labelY, 50, 20), Qt::AlignHCenter | Qt::AlignTop,
                             QString::number(value));
        };

        if (i == 0 || block.gapBefore) drawTime(block.rect.left(), seg.startTime);
        drawTime(block.rect.right(), seg.endTime);
    }
}

void GanttChartWidget::mouseMoveEvent(QMouseEvent* event) {
    for (const Block& block : computeBlocks()) {
        if (block.rect.contains(event->position())) {
            const Segment& seg = m_segments[block.segmentIndex];
            QToolTip::showText(event->globalPosition().toPoint(),
                               QString("%1: %2 to %3 (duration %4)")
                                   .arg(QString::fromStdString(seg.processName))
                                   .arg(seg.startTime).arg(seg.endTime)
                                   .arg(seg.endTime - seg.startTime),
                               this);
            return;
        }
    }
    QToolTip::hideText();
}
