QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

#

SOURCES += \
    enemy.cpp \
    game.cpp \
    ground.cpp \
    main.cpp \
    obstacle.cpp \
    player.cpp \
    startwindow.cpp

HEADERS += \
    enemy.h \
    game.h \
    ground.h \
    obstacle.h \
    player.h \
    startwindow.h

FORMS += \
    startwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc

QT += core gui widgets multimedia


