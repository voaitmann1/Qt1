QT += core
QT -= gui

CONFIG += c++11

TARGET = TestModulesQuick
CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

SOURCES += main.cpp \
    mylib.cpp \
    tests1.cpp \
    arraylib1.cpp \
    fluttermodels.cpp \
    mymathlib.cpp \
    array1d_2D_size_elem.h.cpp \
    arraylib2.cpp

HEADERS += \
    mylib.h \
    tests1.h \
    arraylib1.h \
    fluttermodels.h \
    mymathlib.h \
    array1d_2D_size_elem.h \
    arraylib2.h
