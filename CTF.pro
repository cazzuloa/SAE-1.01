TEMPLATE = app
CONFIG += console c++20
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        affichage.cpp \
        jeu.cpp \
        labyrinthe.cpp \
        scores.cpp \
        main.cpp

HEADERS += \
    affichage.h \
    constantes.h \
    jeu.h \
    labyrinthe.h \
    scores.h \
    mystring.h \
    myvect.h \
    type.h

QMAKE_CXXFLAGS += -Wall -Wextra -pedantic