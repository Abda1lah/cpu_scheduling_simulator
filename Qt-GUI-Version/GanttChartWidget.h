#pragma once
// ============================================================================
// GanttChartWidget.h
// Custom-painted Gantt chart. Put it inside a QScrollArea so long charts can
// scroll horizontally.
// ============================================================================
#include <QRectF>
#include <QStringList>
#include <QWidget>
#include <vector>

#include "Process.h"

class GanttChartWidget : public QWidget {
    Q_OBJECT
public:
    explicit GanttChartWidget(QWidget* parent = nullptr);

    // "processOrder" decides which colour each process gets (same order as the table).
    void setData(const std::vector<Segment>& segments, const QStringList& processOrder);
    void clear();

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

    static constexpr int kChartHeight = 112;

protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;

private:
    struct Block {
        QRectF rect;
        int segmentIndex;
        bool gapBefore;     // the CPU was idle just before this block
    };

    std::vector<Block> computeBlocks() const;
    double totalUnits() const;
    int gapCount() const;
    double pixelsPerUnit() const;
    int requiredWidth() const;
    QColor colorFor(const QString& processName) const;

    std::vector<Segment> m_segments;
    QStringList m_processOrder;
};
