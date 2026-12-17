TEMPLATE = app
CONFIG += console c++20
CONFIG -= app_bundle
CONFIG -= qt

INCLUDEPATH += include

SOURCES += \
        src/affichage.cpp \
        src/chemin.cpp \
        src/jeu.cpp \
        src/labyrinthe.cpp \
        src/scores.cpp \
        src/main.cpp

HEADERS += \
    include/affichage.h \
    include/chemin.h \
    include/constantes.h \
    include/jeu.h \
    include/labyrinthe.h \
    include/scores.h \
    include/mystring.h \
    include/myvect.h \
    include/type.h

QMAKE_CXXFLAGS += -Wall -Wextra -pedantic