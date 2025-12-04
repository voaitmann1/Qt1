#-------------------------------------------------
#
# Project created by QtCreator 2025-07-29T07:59:13
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = TryMemo
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp \
    mylib.cpp \
    tests.cpp

HEADERS  += mainwindow.h \
    mylib.h \
    tests.h

FORMS    += mainwindow.ui
