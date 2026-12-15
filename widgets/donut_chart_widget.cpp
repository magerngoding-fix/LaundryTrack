#include "donut_chart_widget.h"

#include <QFont>
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

DonutChartWidget::DonutChartWidget(QWidget* parent)
    : QWidget(parent) {
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setAccessibleName(QStringLiteral("Grafik donat kontribusi omzet per paket layanan"));
}

void DonutChartWidget::setSlices(const QVector<DonutSlice>& slices, const QString& centerTotalText) {
    m_slices = slices;
    m_centerTotalText = centerTotalText;
    update();
}

QSize DonutChartWidget::sizeHint() const {
    return QSize(340, 210);
}

QSize DonutChartWidget::minimumSizeHint() const {
    return QSize(280, 185);
}

void DonutChartWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const int legendWidth = 148;
    const int availW = qMax(120, width() - legendWidth - 16);
    const int diameter = qMin(availW, height() - 16);
    const qreal outerRadius = diameter / 2.0;
    const qreal ringThickness = qMax(22.0, outerRadius * 0.30);
    const qreal midRadius = outerRadius - ringThickness / 2.0;

    const qreal chartCenterX = outerRadius + 8.0;
    const qreal chartCenterY = height() / 2.0;
    const QRectF arcRect(
        chartCenterX - midRadius,
        chartCenterY - midRadius,
        midRadius * 2.0,
        midRadius * 2.0);

    double total = 0.0;
    for (const auto& s : m_slices) {
        total += qMax(0.0, s.value);
    }

    if (total <= 0.0) {
        QPen emptyPen(QColor(QStringLiteral("#CBD5E1")), ringThickness, Qt::SolidLine, Qt::FlatCap);
        painter.setPen(emptyPen);
        painter.setBrush(Qt::NoBrush);
        painter.drawEllipse(arcRect);
    } else {
        int activeCount = 0;
        for (const auto& s : m_slices) {
            if (s.value > 0.0) {
                ++activeCount;
            }
        }

        // Leave a small angular gap between slices so each segment keeps >= 5:1 contrast against white.
        const double gapDeg = activeCount > 1 ? 3.5 : 0.0;
        double startDeg = 90.0;

        for (const auto& s : m_slices) {
            if (s.value <= 0.0) {
                continue;
            }
            const double rawSpan = (s.value / total) * 360.0;
            const double drawSpan = qMax(1.0, rawSpan - gapDeg);

            QPen slicePen(s.color, ringThickness, Qt::SolidLine, Qt::FlatCap);
            painter.setPen(slicePen);
            painter.setBrush(Qt::NoBrush);
            painter.drawArc(
                arcRect,
                qRound((startDeg - gapDeg / 2.0) * 16.0),
                qRound(-drawSpan * 16.0));
            startDeg -= rawSpan;
        }
    }

    const qreal innerW = (outerRadius - ringThickness) * 1.9;
    QFont captionFont = font();
    captionFont.setPixelSize(11);
    captionFont.setWeight(QFont::DemiBold);
    painter.setFont(captionFont);
    painter.setPen(QColor(QStringLiteral("#475569")));
    painter.drawText(
        QRectF(chartCenterX - innerW / 2.0, chartCenterY - 22.0, innerW, 18.0),
        Qt::AlignCenter,
        QStringLiteral("TOTAL OMZET"));

    QFont totalFont = font();
    totalFont.setPixelSize(17);
    totalFont.setWeight(QFont::Bold);
    painter.setFont(totalFont);
    painter.setPen(QColor(QStringLiteral("#0F172A")));
    painter.drawText(
        QRectF(chartCenterX - innerW / 2.0, chartCenterY - 2.0, innerW, 24.0),
        Qt::AlignCenter,
        m_centerTotalText);

    const qreal legendX = chartCenterX + outerRadius + 22.0;
    const qreal rowHeight = 36.0;
    const qreal totalLegendH = m_slices.size() * rowHeight;
    qreal legendY = (height() - totalLegendH) / 2.0;

    QFont legendNameFont = font();
    legendNameFont.setPixelSize(13);
    legendNameFont.setWeight(QFont::DemiBold);

    QFont legendPctFont = font();
    legendPctFont.setPixelSize(12);
    legendPctFont.setWeight(QFont::Normal);

    for (const auto& s : m_slices) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(s.color);
        painter.drawRoundedRect(QRectF(legendX, legendY + 4.0, 12.0, 12.0), 3.0, 3.0);

        painter.setFont(legendNameFont);
        painter.setPen(QColor(QStringLiteral("#0F172A")));
        painter.drawText(
            QRectF(legendX + 20.0, legendY, legendWidth - 20.0, 18.0),
            Qt::AlignVCenter | Qt::AlignLeft,
            s.label);

        painter.setFont(legendPctFont);
        painter.setPen(QColor(QStringLiteral("#475569")));
        painter.drawText(
            QRectF(legendX + 20.0, legendY + 17.0, legendWidth - 20.0, 16.0),
            Qt::AlignVCenter | Qt::AlignLeft,
            QStringLiteral("%1%").arg(QString::number(s.percentage, 'f', 1).replace('.', ',')));

        legendY += rowHeight;
    }
}
