QT       += core gui widgets multimedia

CONFIG += c++17

TARGET = MarioProject
TEMPLATE = app

SOURCES += \
    main.cpp \
    startwindow.cpp \
    game.cpp \
    player.cpp \
    ground.cpp \
    obstacle.cpp \
    enemy.cpp

HEADERS += \
    startwindow.h \
    game.h \
    player.h \
    ground.h \
    obstacle.h \
    enemy.h

FORMS += \
    startwindow.ui

RESOURCES += \
    resources.qrc

# Default deployment rules
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    images/mario.png
