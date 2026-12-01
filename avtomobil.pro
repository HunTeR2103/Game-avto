# avtomobil.pro - конфигуратор автомобиля Avtomobil
TEMPLATE = app
TARGET = avtomobil
QT += widgets
CONFIG += c++17 warn_on
CONFIG -= app_bundle console

SOURCES += \
    main.cpp \
    Specialization_Part.cpp \
    Specification_Frame.cpp \
    Generalization_Wheels.cpp \
    Extension_Exhaust.cpp \
    Restriction_Paint.cpp \
    Construction_Car.cpp \
    Variation_Garage.cpp \
    Combination_Menu.cpp \
    Polymorphism_Game.cpp \
    MainWindow.cpp \
    RideWidget.cpp \
    CarPreviewWidget.cpp

HEADERS += \
    Classes.h \
    Specialization_Part.h \
    Specification_Frame.h \
    Generalization_Wheels.h \
    Extension_Exhaust.h \
    Restriction_Paint.h \
    Construction_Car.h \
    Variation_Garage.h \
    Combination_Menu.h \
    Polymorphism_Game.h \
    MainWindow.h \
    RideWidget.h \
    CarPreviewWidget.h

win32-msvc*: QMAKE_CXXFLAGS += /utf-8
win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8
unix: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8
