QT += core
QT -= gui

CONFIG += c++11

TARGET = MyTableLibs2
CONFIG += console
CONFIG -= app_bundle

TEMPLATE = app

SOURCES += main.cpp \
    datacell.cpp \
    mylib.cpp \
    array1dlib.cpp \
    array2dsize.cpp \
    array2dlib.cpp \
    datacellrow.cpp \
    table_simple.cpp \
    table_vectorbased.cpp \
    tableconfig.cpp \
    tests.cpp \
    mymathlib.cpp \
    kynemparam.cpp

HEADERS += \
    datacell.h \
    mylib.h \
    array2dsize.h \
    array2dlib.h \
    datacellrow.h \
    table_simple.h \
    table_vectorbased.h \
    tableconfig.h \
    tests.h \
    array1dlib.h \
    mymathlib.h \
    kynemparam.h
