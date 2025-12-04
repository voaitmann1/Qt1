QT += core
QT -= gui

CONFIG += c++11

TARGET = TestModulesQuick
CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

SOURCES += main.cpp \
    mylib.cpp \
    mymathlib.cpp \
    kynemparam.cpp \
    tests1.cpp \
    myarraylib.cpp \
    fluttermodels.cpp \
    matrica1.cpp

HEADERS += \
    myarraylib.h \
    mylib.h \
    mymathlib.h \
    kynemparam.h \
    tests1.h \
    fluttermodels.h \
    matrica1.h
