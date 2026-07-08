QT += core gui widgets network
CONFIG += c++11 console
CONFIG -= app_bundle
TEMPLATE = app
TARGET = manual_grind_smoke
INCLUDEPATH += . ../../
DEPENDPATH += . ../../
SOURCES += \
    manual_grind_smoke.cpp \
    ../../OffsetWidghts/frm_offset_grind_manual.cpp \
    ../../grindingprocessstore.cpp \
    ../../grindingparameterpreviewrules.cpp
HEADERS += \
    mainwindow.h \
    ../../OffsetWidghts/frm_offset_grind_manual.h \
    ../../grindingprocessstore.h \
    ../../grindingparameterpreviewrules.h