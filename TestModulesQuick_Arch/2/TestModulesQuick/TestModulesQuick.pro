QT += core
QT -= gui

CONFIG += c++11

TARGET = TestModulesQuick
CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

SOURCES += main.cpp \
    myarraylib.cpp \
    mylib.cpp \
    mymathlib.cpp \
    kynemparam.cpp \
    matrices.cpp

HEADERS += \
    myarraylib.h \
    mylib.h \
    mymathlib.h \
    kynemparam.h \
    matrices.h
