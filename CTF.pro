TEMPLATE = app
CONFIG += console c++20
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        affichage.cpp \
        chemin.cpp \
        jeu.cpp \
        labyrinthe.cpp \
        scores.cpp \
        main.cpp

HEADERS += \
    affichage.h \
    chemin.h \
    constantes.h \
    jeu.h \
    labyrinthe.h \
    scores.h \
    mystring.h \
    myvect.h \
    type.h

QMAKE_CXXFLAGS += -Wall -Wextra -pedantic