#pragma once

#include <QColor>
#include <QString>
#include <QVector>
#include <QWidget>

struct DonutSlice {
    QString label;
    double value = 0.0;
    double percentage = 0.0;
    QColor color;
};

class DonutChartWidget : public QWidget {
    Q_OBJECT

public:
    explicit DonutChartWidget(QWidget* parent = nullptr);

    void setSlices(const QVector<DonutSlice>& slices, const QString& centerTotalText);
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QVector<DonutSlice> m_slices;
    QString m_centerTotalText = QStringLiteral("Rp0");
};
