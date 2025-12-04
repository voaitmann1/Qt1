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
    matrices2.cpp \
    tests1.cpp \
    myarraylib.cpp

HEADERS += \
    myarraylib.h \
    mylib.h \
    mymathlib.h \
    kynemparam.h \
    matrices2.h \
    tests1.h
