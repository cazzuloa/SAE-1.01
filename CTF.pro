TEMPLATE = app
CONFIG += console c++20
CONFIG -= app_bundle
CONFIG -= qt

INCLUDEPATH += include

SOURCES += \
        src/affichage.cpp \
        src/affichage_ftxui.cpp \
        src/chemin.cpp \
        src/jeu.cpp \
        src/labyrinthe.cpp \
        src/menus.cpp \
        src/modes.cpp \
        src/scores.cpp \
        src/main.cpp \
        src/coop.cpp

HEADERS += \
    include/affichage.h \
    include/affichage_ftxui.h \
    include/chemin.h \
    include/constantes.h \
    include/jeu.h \
    include/labyrinthe.h \
    include/menus.h \
    include/scores.h \
    include/type.h \
    include/modes.h \
    include/coop.h

OBJECTS_DIR = build
CONFIG += object_parallel_to_source
include(external/ftxui/ftxui.pri)

QMAKE_CXXFLAGS += -Wall -Wextra -pedantic