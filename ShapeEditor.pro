QT += core gui widgets

CONFIG += c++17
CONFIG -= app_bundle

TARGET = ShapeEditor
TEMPLATE = app

SOURCES += \
    drawingcanvas.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    drawingcanvas.h \
    mainwindow.h \
    shape.h
