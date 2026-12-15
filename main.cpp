#include "mainwindow.h"

#include <QApplication>
#include <QColor>
#include <QFile>
#include <QPalette>
#include <QStyleFactory>

namespace {

QPalette createLaundryLightPalette() {
    QPalette pal;
    pal.setColor(QPalette::Window, QColor(QStringLiteral("#F1F5F9")));
    pal.setColor(QPalette::WindowText, QColor(QStringLiteral("#0F172A")));
    pal.setColor(QPalette::Base, QColor(QStringLiteral("#FFFFFF")));
    pal.setColor(QPalette::AlternateBase, QColor(QStringLiteral("#F8FAFC")));
    pal.setColor(QPalette::ToolTipBase, QColor(QStringLiteral("#0F172A")));
    pal.setColor(QPalette::ToolTipText, QColor(QStringLiteral("#FFFFFF")));
    pal.setColor(QPalette::Text, QColor(QStringLiteral("#0F172A")));
    pal.setColor(QPalette::PlaceholderText, QColor(QStringLiteral("#475569")));
    pal.setColor(QPalette::Button, QColor(QStringLiteral("#F8FAFC")));
    pal.setColor(QPalette::ButtonText, QColor(QStringLiteral("#0F172A")));
    pal.setColor(QPalette::Highlight, QColor(QStringLiteral("#0369A1")));
    pal.setColor(QPalette::HighlightedText, QColor(QStringLiteral("#FFFFFF")));
    return pal;
}

}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("LaundryTrack"));
    app.setOrganizationName(QStringLiteral("UNESA-S1-AI"));

    if (QStyleFactory::keys().contains(QStringLiteral("Fusion"))) {
        app.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
    }
    app.setPalette(createLaundryLightPalette());

    QFile qssFile(QStringLiteral(":/style.qss"));
    if (qssFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        app.setStyleSheet(QString::fromUtf8(qssFile.readAll()));
    }

    MainWindow window;
    window.show();
    return app.exec();
}
