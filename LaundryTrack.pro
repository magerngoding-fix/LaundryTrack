QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET = LaundryTrack
TEMPLATE = app

INCLUDEPATH += \
    $$PWD \
    $$PWD/widgets

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    laundry_logic.cpp \
    widgets/brand_mark_widget.cpp \
    widgets/donut_chart_widget.cpp

HEADERS += \
    models.h \
    laundry_logic.h \
    mainwindow.h \
    widgets/brand_mark_widget.h \
    widgets/donut_chart_widget.h

FORMS += \
    mainwindow.ui

RESOURCES += \
    resources/resources.qrc
