QT += core
CONFIG += console c++11
CONFIG -= app_bundle
TEMPLATE = app
TARGET = grindingprocessstore_smoke

SOURCES += \
    grindingprocessstore_smoke.cpp \
    ../grindingprocessstore.cpp

HEADERS += \
    ../grindingprocessstore.h
