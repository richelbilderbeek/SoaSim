# SoaSim: simulation of the spread of a sexually transmitted disease
#
# The Qt port of the original C++ Builder 6 code in the 'code' folder.
# Builds with Qt 5 and Qt 6, also for WebAssembly
TEMPLATE = app
TARGET = SoaSim
QT += core gui widgets
CONFIG += c++17 warn_on

INCLUDEPATH += src

HEADERS += \
  src/chart_widget.h \
  src/main_window.h \
  src/person.h \
  src/sim_widget.h \
  src/soa_sim.h
SOURCES += \
  src/chart_widget.cpp \
  src/main.cpp \
  src/main_window.cpp \
  src/person.cpp \
  src/sim_widget.cpp \
  src/soa_sim.cpp
RESOURCES += src/resources.qrc
