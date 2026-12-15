#include "brand_mark_widget.h"

#include <QPainter>
#include <QPainterPath>

BrandMarkWidget::BrandMarkWidget(QWidget* parent)
    : QWidget(parent) {
    setFixedSize(40, 40);
    setAccessibleName(QStringLiteral("Logo LaundryTrack"));
}

QSize BrandMarkWidget::sizeHint() const {
    return QSize(40, 40);
}

void BrandMarkWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const QRectF bounds(0.5, 0.5, width() - 1.0, height() - 1.0);
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(QStringLiteral("#0369A1")));
    painter.drawRoundedRect(bounds, 10.0, 10.0);

    const qreal cx = width() / 2.0;
    const qreal cy = height() / 2.0;

    QPainterPath drop;
    drop.moveTo(cx, cy - 11.0);
    drop.cubicTo(cx + 3.0, cy - 5.5, cx + 9.0, cy - 0.5, cx + 9.0, cy + 4.5);
    drop.cubicTo(cx + 9.0, cy + 9.5, cx + 5.0, cy + 12.0, cx, cy + 12.0);
    drop.cubicTo(cx - 5.0, cy + 12.0, cx - 9.0, cy + 9.5, cx - 9.0, cy + 4.5);
    drop.cubicTo(cx - 9.0, cy - 0.5, cx - 3.0, cy - 5.5, cx, cy - 11.0);
    drop.closeSubpath();

    painter.setBrush(QColor(QStringLiteral("#FFFFFF")));
    painter.drawPath(drop);

    QPainterPath innerBubble;
    innerBubble.addEllipse(QPointF(cx - 3.0, cy + 5.0), 2.2, 3.0);
    painter.setBrush(QColor(QStringLiteral("#BAE6FD")));
    painter.drawPath(innerBubble);
}
