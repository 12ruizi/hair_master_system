QT += widgets
QT +=sql
CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    add_user_dialog.cpp \
    basic_page.cpp \
    cur_card.cpp \
    init_file.cpp \
    login.cpp \
    main.cpp \
    mainwindow.cpp \
    mysql.cpp \
    mysqlinit.cpp

HEADERS += \
    add_user_dialog.h \
    basic_page.h \
    cur_card.h \
    init_file.h \
    login.h \
    mainwindow.h \
    mysql.h \
    mysqlinit.h

FORMS += \
    add_user_dialog.ui \
    basic_page.ui \
    cur_card.ui \
    init_file.ui \
    login.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    ReadMe.md
