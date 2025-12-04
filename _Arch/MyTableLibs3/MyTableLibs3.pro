QT += core
QT -= gui

CONFIG += c++11

TARGET = MyTableLibs3
CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

SOURCES += main.cpp \
    myarraylib.cpp \
    mylib.cpp \
    tests.cpp \
    ttable.cpp

HEADERS += \
    myarraylib.h \
    mylib.h \
    tests.h \
    ttable.h
