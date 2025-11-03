QT       += core gui widgets opengl network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    src/addadminwindow.cpp \
    src/addfurniturewindow.cpp \
    src/backgroundwidget.cpp \
    #src/generate_users.cpp \
    src/client.cpp \
    src/interfaceadmin.cpp \
    src/loginpage.cpp \
    src/loginwindow.cpp \
    src/main.cpp \
    src/simplecrypt.cpp \
    src/viewadminwindow.cpp \
    src/viewcolorswindow.cpp \
    src/viewfurniturewindow.cpp \
    src/viewroomswindow.cpp \
    src/viewtypeswindow.cpp

HEADERS += \
    headers/addadminwindow.h \
    headers/addfurniturewindow.h \
    headers/backgroundwidget.h \
    headers/client.h \
    headers/interfaceadmin.h \
    headers/loginpage.h \
    headers/loginwindow.h \
    headers/simplecrypt.h \
    headers/viewadminswindow.h \
    headers/viewcolorswindow.h \
    headers/viewfurniturewindow.h \
    headers/viewroomswindow.h \
    headers/viewtypeswindow.h

FORMS += \
    ui/loginwindow.ui

LIBS += -lGL

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += data/plan.txt

RESOURCES += \
    # resources/background.qrc \
    # ressources/image.qrc

