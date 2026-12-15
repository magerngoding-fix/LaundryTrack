#pragma once

#include <QWidget>

class BrandMarkWidget : public QWidget {
    Q_OBJECT

public:
    explicit BrandMarkWidget(QWidget* parent = nullptr);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;
};
